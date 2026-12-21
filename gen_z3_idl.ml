(* -*-poly-ocaml-*- *)

(*===========================================================================
 * Helpers to print IDL code
 *)

let print code = Printf.printf "%s\n" code

type lang = C | ML | MLI | MLMLI

let quote lang code =
  Printf.printf "quote(%s,{|%s|});\n\n"
    ( match lang with
    | C -> "c"
    | ML -> "ml"
    | MLI -> "mli"
    | MLMLI -> "mlmli" )
    code

let subst =
  let b = Buffer.create 1024 in
  fun f s ->
    Buffer.clear b ;
    Buffer.add_substitute b f s ;
    Buffer.contents b

let subst_ty_used ?ty ?used k =
  match (k, ty, used) with
  | "ty", Some ty, _ -> ty
  | "used", _, Some used -> string_of_int used
  | "t", Some ty, _ -> String.sub ty 0 1
  | _ -> "$" ^ k

let quote_subst ?ty ?used lang s =
  quote lang (subst (subst_ty_used ?ty ?used) s)

let print_subst ?ty ?used s =
  print_string (subst (subst_ty_used ?ty ?used) s ^ "\n")

(*===========================================================================
 * Additional includes for C stubs
 *)

;;
quote C {c|
#include <assert.h>
|c}

(*===========================================================================
 * base types
 *)

;;
print {idl|typedef boolean bool;|idl} ;
print {idl|typedef [string] const char * Z3_string;|idl} ;
quote C {c|typedef Z3_string Z3_string_opt;|c} ;
print {idl|typedef [hidden, unique] Z3_string Z3_string_opt;|idl}

(*===========================================================================
 * Helpers to encode C pointers as OCaml values
 *)

;;
quote C
  {c|
/* Encode a C pointer as an abstract OCaml block containing it */

static value box(void* ptr)
{
  value val = caml_alloc_small(1, Abstract_tag);
  *((void**) Data_abstract_val(val)) = ptr;
  return val;
}

static void* unbox(value val)
{
  return *((void**) Data_abstract_val(val));
}


/* Encode a 2-aligned C pointer as a tagged OCaml integer */

static bool low_bit_set(void* ptr)
{
  return ((uintptr_t) ptr & 1) != 0;
}

static value tag(void* ptr)
{
  assert (!low_bit_set(ptr));
  return (value) ptr | 1;
}

static void* untag(value val)
{
  assert (low_bit_set((void*) val));
  return (void*) (val & ~1);
}
|c}

(*===========================================================================
 * Define an abstract type with custom conversion functions
 *)

let define_custom_type ty c_code =
  print_subst ~ty
    {idl|
typedef [abstract, c2ml(c2ml_z3_$(ty)), ml2c(ml2c_z3_$(ty))] void* Z3_$(ty);
|idl} ;
  quote C c_code

(*===========================================================================
 * Z3_symbol
 *)

;;
define_custom_type "symbol"
  {c|
/* Z3 represents a symbol as either a tagged int or a pointer to a string.
   The low bit is set in the int case, and clear in the string case. So
   tagged int symbols can be passed to OCaml directly, and string symbols
   are boxed, yielding pointers with their low bit clear. */

value c2ml_z3_symbol(Z3_symbol* s)
{
  if (low_bit_set(*s)) {
    return (value) *s;
  } else {
    return box(*s);
  }
}

void ml2c_z3_symbol(value v, Z3_symbol* s)
{
  if (low_bit_set((void*) v)) {
    *s = (Z3_symbol) v;
  } else {
    *s = (Z3_symbol) unbox(v);
  }
}
|c}

(*===========================================================================
 * Z3_context
 *)

;;
define_custom_type "context"
  {c|
/* Z3_context pointers are encoded by tagging. Additionally, the c2ml
   conversion functions for reference counted Z3 types rely on the implicit
   assumption that the converted Z3 object (e.g. Z3_ast) belongs to the
   Z3_context that was most recently passed from OCaml to C, stored in
   last_ctx. This happens to be true due to the order of arguments of the
   functions exposed by the Z3 C API. */

static Z3_context last_ctx;

value c2ml_z3_context(Z3_context* c)
{
  return tag(*c);
}

void ml2c_z3_context(value v, Z3_context* c)
{
  last_ctx = *c = (Z3_context) untag(v);
}
|c}

(*===========================================================================
 * Reference counted Z3 types
 *)

let define_get_context =
  quote C
    {c|
/* Z3 reference counted types are wrapped in custom blocks which hold
   pointers to the wrapped value and the context to which it belongs, which
   is needed to call dec_ref in the finalizer. This function gives access to
   the stored context, and assumes the context is the first field of all
   such wrappers. */

value get_context_z3_rc_val (value v)
{
  return c2ml_z3_context((Z3_context*) Data_custom_val(v));
}
|c} ;
  fun ty ->
    quote_subst ~ty MLMLI
      {ml|
external $(ty)_get_context : $(ty) -> context = "get_context_z3_rc_val"
(** [$(ty)_get_context $(t)] is the [Z3.context] in which [$(t)] was created. *)
|ml}

(*---------------------------------------------------------------------------
 * Z3_ast
 *)

;;
define_custom_type "ast"
  {c|
/* Z3_ast, a reference counted type that supports comparison and hashing */

typedef struct _Z3_ast_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_ast ast;
} Z3_ast_context;

static void finalize_z3_ast (value v)
{
  Z3_ast_context* ac = Data_custom_val(v);
  Z3_dec_ref(ac->ctx, ac->ast);
}

static int compare_z3_ast (value v1, value v2)
{
  Z3_ast_context* ac1 = Data_custom_val(v1);
  Z3_ast_context* ac2 = Data_custom_val(v2);
  unsigned int id1 = Z3_get_ast_id(ac1->ctx, ac1->ast);
  unsigned int id2 = Z3_get_ast_id(ac2->ctx, ac2->ast);
  return (int) ((unsigned long) id1 - (unsigned long) id2);
}

static intnat hash_z3_ast (value v)
{
  Z3_ast_context* ac = Data_custom_val(v);
  return Z3_get_ast_hash(ac->ctx, ac->ast);
}

static struct custom_operations custom_ops_z3_ast = {
  NULL,
  finalize_z3_ast,
  compare_z3_ast,
  hash_z3_ast,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_ast (Z3_ast* a)
{
  mlsize_t used = 8; /* scaling constant to adjust GC pacing */
  value v =
    caml_alloc_custom_mem(&custom_ops_z3_ast, sizeof(Z3_ast_context), used);
  Z3_ast_context* ac = Data_custom_val(v);
  ac->ctx = last_ctx;
  ac->ast = *a;
  Z3_inc_ref(ac->ctx, ac->ast);
  return v;
}

void ml2c_z3_ast (value v, Z3_ast* a)
{
  *a = ((Z3_ast_context*) Data_custom_val(v))->ast;
}
|c} ;
define_get_context "ast"

(*---------------------------------------------------------------------------
 * Subtypes of Z3_ast
 *)

let define_ast_subtype ty =
  quote_subst ~ty C
    {c|
/* Z3_$(ty), a subtype of Z3_ast, encoded as a private alias of ast */

void ml2c_z3_$(ty) (value v, Z3_$(ty) * c) { ml2c_z3_ast(v, (Z3_ast*) c); }
value c2ml_z3_$(ty) (Z3_$(ty) * c) { return c2ml_z3_ast((Z3_ast*) c); }
|c} ;
  print_subst ~ty
    {idl|
typedef [mltype("private ast"), c2ml(c2ml_z3_$(ty)), ml2c(ml2c_z3_$(ty))]
  Z3_ast Z3_$(ty);
|idl}

;;
define_ast_subtype "sort" ;
define_ast_subtype "func_decl" ;
define_ast_subtype "app" ;
define_ast_subtype "pattern"

(*---------------------------------------------------------------------------
 * Reference counted types without comparison and hashing
 *)

let define_rc_type ty used =
  print_subst ~ty ~used
    {idl|
typedef [abstract, c2ml(c2ml_z3_$(ty)), ml2c(ml2c_z3_$(ty))] void* Z3_$(ty);
|idl} ;
  quote_subst ~ty ~used C
    {c|
/* Z3_$(ty), a reference counted type without comparison and hashing */

typedef struct _Z3_$(ty)_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_$(ty) dat;
} Z3_$(ty)_context;

static void finalize_z3_$(ty) (value v)
{
  Z3_$(ty)_context* ac = Data_custom_val(v);
  Z3_$(ty)_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_$(ty) = {
  NULL,
  finalize_z3_$(ty),
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_$(ty) (Z3_$(ty) * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_$(ty), sizeof(Z3_$(ty)_context), $(used));
  Z3_$(ty)_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_$(ty)_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_$(ty) (value v, Z3_$(ty) * a)
{
  *a = ((Z3_$(ty)_context*) Data_custom_val(v))->dat;
}
|c} ;
  define_get_context ty

;;
define_rc_type "model" 64 ;
define_rc_type "params" 64 ;
define_rc_type "param_descrs" 64 ;
define_rc_type "parser_context" 64 ;
define_rc_type "goal" 64 ;
define_rc_type "tactic" 64 ;
define_rc_type "simplifier" 64 ;
define_rc_type "probe" 64 ;
define_rc_type "stats" 32 ;
define_rc_type "solver" 20_000 ;
define_rc_type "ast_vector" 32 ;
define_rc_type "ast_map" 32 ;
define_rc_type "apply_result" 32 ;
define_rc_type "func_interp" 32 ;
define_rc_type "func_entry" 32 ;
define_rc_type "fixedpoint" 20_000 ;
define_rc_type "optimize" 20_000

(*---------------------------------------------------------------------------
 * Z3_rcf_num
 *)

;;
quote C
  {c|
/* Z3_rcf_num is a ref counted type internally, but the exposed functions
   inc_ref every returned Z3_rcf_num value and the dec_ref operation is
   called Z3_rcf_del. */

static void Z3_rcf_num_inc_ref(Z3_context c, Z3_rcf_num n)
{
  return;
}

static void Z3_rcf_num_dec_ref(Z3_context c, Z3_rcf_num n)
{
  Z3_rcf_del(c, n);
}
|c} ;
define_rc_type "rcf_num" 8

(*---------------------------------------------------------------------------
 * Z3_solver_callback
 *)

;;
define_custom_type "solver_callback"
  {c|
/* Z3_solver_callback pointers are tagged */

value c2ml_z3_solver_callback(Z3_solver_callback* s)
{
  return tag(*s);
}

void ml2c_z3_solver_callback(value v, Z3_solver_callback* s)
{
  *s = (Z3_solver_callback) untag(v);
}
|c}

(*===========================================================================
 * Possibly-NULL opaque pointer types
 *)

(* Some Z3 types that are opaque pointers can sometimes be NULL. These are
   represented as option types in OCaml using camlidl's [unique] attribute
   on abstract types. *)

let define_opt_type ty =
  quote_subst ~ty C {c|typedef Z3_$(ty) Z3_$(ty)_opt;|c} ;
  print_subst ~ty {idl|typedef [hidden, unique] Z3_$(ty) Z3_$(ty)_opt;|idl}

;;
define_opt_type "symbol" ;
define_opt_type "ast" ;
define_opt_type "model" ;
define_opt_type "sort" ;
define_opt_type "func_interp" ;
define_opt_type "rcf_num"

(*===========================================================================
 * hidden Z3 types used only in wrappers
 *)

;;
print
  {idl|
typedef [abstract, hidden] void* Z3_config;
typedef [abstract, hidden] void* Z3_constructor;
typedef [abstract, hidden] void* Z3_constructor_list;
|idl}

(*===========================================================================
 * Translate Z3 header files to IDL
 *)

(*---------------------------------------------------------------------------
 * Translate enum types
 *)

let remove_prefix ~prefix from =
  if String.starts_with ~prefix from then
    let pos = String.length prefix in
    Some (String.sub from pos (String.length from - pos))
  else None

let remove_suffix ~suffix from =
  if String.ends_with ~suffix from then
    Some (String.sub from 0 (String.length from - String.length suffix))
  else None

let drop_prefix ~prefix from =
  match remove_prefix ~prefix from with Some from -> from | None -> from

let drop_suffix ~suffix from =
  match remove_suffix ~suffix from with Some from -> from | None -> from

let rec find_files ic files =
  match In_channel.input_line ic with
  | Some line -> (
      let line = String.trim line in
      match remove_prefix ~prefix:"#include \"" line with
      | Some line ->
          let line = drop_suffix ~suffix:"\"" line in
          find_files ic (line :: files)
      | None -> find_files ic files )
  | None -> List.rev files

let rec find_enum_end ic lines =
  match In_channel.input_line ic with
  | Some line -> (
      let line = String.trim line in
      match remove_prefix ~prefix:"} Z3_" line with
      | Some name ->
          let name = drop_suffix ~suffix:";" name in
          Some (name, line :: lines)
      | None -> find_enum_end ic (line :: lines) )
  | None -> None

let rec find_enum ic =
  match In_channel.input_line ic with
  | Some line -> (
      let line = String.trim line in
      match remove_prefix ~prefix:"typedef enum" line with
      | Some suffix -> find_enum_end ic [suffix]
      | None -> find_enum ic )
  | None -> None

let rec xlate_enums ic =
  match find_enum ic with
  | Some (name, lines) ->
      Printf.printf "typedef enum %s %s\n\n" name
        (String.concat "\n" (List.rev lines)) ;
      xlate_enums ic
  | None -> ()

(*---------------------------------------------------------------------------
 * Translate def_API and extra_API specifications of functions
 *)

exception Skip

let arg_name idx = Printf.sprintf "x%i" idx

let xlate_type str =
  match String.trim str with
  | "BOOL" -> "bool"
  | "DOUBLE" -> "double"
  | "FLOAT" -> "float"
  | "INT" -> "int"
  | "INT64" -> "__int64"
  | "UINT" -> "unsigned int"
  | "UINT64" -> "unsigned __int64"
  | "VOID" -> "void"
  | "PRINT_MODE" -> "Z3_ast_print_mode"
  | str -> "Z3_" ^ String.lowercase_ascii str

let xlate_arg idx arg =
  match String.split_on_char '(' arg with
  | "_fnptr" :: _ -> raise Skip (* manually bound *)
  | [kind; typ] -> (
    match remove_suffix ~suffix:"_array" kind with
    | None -> (
      match kind with
      | "_in" -> Printf.sprintf "[in] %s %s" (xlate_type typ) (arg_name idx)
      | "_out" ->
          Printf.sprintf "[out] %s * %s" (xlate_type typ) (arg_name idx)
      | "_inout" ->
          Printf.sprintf "[in,out] %s %s" (xlate_type typ) (arg_name idx)
      | kind -> invalid_arg ("unexpected kind: " ^ kind) )
    | Some kind -> (
      match String.split_on_char ',' typ with
      | [siz; typ] -> (
          let siz = int_of_string siz in
          match kind with
          | "_in" ->
              Printf.sprintf "[in,size_is(%s)] %s const * %s" (arg_name siz)
                (xlate_type typ) (arg_name idx)
          | "_out" ->
              Printf.sprintf "[out,size_is(%s)] %s * %s" (arg_name siz)
                (xlate_type typ) (arg_name idx)
          | "_inout" ->
              Printf.sprintf "[in,out,size_is(%s)] %s * %s" (arg_name siz)
                (xlate_type typ) (arg_name idx)
          | kind -> invalid_arg ("unexpected kind: " ^ kind) )
      | _ -> invalid_arg ("unexpected arg: " ^ arg) ) )
  | _ -> invalid_arg ("unexpected arg: " ^ arg)

let functions_to_exclude =
  let tbl = Hashtbl.create 16 in
  List.iter
    (fun k -> Hashtbl.add tbl k ())
    [ (* no reset_memory or finalize_memory in the OCaml api, there may be
         OCaml heap objects with finalizers that will call dec_ref *)
      "Z3_reset_memory"
    ; "Z3_finalize_memory"
    ; (* mk_context_rc is manually bound to mk_context in the OCaml api, so
         no mk_context or mk_context_rc, and contexts are leaked, so no
         del_context *)
      "Z3_mk_context"
    ; "Z3_mk_context_rc"
    ; "Z3_del_context"
    ; (* error handling is done by the binding for mk_context, so no
         get_error_code or get_error_msg *)
      "Z3_get_error_code"
    ; "Z3_get_error_msg"
    ; (* no inc_ref or dec_ref operations in the OCaml api, they are called
         automatically by the bindings *)
      "Z3_inc_ref"
    ; "Z3_dec_ref"
    ; "Z3_params_inc_ref"
    ; "Z3_params_dec_ref"
    ; "Z3_param_descrs_inc_ref"
    ; "Z3_param_descrs_dec_ref"
    ; "Z3_model_inc_ref"
    ; "Z3_model_dec_ref"
    ; "Z3_func_interp_inc_ref"
    ; "Z3_func_interp_dec_ref"
    ; "Z3_func_entry_inc_ref"
    ; "Z3_func_entry_dec_ref"
    ; "Z3_parser_context_inc_ref"
    ; "Z3_parser_context_dec_ref"
    ; "Z3_goal_inc_ref"
    ; "Z3_goal_dec_ref"
    ; "Z3_tactic_inc_ref"
    ; "Z3_tactic_dec_ref"
    ; "Z3_probe_inc_ref"
    ; "Z3_probe_dec_ref"
    ; "Z3_simplifier_inc_ref"
    ; "Z3_simplifier_dec_ref"
    ; "Z3_apply_result_inc_ref"
    ; "Z3_apply_result_dec_ref"
    ; "Z3_solver_inc_ref"
    ; "Z3_solver_dec_ref"
    ; "Z3_stats_inc_ref"
    ; "Z3_stats_dec_ref"
    ; "Z3_ast_vector_inc_ref"
    ; "Z3_ast_vector_dec_ref"
    ; "Z3_ast_map_inc_ref"
    ; "Z3_ast_map_dec_ref"
    ; "Z3_fixedpoint_inc_ref"
    ; "Z3_fixedpoint_dec_ref"
    ; "Z3_optimize_inc_ref"
    ; "Z3_optimize_dec_ref"
    ; "Z3_rcf_del"
    ; (* redundant with Z3_get_domain_size *)
      "Z3_get_arity"
    ; (* redundant with Z3_get_numeral_rational_int64 *)
      "Z3_get_numeral_small"
    ; (* bound with custom IDL below *)
      "Z3_get_lstring"
    ; "Z3_rcf_mk_roots"
    ; (* exclude functions on Z3_constructor type that are not needed by
         mk_polymorphic_datatype and mk_datatypes wrappers *)
      "Z3_mk_datatype"
    ; "Z3_constructor_num_fields"
    ; "Z3_query_constructor" ] ;
  tbl

let functions_to_hide =
  let tbl = Hashtbl.create 16 in
  List.iter
    (fun k -> Hashtbl.add tbl k ())
    [ (* hide functions on Z3_config type *)
      "Z3_mk_config"
    ; "Z3_set_param_value"
    ; "Z3_del_config"
    ; (* hide functions on Z3_constructor type *)
      "Z3_mk_constructor"
    ; "Z3_del_constructor"
    ; "Z3_mk_constructor_list"
    ; "Z3_del_constructor_list"
    ; (* wrapped to eliminate Z3_constructor type from interface *)
      "Z3_mk_polymorphic_datatype"
    ; "Z3_mk_datatypes"
    ; (* wrapped by OCaml functions *)
      "Z3_mk_lstring"
    ; "Z3_solver_get_levels" ] ;
  tbl

let xlate_def_api line =
  try
    Scanf.sscanf (String.trim line) "('%s@', %s@, (%s@!"
    @@ fun name retn rest ->
    if Hashtbl.mem functions_to_exclude name then raise Skip ;
    let attrs =
      if Hashtbl.mem functions_to_hide name then "[hidden]" else ""
    in
    let arg_tuple = String.sub rest 0 (String.length rest - 2) in
    let arg_list = String.split_on_char ')' arg_tuple in
    let arg_list =
      List.filter_map
        (fun arg ->
          let arg = drop_prefix ~prefix:"," arg in
          let arg = String.trim arg in
          match arg with "" -> None | _ -> Some arg )
        arg_list
    in
    let retn = xlate_type retn in
    let args = List.mapi xlate_arg arg_list in
    Printf.printf "%s %s %s (%s);\n" attrs retn name
      (String.concat ", " args)
  with
  | Skip -> ()
  | Scanf.Scan_failure msg -> invalid_arg (msg ^ line)

let special_cases =
  let tbl = Hashtbl.create 16 in
  List.iter
    (fun (k, v) -> Hashtbl.add tbl k v)
    [ (* adjust decls to use enums instead of uint *)
      ( {|('Z3_param_descrs_get_kind', UINT, (_in(CONTEXT), _in(PARAM_DESCRS), _in(SYMBOL)))|}
      , {|('Z3_param_descrs_get_kind', PARAM_KIND, (_in(CONTEXT), _in(PARAM_DESCRS), _in(SYMBOL)))|}
      )
    ; ( {|('Z3_get_symbol_kind', UINT, (_in(CONTEXT), _in(SYMBOL)))|}
      , {|('Z3_get_symbol_kind', SYMBOL_KIND, (_in(CONTEXT), _in(SYMBOL)))|}
      )
    ; ( {|('Z3_get_sort_kind', UINT, (_in(CONTEXT), _in(SORT)))|}
      , {|('Z3_get_sort_kind', SORT_KIND, (_in(CONTEXT), _in(SORT)))|} )
    ; ( {|('Z3_get_decl_kind', UINT, (_in(CONTEXT), _in(FUNC_DECL)))|}
      , {|('Z3_get_decl_kind', DECL_KIND, (_in(CONTEXT), _in(FUNC_DECL)))|}
      )
    ; ( {|('Z3_get_decl_parameter_kind', UINT, (_in(CONTEXT), _in(FUNC_DECL), _in(UINT)))|}
      , {|('Z3_get_decl_parameter_kind', PARAMETER_KIND, (_in(CONTEXT), _in(FUNC_DECL), _in(UINT)))|}
      )
    ; ( {|('Z3_get_ast_kind', UINT, (_in(CONTEXT), _in(AST)))|}
      , {|('Z3_get_ast_kind', AST_KIND, (_in(CONTEXT), _in(AST)))|} )
    ; ( {|('Z3_goal_precision', UINT, (_in(CONTEXT), _in(GOAL)))|}
      , {|('Z3_goal_precision', GOAL_PREC, (_in(CONTEXT), _in(GOAL)))|} )
    ; (* adjust decls to return option instead of status and nullptr *)
      ( {|('Z3_global_param_get', BOOL, (_in(STRING), _out(STRING)))|}
      , {|('Z3_global_param_get', VOID, (_in(STRING), _out(STRING_OPT)))|}
      )
    ; ( {|('Z3_model_eval', BOOL, (_in(CONTEXT), _in(MODEL), _in(AST), _in(BOOL), _out(AST)))|}
      , {|('Z3_model_eval', VOID, (_in(CONTEXT), _in(MODEL), _in(AST), _in(BOOL), _out(AST_OPT)))|}
      )
    ; (* adjust decls for functions that may receive or return nullptr *)
      ( {|('Z3_mk_constructor', CONSTRUCTOR, (_in(CONTEXT), _in(SYMBOL), _in(SYMBOL), _in(UINT), _in_array(3, SYMBOL), _in_array(3, SORT), _in_array(3, UINT)))|}
      , {|('Z3_mk_constructor', CONSTRUCTOR, (_in(CONTEXT), _in(SYMBOL), _in(SYMBOL), _in(UINT), _in_array(3, SYMBOL), _in_array(3, SORT_OPT), _in_array(3, UINT)))|}
      )
    ; ( {|('Z3_model_get_const_interp', AST, (_in(CONTEXT), _in(MODEL), _in(FUNC_DECL)))|}
      , {|('Z3_model_get_const_interp', AST_OPT, (_in(CONTEXT), _in(MODEL), _in(FUNC_DECL)))|}
      )
    ; ( {|('Z3_model_get_func_interp', FUNC_INTERP, (_in(CONTEXT), _in(MODEL), _in(FUNC_DECL)))|}
      , {|('Z3_model_get_func_interp', FUNC_INTERP_OPT, (_in(CONTEXT), _in(MODEL), _in(FUNC_DECL)))|}
      )
    ; ( {|('Z3_goal_convert_model', MODEL, (_in(CONTEXT), _in(GOAL), _in(MODEL)))|}
      , {|('Z3_goal_convert_model', MODEL_OPT, (_in(CONTEXT), _in(GOAL), _in(MODEL_OPT)))|}
      )
    ; ( {|('Z3_optimize_assert_soft', UINT, (_in(CONTEXT), _in(OPTIMIZE), _in(AST), _in(STRING), _in(SYMBOL)))|}
      , {|('Z3_optimize_assert_soft', UINT, (_in(CONTEXT), _in(OPTIMIZE), _in(AST), _in(STRING), _in(SYMBOL_OPT)))|}
      )
    ; ( {|('Z3_rcf_interval', INT, (_in(CONTEXT), _in(RCF_NUM), _out(BOOL), _out(BOOL), _out(RCF_NUM), _out(BOOL), _out(BOOL), _out(RCF_NUM)))|}
      , {|('Z3_rcf_interval', INT, (_in(CONTEXT), _in(RCF_NUM), _out(BOOL), _out(BOOL), _out(RCF_NUM_OPT), _out(BOOL), _out(BOOL), _out(RCF_NUM_OPT)))|}
      )
    ; (* there is nothing that can be done with the modified constructors
         returned by Z3_mk_datatype, Z3_mk_datatypes, and
         Z3_mk_polymorphic_datatype *)
      ( {|('Z3_mk_datatype', SORT, (_in(CONTEXT), _in(SYMBOL), _in(UINT), _inout_array(2, CONSTRUCTOR)))|}
      , {|('Z3_mk_datatype', SORT, (_in(CONTEXT), _in(SYMBOL), _in(UINT), _in_array(2, CONSTRUCTOR)))|}
      )
    ; ( {|('Z3_mk_datatypes', VOID, (_in(CONTEXT), _in(UINT), _in_array(1, SYMBOL), _out_array(1, SORT), _inout_array(1, CONSTRUCTOR_LIST)))|}
      , {|('Z3_mk_datatypes', VOID, (_in(CONTEXT), _in(UINT), _in_array(1, SYMBOL), _out_array(1, SORT), _in_array(1, CONSTRUCTOR_LIST)))|}
      )
    ; ( {|('Z3_mk_polymorphic_datatype', SORT, (_in(CONTEXT), _in(SYMBOL), _in(UINT), _in_array(2, SORT), _in(UINT), _inout_array(4, CONSTRUCTOR)))|}
      , {|('Z3_mk_polymorphic_datatype', SORT, (_in(CONTEXT), _in(SYMBOL), _in(UINT), _in_array(2, SORT), _in(UINT), _in_array(4, CONSTRUCTOR)))|}
      )
    ; (* Z3_fpa_get_numeral_sign, Z3_fpa_get_numeral_exponent_int64, and
         Z3_fpa_get_numeral_significand_uint64 will throw instead of
         returning false, so returned status bool is redundant *)
      ( {|('Z3_fpa_get_numeral_sign', BOOL, (_in(CONTEXT), _in(AST), _out(BOOL)))|}
      , {|('Z3_fpa_get_numeral_sign', VOID, (_in(CONTEXT), _in(AST), _out(BOOL)))|}
      )
    ; ( {|('Z3_fpa_get_numeral_exponent_int64', BOOL, (_in(CONTEXT), _in(AST), _out(INT64), _in(BOOL)))|}
      , {|('Z3_fpa_get_numeral_exponent_int64', VOID, (_in(CONTEXT), _in(AST), _out(INT64), _in(BOOL)))|}
      )
    ; ( {|('Z3_fpa_get_numeral_significand_uint64', BOOL, (_in(CONTEXT), _in(AST), _out(UINT64)))|}
      , {|('Z3_fpa_get_numeral_significand_uint64', VOID, (_in(CONTEXT), _in(AST), _out(UINT64)))|}
      ) ] ;
  tbl

let xlate_api_line line =
  match Hashtbl.find_opt special_cases line with
  | Some line' -> xlate_def_api line'
  | None -> xlate_def_api line

let rec xlate_apis ic =
  match In_channel.input_line ic with
  | Some line ->
      let line = String.trim line in
      ( match remove_prefix ~prefix:"def_API" line with
      | Some line -> xlate_api_line line
      | None -> (
        match remove_prefix ~prefix:"extra_API" line with
        | Some line -> xlate_api_line line
        | None -> () ) ) ;
      xlate_apis ic
  | None -> ()

(*---------------------------------------------------------------------------
 * Translate header files
 *)

let () =
  let files =
    In_channel.with_open_bin Sys.argv.(1) (fun ic -> find_files ic [])
  in
  Sys.chdir (Filename.dirname Sys.argv.(1)) ;
  List.iter (fun file -> In_channel.with_open_bin file xlate_enums) files ;
  List.iter (fun file -> In_channel.with_open_bin file xlate_apis) files

(*===========================================================================
 * Functions declared with custom IDL
 *)

(* get_lstring returns a pointer to a buffer of chars that need not be
   nul-terminated *)

;;
print
  {idl|
[length_is(*length)] const char *
Z3_get_lstring([in] Z3_context c, [in] Z3_ast s, [out] unsigned int * length);
|idl}

(* rcf_mk_roots returns a subarray of an out array param *)

;;
print
  {idl|
unsigned int
Z3_rcf_mk_roots(
  [in] Z3_context c,
  [in] unsigned int n,
  [in, size_is(n)] Z3_rcf_num const a[],
  [out, size_is(n), length_is(_return)] Z3_rcf_num roots[]);
|idl}

(*===========================================================================
 * Error handling
 *)

;;
quote MLMLI
  {ml|
(** Raised when Z3 detects an error. [Fatal] exceptions are fatal: Z3 may be
    left in an inconsistent internal state. [Fatal] exceptions should not be
    caught except to perform minimal cleanup and exit. It is NOT safe to call
    any Z3 function after a [Fatal] exception has been raised. *)
exception Fatal of string
  [@warn_on_literal_pattern]
|ml} ;
quote ML
  {ml|
let () =
  (Callback.register_exception [@alert "-unsafe_multidomain"])
    "Z3.Fatal" (Fatal "")
|ml} ;
quote C
  {c|
static void error_handler(Z3_context c, Z3_error_code e)
{
  caml_raise_with_string(
    *caml_named_value("Z3.Fatal"),
    Z3_get_error_msg(c, e));
}
|c}

(*===========================================================================
 * mk_context
 *)

(* Wrap mk_context_rc to avoid needing to expose the Z3_config type, whose
   values cannot be freed safely. *)

;;
print
  {idl|
[hidden] Z3_context Z3_mk_context_rc ([in] Z3_config x0) quote(call, {|
  _res = Z3_mk_context_rc(x0);
  Z3_set_error_handler(_res, error_handler);
|});
|idl} ;
quote MLI
  {ml|
val mk_context : (string * string) list -> context
(** Create a context configured using the given param-value list. Each
    param-value binding is interpreted by [Z3_set_param_value]. The returned
    context is created by [Z3_mk_context_rc], but all reference-counts are
    automatically maintained. The memory for the [Z3_context] itself is
    never released. *)
|ml} ;
quote ML
  {ml|
let mk_context key_val_list =
  let cfg = mk_config() in
  List.iter (fun (k,v) -> set_param_value cfg k v) key_val_list ;
  let ctx = mk_context_rc cfg in
  del_config cfg ;
  ctx
|ml}

(*===========================================================================
 * Wrappers to supply redundant arguments
 *)

(* solver_get_levels size argument is redundant *)

;;
quote MLI
  {ml|
val solver_get_levels : context -> solver -> ast_vector -> int array
|ml} ;
quote ML
  {ml|
let solver_get_levels ctx slv lits =
  solver_get_levels ctx slv lits (ast_vector_size ctx lits)
|ml}

(* mk_lstring length argument is redundant *)

;;
quote MLI {ml|
val mk_lstring : context -> string -> ast
|ml} ;
quote ML
  {ml|
let mk_lstring ctx str = mk_lstring ctx (String.length str) str
|ml}

(*===========================================================================
 * Datatypes
 *)

(* Wrap mk_datatype, mk_polymorphic_datatype, and mk_datatypes to avoid
   exposing the Z3_constructor and Z3_constructor_list types, whose values
   cannot be freed safely.

   The resulting interface is also more convenient. *)

;;
quote MLMLI
  {ml|
(** A constructor of a datatype is described by: *)
type constructor_desc =
  { constructor_desc: symbol  (** Name of constructor function *)
  ; recognizer_desc: symbol  (** Name of recognizer function *)
  ; accessor_descs: (symbol * sort) array
        (** Names and sorts of fields / accessor functions *) }
|ml} ;
quote MLI
  {ml|
val mk_datatype :
  context -> (sort -> symbol * constructor_desc array) -> sort
(** Construct recursive datatype sort. [mk_datatype ctx body] is [sort], the
    recursive datatype sort described by [body sort = (name, ctor_descs)]. *)

val mk_polymorphic_datatype :
     context
  -> symbol array
  -> (sort array -> sort -> symbol * constructor_desc array)
  -> sort array
  -> sort
(** Construct recursive polymorphic datatype sort.
    [mk_polymorphic_datatype ctx param_names body] is [instantiate_datatype]
    such that for any [param_sorts], [instantiate_datatype param_sorts] is
    [sort], the polymorphic datatype sort described by
    [body params_sorts sort = (name, ctor_descs)]. *)

val mk_datatypes :
     context
  -> (sort array -> symbol * constructor_desc array) array
  -> sort array
(** Construct mutually recursive datatype sorts.
    [mk_datatypes ctx \[|…; bodyᵢ; …|\]] is [\[|…; sortᵢ; …|\]] where each
    [sortᵢ] is the recursive datatype sort described by
    [bodyᵢ \[|…; sortᵢ ;…|\] = (nameᵢ, ctor_descsᵢ)]. *)
|ml} ;
quote ML
  {ml|
module Array = struct
  include Array

  let init n ~f = init n f
  let iter xs ~f = iter f xs
  let map xs ~f = map f xs
  let mapi xs ~f = mapi f xs

  let find_mapi xs ~f =
    let rec loop f xs i =
      if i >= Array.length xs then None
      else
        match f i xs.(i) with
        | Some _ as x' -> x'
        | None -> loop f xs (i + 1)
    in
    loop f xs 0
end

let mk_polymorphic_datatype ctx param_names body =
  let params = Array.map ~f:(mk_type_variable ctx) param_names in
  (* uninterpreted "placeholder" sort to track where the recursive datatype
     sort ends up in the constructor_descs *)
  let placeholder_sort =
    mk_uninterpreted_sort ctx
      (get_decl_name ctx
         (mk_fresh_func_decl ctx "" [||] (mk_bool_sort ctx)) )
  in
  let name, ctor_descs = body params placeholder_sort in
  let ctors =
    Array.map ctor_descs
      ~f:(fun {constructor_desc; recognizer_desc; accessor_descs} ->
        let field_names = Array.map ~f:fst accessor_descs in
        let sort_refs = Array.make (Array.length accessor_descs) (-1) in
        let field_sorts =
          Array.mapi accessor_descs ~f:(fun i (_, sort_i) ->
              (* mk_constructor receives the recursive occurrences of the
                 datatype sort being defined separately from the other field
                 sorts. So if the sort of a field is the placeholder sort,
                 then record its index (0) in sort_refs and indicate the
                 field's sort is recursive using None. *)
              if is_eq_sort ctx sort_i placeholder_sort then (
                sort_refs.(i) <- 0 ;
                None )
              else Some sort_i )
        in
        mk_constructor ctx constructor_desc recognizer_desc field_names
          field_sorts sort_refs )
  in
  let _poly_sort = mk_polymorphic_datatype ctx name params ctors in
  Array.iter ~f:(del_constructor ctx) ctors ;
  fun param_sorts -> mk_datatype_sort ctx name param_sorts

let mk_datatype ctx body =
  mk_polymorphic_datatype ctx [||] (fun _ -> body) [||]

let mk_datatypes ctx bodies =
  (* uninterpreted "placeholder" sorts to track where the recursive datatype
     sorts end up in the constructor_descs *)
  let placeholder_sorts =
    Array.init (Array.length bodies) ~f:(fun _ ->
        mk_uninterpreted_sort ctx
          (get_decl_name ctx
             (mk_fresh_func_decl ctx "" [||] (mk_bool_sort ctx)) ) )
  in
  let dt_descs = Array.map ~f:(fun body -> body placeholder_sorts) bodies in
  let names = Array.map ~f:fst dt_descs in
  let ctorss =
    Array.map dt_descs ~f:(fun (_, ctor_descs) ->
        Array.map ctor_descs
          ~f:(fun {constructor_desc; recognizer_desc; accessor_descs} ->
            let field_names = Array.map ~f:fst accessor_descs in
            let sort_refs = Array.make (Array.length accessor_descs) (-1) in
            let field_sorts =
              Array.mapi accessor_descs ~f:(fun i (_, sort_i) ->
                  (* mk_constructor needs the recursive occurrences of the
                     datatype sorts being defined to be passed separately
                     from the other field sorts. So if the sort of a field
                     is one of the placeholder sorts, then record its index
                     in sort_refs and indicate the field's sort is recursive
                     using None. *)
                  match
                    Array.find_mapi placeholder_sorts ~f:(fun j sort0_j ->
                        if is_eq_sort ctx sort_i sort0_j then Some j
                        else None )
                  with
                  | Some j ->
                      sort_refs.(i) <- j ;
                      None
                  | None -> Some sort_i )
            in
            mk_constructor ctx constructor_desc recognizer_desc field_names
              field_sorts sort_refs ) )
  in
  let constructor_lists = Array.map ~f:(mk_constructor_list ctx) ctorss in
  let sorts = mk_datatypes ctx names constructor_lists in
  Array.iter ~f:(del_constructor_list ctx) constructor_lists ;
  Array.iter ~f:(Array.iter ~f:(del_constructor ctx)) ctorss ;
  sorts
|ml}

(*===========================================================================
 * User propagator
 *)

(* Manually bind the user propagator interface since it involves function
   pointers. *)

;;
quote MLMLI
  {ml|
external solver_propagate_init :
     push:(context -> solver_callback -> 'state -> unit)
  -> pop:(context -> solver_callback -> 'state -> int -> unit)
  -> fresh:(context -> 'state -> new_context:context -> 'state)
  -> ?fixed:
       (   context
        -> solver_callback
        -> 'state
        -> expr:ast
        -> value:ast
        -> unit )
  -> ?final:(context -> solver_callback -> 'state -> unit)
  -> ?eq:(context -> solver_callback -> 'state -> ast -> ast -> unit)
  -> ?diseq:(context -> solver_callback -> 'state -> ast -> ast -> unit)
  -> ?created:(context -> solver_callback -> 'state -> ast -> unit)
  -> ?decide:
       (context -> solver_callback -> 'state -> ast -> int -> bool -> unit)
  -> ?on_binding:
       (context -> solver_callback -> 'state -> ast -> ast -> bool)
  -> context
  -> solver
  -> 'state
  -> unit
  = "camlidl_z3_Z3_solver_propagate_init_bytecode" "camlidl_z3_Z3_solver_propagate_init"
(** Note that the bindings ensure callbacks are called with the correct
    [context]s, but [fresh] still receives both old and new [context]s in
    case the propagator-specific ['state] contains some [Z3] objects, which
    will need to be recreated in the new context, perhaps using
    [Z3.translate]. *)
|ml} ;
quote C
  {c|
/* Convenience extensions of caml/callback.h */

value caml_callback4(
  value closure, value arg1, value arg2, value arg3, value arg4)
{
  value args[] = {arg1, arg2, arg3, arg4};
  return caml_callbackN(closure, 4, args);
}

value caml_callback5(
  value closure, value arg1, value arg2, value arg3, value arg4, value arg5)
{
  value args[] = {arg1, arg2, arg3, arg4, arg5};
  return caml_callbackN(closure, 5, args);
}

value caml_callback6(
  value closure,
  value arg1, value arg2, value arg3, value arg4, value arg5, value arg6)
{
  value args[] = {arg1, arg2, arg3, arg4, arg5, arg6};
  return caml_callbackN(closure, 6, args);
}


/* The propagator context consists of the Z3 context to which the user
   callbacks should be given access, the user propagator specific state, and
   the user propagator callbacks. The context and state are initialized by
   Z3.solver_propagate_init and then updated by the fresh_cb. */
typedef struct _propagator_context {
  value context;
  value state;
  value push;
  value pop;
  value fresh;
  /* callbacks below are optional, represented as either None or a closure */
  value fixed;
  value final;
  value eq;
  value diseq;
  value created;
  value decide;
  value on_binding;
} propagator_context;

/* Create a new propagator_context based on the argument propagator_context
   with updated context and state. */
static propagator_context* propagator_context_with(
  value context,
  value state,
  propagator_context* px0)
{
  propagator_context* px = caml_stat_alloc(sizeof(propagator_context));

  px->context = context;
  px->state = state;
  px->push = px0->push;
  px->pop = px0->pop;
  px->fresh = px0->fresh;
  px->fixed = px0->fixed;
  px->final = px0->final;
  px->eq = px0->eq;
  px->diseq = px0->diseq;
  px->created = px0->created;
  px->decide = px0->decide;
  px->on_binding = px0->on_binding;

  caml_register_generational_global_root(&px->context);
  caml_register_generational_global_root(&px->state);
  caml_register_generational_global_root(&px->push);
  caml_register_generational_global_root(&px->pop);
  caml_register_generational_global_root(&px->fresh);
  if (!Is_none(px->fixed))
    caml_register_generational_global_root(&px->fixed);
  if (!Is_none(px->final))
    caml_register_generational_global_root(&px->final);
  if (!Is_none(px->eq))
    caml_register_generational_global_root(&px->eq);
  if (!Is_none(px->diseq))
    caml_register_generational_global_root(&px->diseq);
  if (!Is_none(px->created))
    caml_register_generational_global_root(&px->created);
  if (!Is_none(px->decide))
    caml_register_generational_global_root(&px->decide);
  if (!Is_none(px->on_binding))
    caml_register_generational_global_root(&px->on_binding);
  
  return px;
}

static void push_cb(
  void* px0,
  Z3_solver_callback slv)
{
  propagator_context* px = (propagator_context*) px0;
  caml_callback3(
    px->push,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state);
}

static void pop_cb(
  void* px0,
  Z3_solver_callback slv,
  unsigned int num_scopes)
{
  propagator_context* px = (propagator_context*) px0;
  caml_callback4(
    px->pop,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    Val_int(num_scopes));
}

static void* fresh_cb(
  void* px0,
  Z3_context new_ctx)
{
  CAMLparam0 ();
  CAMLlocal1 (new_context);
  new_context = c2ml_z3_context(&new_ctx);
  propagator_context* px = (propagator_context*) px0;
  value new_state =
    caml_callback3(
      px->fresh,
      px->context,
      px->state,
      new_context);
  propagator_context* new_px =
    propagator_context_with(new_context, new_state, px);
  CAMLreturnT (void*, new_px);
}

static void fixed_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast1,
  Z3_ast ast2)
{
  CAMLparam0 ();
  CAMLlocal1 (vast1);
  vast1 = c2ml_z3_ast(&ast1);
  value vast2;
  vast2 = c2ml_z3_ast(&ast2);
  propagator_context* px = (propagator_context*) px0;
  caml_callback5(
    px->fixed,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    vast1,
    vast2);
  CAMLreturn0;
}

static void final_cb(
  void* px0,
  Z3_solver_callback slv)
{
  propagator_context* px = (propagator_context*) px0;
  caml_callback3(
    px->final,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state);
}

static void eq_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast1,
  Z3_ast ast2)
{
  CAMLparam0 ();
  CAMLlocal1 (vast1);
  vast1 = c2ml_z3_ast(&ast1);
  value vast2;
  vast2 = c2ml_z3_ast(&ast2);
  propagator_context* px = (propagator_context*) px0;
  caml_callback5(
    px->eq,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    vast1,
    vast2);
  CAMLreturn0;
}

static void diseq_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast1,
  Z3_ast ast2)
{
  CAMLparam0 ();
  CAMLlocal1 (vast1);
  vast1 = c2ml_z3_ast(&ast1);
  value vast2;
  vast2 = c2ml_z3_ast(&ast2);
  propagator_context* px = (propagator_context*) px0;
  caml_callback5(
    px->diseq,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    vast1,
    vast2);
  CAMLreturn0;
}

static void created_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast)
{
  value vast = c2ml_z3_ast(&ast);
  propagator_context* px = (propagator_context*) px0;
  caml_callback4(
    px->created,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    vast);
}

static void decide_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast,
  unsigned int idx,
  bool phase)
{
  value vast = c2ml_z3_ast(&ast);
  propagator_context* px = (propagator_context*) px0;
  caml_callback6(
    px->decide,
    px->context,
    c2ml_z3_solver_callback(&slv),
    px->state,
    vast,
    Val_int(idx),
    Val_bool(phase));
}

static bool on_binding_cb(
  void* px0,
  Z3_solver_callback slv,
  Z3_ast ast1,
  Z3_ast ast2)
{
  CAMLparam0 ();
  CAMLlocal2 (vast1, vast2);
  vast1 = c2ml_z3_ast(&ast1);
  vast2 = c2ml_z3_ast(&ast2);
  propagator_context* px = (propagator_context*) px0;
  value vres =
    caml_callback5(
      px->on_binding,
      px->context,
      c2ml_z3_solver_callback(&slv),
      px->state,
      vast1,
      vast2);
  bool res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_bool(vres, &res, _ctx);
  CAMLreturnT (bool, res);
}

static value unbox_option(value opt)
{
  return (Is_some(opt) ? Some_val(opt) : Val_none);
}

value camlidl_z3_Z3_solver_propagate_init(
  value push,
  value pop,
  value fresh,
  value fixed,
  value final,
  value eq,
  value diseq,
  value created,
  value decide,
  value on_binding,
  value context,
  value solver,
  value state)
{
  fixed = unbox_option(fixed);
  final = unbox_option(final);
  eq = unbox_option(eq);
  diseq = unbox_option(diseq);
  created = unbox_option(created);
  decide = unbox_option(decide);
  on_binding = unbox_option(on_binding);
  propagator_context px0 =
    { context, state, push, pop, fresh,
      fixed, final, eq, diseq, created, decide, on_binding };
  propagator_context* px = propagator_context_with(context, state, &px0);

  Z3_context ctx;
  ml2c_z3_context(px->context, &ctx);
  Z3_solver slv;
  ml2c_z3_solver(solver, &slv);
  Z3_solver_propagate_init(ctx, slv, px, push_cb, pop_cb, fresh_cb);
  if (!Is_none(fixed)) Z3_solver_propagate_fixed(ctx, slv, fixed_cb);
  if (!Is_none(final)) Z3_solver_propagate_final(ctx, slv, final_cb);
  if (!Is_none(eq)) Z3_solver_propagate_eq(ctx, slv, eq_cb);
  if (!Is_none(diseq)) Z3_solver_propagate_diseq(ctx, slv, diseq_cb);
  if (!Is_none(created)) Z3_solver_propagate_created(ctx, slv, created_cb);
  if (!Is_none(decide)) Z3_solver_propagate_decide(ctx, slv, decide_cb);
  if (!Is_none(on_binding))
    Z3_solver_propagate_on_binding(ctx, slv, on_binding_cb);

  return Val_unit;
}

value camlidl_z3_Z3_solver_propagate_init_bytecode(value* argv, int argn)
{
  return
    camlidl_z3_Z3_solver_propagate_init(
      argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6],
      argv[7], argv[8], argv[9], argv[10], argv[11], argv[12]);
}
|c}
