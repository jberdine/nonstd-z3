module Int64 = struct
  include Int64

  let ( + ) = add
  let ( - ) = sub
end

module List = struct
  include List

  let exists xs ~f = exists f xs
  let fold xs init ~f = fold_left (fun s x -> f x s) init xs

  let rec drop n xs =
    match xs with
    | _ :: xs when n > 0 -> drop (n - 1) xs
    | xs -> xs

  let hd_tl = function [] -> failwith "hd_tl" | x :: xs -> (x, xs)

  let rec pp ?pre ?suf sep pp_elt ppf = function
    | [] -> ()
    | x :: xs ->
        Option.iter (Format.fprintf ppf) pre ;
        pp_elt ppf x ;
        ( match xs with
        | [] -> ()
        | xs -> Format.fprintf ppf "%( %)%a" sep (pp sep pp_elt) xs ) ;
        Option.iter (Format.fprintf ppf) suf
end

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

  let pp ?pre ?suf sep pp_elt ppf a =
    List.pp ?pre ?suf sep pp_elt ppf (to_list a)
end

module Hashtbl = struct
  include Hashtbl

  let map_inplace tbl ~f =
    filter_map_inplace (fun _key data -> Some (f data)) tbl

  let to_list tbl = fold (fun k v l -> (k, v) :: l) tbl []
end

;;
Printexc.record_backtrace true
;;
Stdlib.at_exit Format.print_newline

let printf = Format.printf
let fprintf = Format.fprintf
let asprintf = Format.asprintf

let pp_string_opt ppf = function
  | None -> fprintf ppf "None"
  | Some s -> fprintf ppf "Some(\"%s\")" s

let pp_lbool ppf lbool =
  match (lbool : Z3.lbool) with
  | L_FALSE -> fprintf ppf "false"
  | L_UNDEF -> fprintf ppf "undef"
  | L_TRUE -> fprintf ppf "true"

(* stats *)
let pp_stats ppf stats =
  let ctx = Z3.stats_get_context stats in
  fprintf ppf "@\n%s" (Z3.stats_to_string ctx stats) ;
  for i = 0 to Z3.stats_size ctx stats - 1 do
    let key = Z3.stats_get_key ctx stats i in
    fprintf ppf "@\n%i %s" i key ;
    if Z3.stats_is_uint ctx stats i then
      fprintf ppf ": %u" (Z3.stats_get_uint_value ctx stats i) ;
    if Z3.stats_is_double ctx stats i then
      fprintf ppf ": %f" (Z3.stats_get_double_value ctx stats i)
  done

(* symbols *)

type symbol_view = Int of int | String of string

let symbol_view ctx sym =
  match Z3.get_symbol_kind ctx sym with
  | INT_SYMBOL -> Int (Z3.get_symbol_int ctx sym)
  | STRING_SYMBOL -> String (Z3.get_symbol_string ctx sym)

let symbol_to_string ctx sym =
  match symbol_view ctx sym with Int i -> string_of_int i | String s -> s

let pp_symbol ctx ppf sym = fprintf ppf "%s" (symbol_to_string ctx sym)
let print_symbol ctx sym = printf "%a@\n" (pp_symbol ctx) sym

let fresh_symbol ctx name =
  Z3.get_decl_name ctx
    (Z3.mk_fresh_func_decl ctx name [||] (Z3.mk_bool_sort ctx))

(* function decls *)

let decl_kind_to_string dk =
  match (dk : Z3.decl_kind) with
  | OP_TRUE -> "true"
  | OP_FALSE -> "false"
  | OP_EQ -> "eq"
  | OP_DISTINCT -> "distinct"
  | OP_ITE -> "ite"
  | OP_AND -> "and"
  | OP_OR -> "or"
  | OP_IFF -> "iff"
  | OP_XOR -> "xor"
  | OP_NOT -> "not"
  | OP_IMPLIES -> "implies"
  | OP_OEQ -> "oeq"
  | OP_ANUM -> "anum"
  | OP_AGNUM -> "agnum"
  | OP_LE -> "le"
  | OP_GE -> "ge"
  | OP_LT -> "lt"
  | OP_GT -> "gt"
  | OP_ADD -> "add"
  | OP_SUB -> "sub"
  | OP_UMINUS -> "uminus"
  | OP_MUL -> "mul"
  | OP_DIV -> "div"
  | OP_IDIV -> "idiv"
  | OP_REM -> "rem"
  | OP_MOD -> "mod"
  | OP_TO_REAL -> "to_real"
  | OP_TO_INT -> "to_int"
  | OP_IS_INT -> "is_int"
  | OP_POWER -> "power"
  | OP_ABS -> "abs"
  | OP_COMPLEX -> "complex"
  | OP_REAL_PART -> "real_part"
  | OP_IMAG_PART -> "imag_part"
  | OP_STORE -> "store"
  | OP_SELECT -> "select"
  | OP_CONST_ARRAY -> "const_array"
  | OP_ARRAY_MAP -> "array_map"
  | OP_ARRAY_DEFAULT -> "array_default"
  | OP_SET_UNION -> "set_union"
  | OP_SET_INTERSECT -> "set_intersect"
  | OP_SET_DIFFERENCE -> "set_difference"
  | OP_SET_COMPLEMENT -> "set_complement"
  | OP_SET_SUBSET -> "set_subset"
  | OP_AS_ARRAY -> "as_array"
  | OP_ARRAY_EXT -> "array_ext"
  | OP_BNUM -> "bnum"
  | OP_BIT1 -> "bit1"
  | OP_BIT0 -> "bit0"
  | OP_BNEG -> "bneg"
  | OP_BADD -> "badd"
  | OP_BSUB -> "bsub"
  | OP_BMUL -> "bmul"
  | OP_BSDIV -> "bsdiv"
  | OP_BUDIV -> "budiv"
  | OP_BSREM -> "bsrem"
  | OP_BUREM -> "burem"
  | OP_BSMOD -> "bsmod"
  | OP_BSDIV0 -> "bsdiv0"
  | OP_BUDIV0 -> "budiv0"
  | OP_BSREM0 -> "bsrem0"
  | OP_BUREM0 -> "burem0"
  | OP_BSMOD0 -> "bsmod0"
  | OP_ULEQ -> "uleq"
  | OP_SLEQ -> "sleq"
  | OP_UGEQ -> "ugeq"
  | OP_SGEQ -> "sgeq"
  | OP_ULT -> "ult"
  | OP_SLT -> "slt"
  | OP_UGT -> "ugt"
  | OP_SGT -> "sgt"
  | OP_BAND -> "band"
  | OP_BOR -> "bor"
  | OP_BNOT -> "bnot"
  | OP_BXOR -> "bxor"
  | OP_BNAND -> "bnand"
  | OP_BNOR -> "bnor"
  | OP_BXNOR -> "bxnor"
  | OP_CONCAT -> "concat"
  | OP_SIGN_EXT -> "sign_ext"
  | OP_ZERO_EXT -> "zero_ext"
  | OP_EXTRACT -> "extract"
  | OP_REPEAT -> "repeat"
  | OP_BREDOR -> "bredor"
  | OP_BREDAND -> "bredand"
  | OP_BCOMP -> "bcomp"
  | OP_BSHL -> "bshl"
  | OP_BLSHR -> "blshr"
  | OP_BASHR -> "bashr"
  | OP_ROTATE_LEFT -> "rotate_left"
  | OP_ROTATE_RIGHT -> "rotate_right"
  | OP_EXT_ROTATE_LEFT -> "ext_rotate_left"
  | OP_EXT_ROTATE_RIGHT -> "ext_rotate_right"
  | OP_BIT2BOOL -> "bit2bool"
  | OP_INT2BV -> "int2bv"
  | OP_BV2INT -> "bv2int"
  | OP_SBV2INT -> "sbv2int"
  | OP_CARRY -> "carry"
  | OP_XOR3 -> "xor3"
  | OP_BSMUL_NO_OVFL -> "bsmul_no_ovfl"
  | OP_BUMUL_NO_OVFL -> "bumul_no_ovfl"
  | OP_BSMUL_NO_UDFL -> "bsmul_no_udfl"
  | OP_BSDIV_I -> "bsdiv_i"
  | OP_BUDIV_I -> "budiv_i"
  | OP_BSREM_I -> "bsrem_i"
  | OP_BUREM_I -> "burem_i"
  | OP_BSMOD_I -> "bsmod_i"
  | OP_MKBV -> "mkbv"
  | OP_PR_UNDEF -> "pr_undef"
  | OP_PR_TRUE -> "pr_true"
  | OP_PR_ASSERTED -> "pr_asserted"
  | OP_PR_GOAL -> "pr_goal"
  | OP_PR_MODUS_PONENS -> "pr_modus_ponens"
  | OP_PR_REFLEXIVITY -> "pr_reflexivity"
  | OP_PR_SYMMETRY -> "pr_symmetry"
  | OP_PR_TRANSITIVITY -> "pr_transitivity"
  | OP_PR_TRANSITIVITY_STAR -> "pr_transitivity_star"
  | OP_PR_MONOTONICITY -> "pr_monotonicity"
  | OP_PR_QUANT_INTRO -> "pr_quant_intro"
  | OP_PR_BIND -> "pr_bind"
  | OP_PR_DISTRIBUTIVITY -> "pr_distributivity"
  | OP_PR_AND_ELIM -> "pr_and_elim"
  | OP_PR_NOT_OR_ELIM -> "pr_not_or_elim"
  | OP_PR_REWRITE -> "pr_rewrite"
  | OP_PR_REWRITE_STAR -> "pr_rewrite_star"
  | OP_PR_PULL_QUANT -> "pr_pull_quant"
  | OP_PR_PUSH_QUANT -> "pr_push_quant"
  | OP_PR_ELIM_UNUSED_VARS -> "pr_elim_unused_vars"
  | OP_PR_DER -> "pr_der"
  | OP_PR_QUANT_INST -> "pr_quant_inst"
  | OP_PR_HYPOTHESIS -> "pr_hypothesis"
  | OP_PR_LEMMA -> "pr_lemma"
  | OP_PR_UNIT_RESOLUTION -> "pr_unit_resolution"
  | OP_PR_IFF_TRUE -> "pr_iff_true"
  | OP_PR_IFF_FALSE -> "pr_iff_false"
  | OP_PR_COMMUTATIVITY -> "pr_commutativity"
  | OP_PR_DEF_AXIOM -> "pr_def_axiom"
  | OP_PR_ASSUMPTION_ADD -> "pr_assumption_add"
  | OP_PR_LEMMA_ADD -> "pr_lemma_add"
  | OP_PR_REDUNDANT_DEL -> "pr_redundant_del"
  | OP_PR_CLAUSE_TRAIL -> "pr_clause_trail"
  | OP_PR_DEF_INTRO -> "pr_def_intro"
  | OP_PR_APPLY_DEF -> "pr_apply_def"
  | OP_PR_IFF_OEQ -> "pr_iff_oeq"
  | OP_PR_NNF_POS -> "pr_nnf_pos"
  | OP_PR_NNF_NEG -> "pr_nnf_neg"
  | OP_PR_SKOLEMIZE -> "pr_skolemize"
  | OP_PR_MODUS_PONENS_OEQ -> "pr_modus_ponens_oeq"
  | OP_PR_TH_LEMMA -> "pr_th_lemma"
  | OP_PR_HYPER_RESOLVE -> "pr_hyper_resolve"
  | OP_PR_TH_ASSUMPTION_ADD -> "pr_th_assumption_add"
  | OP_PR_TH_LEMMA_ADD -> "pr_th_lemma_add"
  | OP_RA_STORE -> "ra_store"
  | OP_RA_EMPTY -> "ra_empty"
  | OP_RA_IS_EMPTY -> "ra_is_empty"
  | OP_RA_JOIN -> "ra_join"
  | OP_RA_UNION -> "ra_union"
  | OP_RA_WIDEN -> "ra_widen"
  | OP_RA_PROJECT -> "ra_project"
  | OP_RA_FILTER -> "ra_filter"
  | OP_RA_NEGATION_FILTER -> "ra_negation_filter"
  | OP_RA_RENAME -> "ra_rename"
  | OP_RA_COMPLEMENT -> "ra_complement"
  | OP_RA_SELECT -> "ra_select"
  | OP_RA_CLONE -> "ra_clone"
  | OP_FD_CONSTANT -> "fd_constant"
  | OP_FD_LT -> "fd_lt"
  | OP_SEQ_UNIT -> "seq_unit"
  | OP_SEQ_EMPTY -> "seq_empty"
  | OP_SEQ_CONCAT -> "seq_concat"
  | OP_SEQ_PREFIX -> "seq_prefix"
  | OP_SEQ_SUFFIX -> "seq_suffix"
  | OP_SEQ_CONTAINS -> "seq_contains"
  | OP_SEQ_EXTRACT -> "seq_extract"
  | OP_SEQ_REPLACE -> "seq_replace"
  | OP_SEQ_REPLACE_RE -> "seq_replace_re"
  | OP_SEQ_REPLACE_RE_ALL -> "seq_replace_re_all"
  | OP_SEQ_REPLACE_ALL -> "seq_replace_all"
  | OP_SEQ_AT -> "seq_at"
  | OP_SEQ_NTH -> "seq_nth"
  | OP_SEQ_LENGTH -> "seq_length"
  | OP_SEQ_INDEX -> "seq_index"
  | OP_SEQ_LAST_INDEX -> "seq_last_index"
  | OP_SEQ_TO_RE -> "seq_to_re"
  | OP_SEQ_IN_RE -> "seq_in_re"
  | OP_SEQ_MAP -> "seq_map"
  | OP_SEQ_MAPI -> "seq_mapi"
  | OP_SEQ_FOLDL -> "seq_foldl"
  | OP_SEQ_FOLDLI -> "seq_foldli"
  | OP_SEQ_POWER -> "seq_power"
  | OP_STR_TO_INT -> "str_to_int"
  | OP_INT_TO_STR -> "int_to_str"
  | OP_UBV_TO_STR -> "ubv_to_str"
  | OP_SBV_TO_STR -> "sbv_to_str"
  | OP_STR_TO_CODE -> "str_to_code"
  | OP_STR_FROM_CODE -> "str_from_code"
  | OP_STRING_LT -> "string_lt"
  | OP_STRING_LE -> "string_le"
  | OP_RE_PLUS -> "re_plus"
  | OP_RE_STAR -> "re_star"
  | OP_RE_OPTION -> "re_option"
  | OP_RE_CONCAT -> "re_concat"
  | OP_RE_UNION -> "re_union"
  | OP_RE_RANGE -> "re_range"
  | OP_RE_DIFF -> "re_diff"
  | OP_RE_INTERSECT -> "re_intersect"
  | OP_RE_LOOP -> "re_loop"
  | OP_RE_POWER -> "re_power"
  | OP_RE_COMPLEMENT -> "re_complement"
  | OP_RE_EMPTY_SET -> "re_empty_set"
  | OP_RE_FULL_SET -> "re_full_set"
  | OP_RE_FULL_CHAR_SET -> "re_full_char_set"
  | OP_RE_OF_PRED -> "re_of_pred"
  | OP_RE_REVERSE -> "re_reverse"
  | OP_RE_DERIVATIVE -> "re_derivative"
  | OP_CHAR_CONST -> "char_const"
  | OP_CHAR_LE -> "char_le"
  | OP_CHAR_TO_INT -> "char_to_int"
  | OP_CHAR_TO_BV -> "char_to_bv"
  | OP_CHAR_FROM_BV -> "char_from_bv"
  | OP_CHAR_IS_DIGIT -> "char_is_digit"
  | OP_LABEL -> "label"
  | OP_LABEL_LIT -> "label_lit"
  | OP_DT_CONSTRUCTOR -> "dt_constructor"
  | OP_DT_RECOGNISER -> "dt_recogniser"
  | OP_DT_IS -> "dt_is"
  | OP_DT_ACCESSOR -> "dt_accessor"
  | OP_DT_UPDATE_FIELD -> "dt_update_field"
  | OP_PB_AT_MOST -> "pb_at_most"
  | OP_PB_AT_LEAST -> "pb_at_least"
  | OP_PB_LE -> "pb_le"
  | OP_PB_GE -> "pb_ge"
  | OP_PB_EQ -> "pb_eq"
  | OP_SPECIAL_RELATION_LO -> "special_relation_lo"
  | OP_SPECIAL_RELATION_PO -> "special_relation_po"
  | OP_SPECIAL_RELATION_PLO -> "special_relation_plo"
  | OP_SPECIAL_RELATION_TO -> "special_relation_to"
  | OP_SPECIAL_RELATION_TC -> "special_relation_tc"
  | OP_SPECIAL_RELATION_TRC -> "special_relation_trc"
  | OP_FPA_RM_NEAREST_TIES_TO_EVEN -> "fpa_rm_nearest_ties_to_even"
  | OP_FPA_RM_NEAREST_TIES_TO_AWAY -> "fpa_rm_nearest_ties_to_away"
  | OP_FPA_RM_TOWARD_POSITIVE -> "fpa_rm_toward_positive"
  | OP_FPA_RM_TOWARD_NEGATIVE -> "fpa_rm_toward_negative"
  | OP_FPA_RM_TOWARD_ZERO -> "fpa_rm_toward_zero"
  | OP_FPA_NUM -> "fpa_num"
  | OP_FPA_PLUS_INF -> "fpa_plus_inf"
  | OP_FPA_MINUS_INF -> "fpa_minus_inf"
  | OP_FPA_NAN -> "fpa_nan"
  | OP_FPA_PLUS_ZERO -> "fpa_plus_zero"
  | OP_FPA_MINUS_ZERO -> "fpa_minus_zero"
  | OP_FPA_ADD -> "fpa_add"
  | OP_FPA_SUB -> "fpa_sub"
  | OP_FPA_NEG -> "fpa_neg"
  | OP_FPA_MUL -> "fpa_mul"
  | OP_FPA_DIV -> "fpa_div"
  | OP_FPA_REM -> "fpa_rem"
  | OP_FPA_ABS -> "fpa_abs"
  | OP_FPA_MIN -> "fpa_min"
  | OP_FPA_MAX -> "fpa_max"
  | OP_FPA_FMA -> "fpa_fma"
  | OP_FPA_SQRT -> "fpa_sqrt"
  | OP_FPA_ROUND_TO_INTEGRAL -> "fpa_round_to_integral"
  | OP_FPA_EQ -> "fpa_eq"
  | OP_FPA_LT -> "fpa_lt"
  | OP_FPA_GT -> "fpa_gt"
  | OP_FPA_LE -> "fpa_le"
  | OP_FPA_GE -> "fpa_ge"
  | OP_FPA_IS_NAN -> "fpa_is_nan"
  | OP_FPA_IS_INF -> "fpa_is_inf"
  | OP_FPA_IS_ZERO -> "fpa_is_zero"
  | OP_FPA_IS_NORMAL -> "fpa_is_normal"
  | OP_FPA_IS_SUBNORMAL -> "fpa_is_subnormal"
  | OP_FPA_IS_NEGATIVE -> "fpa_is_negative"
  | OP_FPA_IS_POSITIVE -> "fpa_is_positive"
  | OP_FPA_FP -> "fpa_fp"
  | OP_FPA_TO_FP -> "fpa_to_fp"
  | OP_FPA_TO_FP_UNSIGNED -> "fpa_to_fp_unsigned"
  | OP_FPA_TO_UBV -> "fpa_to_ubv"
  | OP_FPA_TO_SBV -> "fpa_to_sbv"
  | OP_FPA_TO_REAL -> "fpa_to_real"
  | OP_FPA_TO_IEEE_BV -> "fpa_to_ieee_bv"
  | OP_FPA_BVWRAP -> "fpa_bvwrap"
  | OP_FPA_BV2RM -> "fpa_bv2rm"
  | OP_FINITE_SET_EMPTY -> "finite_set_empty"
  | OP_FINITE_SET_SINGLETON -> "finite_set_singleton"
  | OP_FINITE_SET_UNION -> "finite_set_union"
  | OP_FINITE_SET_INTERSECT -> "finite_set_intersect"
  | OP_FINITE_SET_DIFFERENCE -> "finite_set_difference"
  | OP_FINITE_SET_IN -> "finite_set_in"
  | OP_FINITE_SET_SIZE -> "finite_set_size"
  | OP_FINITE_SET_SUBSET -> "finite_set_subset"
  | OP_FINITE_SET_MAP -> "finite_set_map"
  | OP_FINITE_SET_FILTER -> "finite_set_filter"
  | OP_FINITE_SET_RANGE -> "finite_set_range"
  | OP_FINITE_SET_EXT -> "finite_set_ext"
  | OP_FINITE_SET_MAP_INVERSE -> "finite_set_map_inverse"
  | OP_INTERNAL -> "internal"
  | OP_RECURSIVE -> "recursive"
  | OP_UNINTERPRETED -> "uninterpreted"
  | OP_FF_NUM -> "ff_num"
  | OP_FF_ADD -> "ff_add"
  | OP_FF_MUL -> "ff_mul"
  | OP_FF_NEG -> "ff_neg"
  | OP_FF_BITSUM -> "ff_bitsum"

type decl_param_view =
  | Int of int
  | Float of float
  | Rational of string
  | Symbol of Z3.symbol
  | Sort of Z3.sort
  | Ast of Z3.ast
  | Func_decl of Z3.func_decl
  | Internal
  | String

let pp_sort_name ppf srt =
  let ctx = Z3.ast_get_context (srt : Z3.sort :> Z3.ast) in
  pp_symbol ctx ppf (Z3.get_sort_name ctx srt)

let pp_decl_param ctx ppf dp =
  match (dp : decl_param_view) with
  | Int i -> fprintf ppf "Int %i" i
  | Float f -> fprintf ppf "Float %f" f
  | Rational s -> fprintf ppf "Rational %s" s
  | Symbol s -> fprintf ppf "Symbol %a" (pp_symbol ctx) s
  | Sort s -> fprintf ppf "Sort %a" pp_sort_name s
  | Ast a -> fprintf ppf "Ast %s" (Z3.ast_to_string ctx a)
  | Func_decl f ->
      fprintf ppf "Func_decl %a" (pp_symbol ctx) (Z3.get_decl_name ctx f)
  | Internal -> fprintf ppf "Internal"
  | String -> fprintf ppf "String"

let get_decl_params fd =
  let ctx = Z3.ast_get_context (fd : Z3.func_decl :> Z3.ast) in
  Array.init (Z3.get_decl_num_parameters ctx fd)
    ~f:(fun idx : decl_param_view ->
      match Z3.get_decl_parameter_kind ctx fd idx with
      | PARAMETER_INT -> Int (Z3.get_decl_int_parameter ctx fd idx)
      | PARAMETER_DOUBLE ->
          (* [TODO] How to exercise this case? *)
          Float (Z3.get_decl_double_parameter ctx fd idx)
      | PARAMETER_RATIONAL ->
          Rational (Z3.get_decl_rational_parameter ctx fd idx)
      | PARAMETER_SYMBOL -> Symbol (Z3.get_decl_symbol_parameter ctx fd idx)
      | PARAMETER_SORT -> Sort (Z3.get_decl_sort_parameter ctx fd idx)
      | PARAMETER_AST ->
          (* [TODO] How to exercise this case? *)
          Ast (Z3.get_decl_ast_parameter ctx fd idx)
      | PARAMETER_FUNC_DECL ->
          Func_decl (Z3.get_decl_func_decl_parameter ctx fd idx)
      | PARAMETER_INTERNAL -> Internal
      | PARAMETER_ZSTRING -> String )

let pp_func_decl ppf fd =
  let ctx = Z3.ast_get_context (fd : Z3.func_decl :> Z3.ast) in
  let name = Z3.get_decl_name ctx fd in
  let kind = Z3.get_decl_kind ctx fd in
  let domain =
    Array.init (Z3.get_domain_size ctx fd) ~f:(Z3.get_domain ctx fd)
  in
  let range = Z3.get_range ctx fd in
  let params = get_decl_params fd in
  fprintf ppf "@[%s:@ %s@ (declare-fun @[%a@ (@[%a@])@ (@[%a)@ %a@]@])@]"
    (Z3.func_decl_to_string ctx fd)
    (decl_kind_to_string kind)
    (pp_symbol ctx) name
    (Array.pp "@ " (pp_decl_param ctx))
    params
    (Array.pp "@ " pp_sort_name)
    domain pp_sort_name range

let print_func_decl fd = printf "%a@\n" pp_func_decl fd

(* sorts *)

(** Datatype constructor view. *)
type constructor_view =
  { constructor: Z3.func_decl
  ; recognizer: Z3.func_decl
  ; accessors: Z3.func_decl array }

type sort_view =
  | Uninterpreted of {name: Z3.symbol}
  | Bool
  | Int
  | Real
  | BV of {size: int}
  | Array of {domain: Z3.sort array; range: Z3.sort}
  | Tuple of {constructor: Z3.func_decl; accessors: Z3.func_decl array}
  | Datatype of constructor_view array
  | Relation of Z3.sort array
  | Finite_domain of {name: Z3.symbol; size: int64}
  | Finite_field of {size: string}
  | Complex
  | Floating_point of {exponent: int; significant: int}
  | Rounding_mode
  | Seq of {basis: Z3.sort}
  | RE of {basis: Z3.sort}
  | Char
  | Type_var
  | Unknown

let datatype_constructors srt =
  let ctx = Z3.ast_get_context (srt : Z3.sort :> Z3.ast) in
  if Z3.get_sort_kind ctx srt <> DATATYPE_SORT then
    invalid_arg "datatype_constructors" ;
  let num_ctors = Z3.get_datatype_sort_num_constructors ctx srt in
  Array.init num_ctors ~f:(fun i ->
      let constructor = Z3.get_datatype_sort_constructor ctx srt i in
      let recognizer = Z3.get_datatype_sort_recognizer ctx srt i in
      let num_fields = Z3.get_domain_size ctx constructor in
      let accessors =
        Array.init num_fields
          ~f:(Z3.get_datatype_sort_constructor_accessor ctx srt i)
      in
      {constructor; recognizer; accessors} )

let sort_view srt =
  let ctx = Z3.ast_get_context (srt : Z3.sort :> Z3.ast) in
  match Z3.get_sort_kind ctx srt with
  | UNINTERPRETED_SORT -> Uninterpreted {name= Z3.get_sort_name ctx srt}
  | BOOL_SORT -> Bool
  | INT_SORT -> Int
  | REAL_SORT -> Real
  | BV_SORT -> BV {size= Z3.get_bv_sort_size ctx srt}
  | ARRAY_SORT ->
      let n = Z3.get_array_arity ctx srt in
      let domain =
        if n = 1 then [|Z3.get_array_sort_domain ctx srt|]
        else Array.init n ~f:(Z3.get_array_sort_domain_n ctx srt)
      in
      let range = Z3.get_array_sort_range ctx srt in
      Array {domain; range}
  | DATATYPE_SORT ->
      let num_ctors = Z3.get_datatype_sort_num_constructors ctx srt in
      if num_ctors = 1 && not (Z3.is_recursive_datatype_sort ctx srt) then
        let constructor = Z3.get_tuple_sort_mk_decl ctx srt in
        let accessors =
          Array.init (Z3.get_tuple_sort_num_fields ctx srt) ~f:(fun i ->
              Z3.get_tuple_sort_field_decl ctx srt i )
        in
        Tuple {constructor; accessors}
      else Datatype (datatype_constructors srt)
  | RELATION_SORT ->
      let columns =
        Array.init (Z3.get_relation_arity ctx srt) ~f:(fun i ->
            Z3.get_relation_column ctx srt i )
      in
      Relation columns
  | FINITE_DOMAIN_SORT ->
      Finite_domain
        { name= Z3.get_sort_name ctx srt
        ; size= snd (Z3.get_finite_domain_sort_size ctx srt) }
  | FINITE_FIELD_SORT ->
      Finite_field {size= Z3.get_finite_field_sort_size ctx srt}
  | COMPLEX_SORT -> Complex
  | FLOATING_POINT_SORT ->
      Floating_point
        { exponent= Z3.fpa_get_ebits ctx srt
        ; significant= Z3.fpa_get_sbits ctx srt }
  | ROUNDING_MODE_SORT -> Rounding_mode
  | SEQ_SORT -> Seq {basis= Z3.get_seq_sort_basis ctx srt}
  | RE_SORT -> RE {basis= Z3.get_re_sort_basis ctx srt}
  | CHAR_SORT -> Char
  | TYPE_VAR -> Type_var
  | UNKNOWN_SORT -> Unknown

let pp_constructor ppf {constructor; recognizer; accessors} =
  fprintf ppf "@[<hv 1>(%a@ %a@ @[<hv 1>(%a)@])@]" pp_func_decl constructor
    pp_func_decl recognizer
    (Array.pp "@ " pp_func_decl)
    accessors

let rec pp_sort ppf srt =
  let ctx = Z3.ast_get_context (srt : Z3.sort :> Z3.ast) in
  let name = symbol_to_string ctx (Z3.get_sort_name ctx srt) in
  match sort_view srt with
  | Uninterpreted {name} -> fprintf ppf "%a" (pp_symbol ctx) name
  | Bool -> fprintf ppf "Bool"
  | Int -> fprintf ppf "Int"
  | Real -> fprintf ppf "Real"
  | BV {size} -> fprintf ppf "(BitVec %i)" size
  | Array {domain; range} ->
      fprintf ppf "@[<hv 1>(Array@ %a@ %a)@]" (Array.pp "@ " pp_sort) domain
        pp_sort range
  | Tuple {constructor; accessors} ->
      fprintf ppf "@[<hv 2>%s@ @[<hv 1>(%a@ @[<hv 1>(%a)@])@]@]" name
        pp_func_decl constructor
        (Array.pp "@ " pp_func_decl)
        accessors
  | Datatype ctors ->
      fprintf ppf "@[<hv 2>%s@ @[<hv>%a@]@]" name
        (Array.pp "@ " pp_constructor)
        ctors
  | Relation cols ->
      fprintf ppf "@[<hv 1>(%a)@]" (Array.pp "@ " pp_sort) cols
  | Finite_domain {name; size} ->
      fprintf ppf "(%a %Li)" (pp_symbol ctx) name size
  | Finite_field {size} -> fprintf ppf "(FiniteField %s)" size
  | Complex -> fprintf ppf "Complex"
  | Floating_point {exponent; significant} ->
      fprintf ppf "(FloatingPoint %i %i)" exponent significant
  | Rounding_mode -> fprintf ppf "RoundingMode"
  | Seq {basis} -> fprintf ppf "@[<hv 1>(Seq %a)@]" pp_sort basis
  | RE {basis} -> fprintf ppf "@[<hv 1>(RegEx %a)@]" pp_sort basis
  | Char -> fprintf ppf "Char"
  | Type_var -> fprintf ppf "Type_var"
  | Unknown -> fprintf ppf "Unknown: %s" (Z3.sort_to_string ctx srt)

let print_sort srt =
  let ctx = Z3.ast_get_context (srt : Z3.sort :> Z3.ast) in
  printf "@[%s %s@ %a@]@\n"
    (Z3.sort_to_string ctx srt)
    (Z3.ast_to_string ctx (Z3.sort_to_ast ctx srt))
    pp_sort srt

let pp_ast ppf ast =
  Format.pp_print_string ppf (Z3.ast_to_string (Z3.ast_get_context ast) ast)

let is_expr ctx ast =
  match Z3.get_ast_kind ctx ast with
  | FUNC_DECL_AST | SORT_AST -> false
  | _ -> true

let is_fpa_fp ctx ast =
  Z3.is_app ctx ast
  && Z3.get_decl_kind ctx (Z3.get_app_decl ctx (Z3.to_app ctx ast))
     = OP_FPA_FP

let is_complex ctx ast =
  Z3.get_sort_kind ctx (Z3.get_sort ctx ast) = COMPLEX_SORT

let is_rational ctx ast =
  match Z3.get_sort_kind ctx (Z3.get_sort ctx ast) with
  | REAL_SORT | INT_SORT -> true
  | _ -> false

let is_nonneg_int ctx ast =
  match Z3.get_sort_kind ctx (Z3.get_sort ctx ast) with
  | ROUNDING_MODE_SORT -> false
  | REAL_SORT ->
      Z3.get_bool_value ctx (Z3.simplify ctx (Z3.mk_is_int ctx ast))
      = L_TRUE
  | _ -> true

let is_true ctx ast = Z3.is_eq_ast ctx ast (Z3.mk_true ctx)
let is_false ctx ast = Z3.is_eq_ast ctx ast (Z3.mk_false ctx)

let print_ast ast =
  let ctx = Z3.ast_get_context ast in
  printf "@[<2>%s@\n" (Z3.ast_to_string ctx ast) ;
  if is_expr ctx ast then (
    print_sort (Z3.get_sort ctx ast) ;
    printf "%b " (Z3.is_well_sorted ctx ast) ;
    printf "%b " (Z3.is_ground ctx ast) ;
    printf "%i " (Z3.get_depth ctx ast) ;
    printf "%b " (Z3.is_numeral_ast ctx ast) ;
    printf "%b " (Z3.is_algebraic_number ctx ast) ) ;
  printf "%b@\n" (Z3.is_app ctx ast) ;
  ( match Z3.get_ast_kind ctx ast with
  | NUMERAL_AST ->
      printf "ast: %s" (Z3.ast_to_string ctx ast) ;
      ( match Z3.get_numeral_int ctx ast with
      | true, i -> printf " int: %i" i
      | false, _ -> printf " int: -" ) ;
      ( match Z3.get_numeral_uint ctx ast with
      | true, i -> printf " uint: %i" i
      | false, _ -> printf " uint: -" ) ;
      ( match Z3.get_numeral_int64 ctx ast with
      | true, i -> printf " int64: %Li" i
      | false, _ -> printf " int64: -" ) ;
      ( match Z3.get_numeral_uint64 ctx ast with
      | true, i -> printf " uint64: %Li" i
      | false, _ -> printf " uint64: -" ) ;
      ( match Z3.get_numeral_rational_int64 ctx ast with
      | true, num, den -> printf " rational int64: %Li/%Li" num den
      | false, _, _ -> printf " rational int64: -" ) ;
      if not (is_fpa_fp ctx ast || is_complex ctx ast) then (
        if is_rational ctx ast then (
          printf " double: %f" (Z3.get_numeral_double ctx ast) ;
          printf " numerator: %s"
            (Z3.ast_to_string ctx (Z3.get_numerator ctx ast)) ;
          printf " denominator: %s"
            (Z3.ast_to_string ctx (Z3.get_denominator ctx ast)) ) ;
        if is_nonneg_int ctx ast then
          printf " binary: %s" (Z3.get_numeral_binary_string ctx ast) ;
        printf " string: %s" (Z3.get_numeral_string ctx ast) ;
        printf " decimal: %s" (Z3.get_numeral_decimal_string ctx ast 10) ) ;
      printf "@ %a@\n" pp_func_decl
        (Z3.get_app_decl ctx (Z3.to_app ctx ast))
  | APP_AST ->
      if Z3.is_algebraic_number ctx ast then (
        printf "%i " (Z3.algebraic_get_i ctx ast) ;
        printf "%b " (Z3.algebraic_is_value ctx ast) ;
        printf "%b " (Z3.algebraic_is_pos ctx ast) ;
        printf "%b " (Z3.algebraic_is_neg ctx ast) ;
        printf "%i " (Z3.algebraic_sign ctx ast) ;
        printf "%b@\n" (Z3.algebraic_is_zero ctx ast) ;
        printf "%s %s %s@\n"
          (Z3.get_numeral_decimal_string ctx ast 10)
          (Z3.ast_to_string ctx (Z3.get_algebraic_number_lower ctx ast 10))
          (Z3.ast_to_string ctx (Z3.get_algebraic_number_upper ctx ast 10))
        ) ;
      if Z3.fpa_is_numeral ctx ast then (
        if Z3.fpa_is_numeral_subnormal ctx ast then printf "subnormal "
        else if not (Z3.fpa_is_numeral_normal ctx ast) then (
          printf "¬normal ∧ ¬subnormal " ;
          if Z3.fpa_is_numeral_positive ctx ast then printf "+" ;
          if Z3.fpa_is_numeral_negative ctx ast then printf "-" ) ;
        if Z3.fpa_is_numeral_inf ctx ast then printf "∞@\n" ;
        if Z3.fpa_is_numeral_zero ctx ast then printf "0@\n" ;
        if Z3.fpa_is_numeral_nan ctx ast then printf "NaN@\n"
        else (
          printf "%s %s e %s@\n"
            (if Z3.fpa_get_numeral_sign ctx ast then "-" else "+")
            (Z3.fpa_get_numeral_significand_string ctx ast)
            (Z3.fpa_get_numeral_exponent_string ctx ast false) ;
          printf "%s %Lx e %Li@\n"
            (if Z3.fpa_get_numeral_sign ctx ast then "-" else "+")
            (Z3.fpa_get_numeral_significand_uint64 ctx ast)
            (Z3.fpa_get_numeral_exponent_int64 ctx ast false) ;
          printf "%a %a e %a@\n" pp_ast
            (Z3.fpa_get_numeral_sign_bv ctx ast)
            pp_ast
            (Z3.fpa_get_numeral_significand_bv ctx ast)
            pp_ast
            (Z3.fpa_get_numeral_exponent_bv ctx ast false) ) ) ;
      let app = Z3.to_app ctx ast in
      let fd = Z3.get_app_decl ctx app in
      let args =
        Array.init (Z3.get_app_num_args ctx app) ~f:(Z3.get_app_arg ctx app)
      in
      printf "@[%a@ (@[%a@])@]@\n" pp_func_decl fd (Array.pp ",@ " pp_ast)
        args
  | VAR_AST -> printf "var %i@\n" (Z3.get_index_value ctx ast)
  | QUANTIFIER_AST ->
      printf "%b %b %b %i "
        (Z3.is_quantifier_exists ctx ast)
        (Z3.is_quantifier_forall ctx ast)
        (Z3.is_lambda ctx ast)
        (Z3.get_quantifier_weight ctx ast) ;
      printf "%a " (pp_symbol ctx) (Z3.get_quantifier_skolem_id ctx ast) ;
      printf "%a@\n" (pp_symbol ctx) (Z3.get_quantifier_id ctx ast) ;
      let patterns =
        Array.init
          (Z3.get_quantifier_num_patterns ctx ast)
          ~f:(Z3.get_quantifier_pattern_ast ctx ast)
      in
      let pp_pattern ppf pat =
        let terms =
          Array.init
            (Z3.get_pattern_num_terms ctx pat)
            ~f:(Z3.get_pattern ctx pat)
        in
        fprintf ppf "%s %s %a@\n"
          (Z3.pattern_to_string ctx pat)
          (Z3.ast_to_string ctx (Z3.pattern_to_ast ctx pat))
          (Array.pp ",@ " pp_ast) terms
      in
      printf "%a@\n" (Array.pp "@ " pp_pattern) patterns ;
      let no_patterns =
        Array.init
          (Z3.get_quantifier_num_no_patterns ctx ast)
          ~f:(Z3.get_quantifier_no_pattern_ast ctx ast)
      in
      printf "%a@\n" (Array.pp "@ " pp_ast) no_patterns ;
      for i = 0 to Z3.get_quantifier_num_bound ctx ast - 1 do
        printf "@[%a %a@]@ " (pp_symbol ctx)
          (Z3.get_quantifier_bound_name ctx ast i)
          pp_sort
          (Z3.get_quantifier_bound_sort ctx ast i)
      done ;
      printf "%a@\n" pp_ast (Z3.get_quantifier_body ctx ast)
  | FUNC_DECL_AST ->
      let fd = Z3.to_func_decl ctx ast in
      print_func_decl fd
  | SORT_AST -> printf "sort: %s" (Z3.ast_to_string ctx ast)
  | UNKNOWN_AST -> () (* [TODO] How to exercise this case? *) ) ;
  if Z3.is_as_array ctx ast then
    printf "as-array: %s@\n"
      (Z3.func_decl_to_string ctx (Z3.get_as_array_func_decl ctx ast)) ;
  let string_of_char_array a = String.init (Array.length a) (Array.get a) in
  if Z3.is_string ctx ast then
    printf "string: %s lstring: %s length: %i contents: %s@\n"
      (Z3.get_string ctx ast)
      (string_of_char_array (Z3.get_lstring ctx ast))
      (Z3.get_string_length ctx ast)
      (String.concat ""
         (Array.to_list
            (Array.map
               ~f:(Printf.sprintf "\\u{%x}")
               (Z3.get_string_contents ctx ast
                  (Z3.get_string_length ctx ast) ) ) ) ) ;
  printf "@]@\n"

let print_ast_opt = function
  | Some ast -> print_ast ast
  | None -> printf "No AST@\n"

let rec pp_rcf_num ppf n =
  let ctx = Z3.rcf_num_get_context n in
  fprintf ppf "@[<2>%s %s@\n"
    (Z3.rcf_num_to_string ctx n true false)
    (Z3.rcf_num_to_decimal_string ctx n 10) ;
  fprintf ppf "%b " (Z3.rcf_is_rational ctx n) ;
  fprintf ppf "%b " (Z3.rcf_is_algebraic ctx n) ;
  fprintf ppf "%b " (Z3.rcf_is_infinitesimal ctx n) ;
  fprintf ppf "%b " (Z3.rcf_is_transcendental ctx n) ;
  fprintf ppf "%i " (Z3.rcf_extension_index ctx n) ;
  fprintf ppf "%a " (pp_symbol ctx) (Z3.rcf_infinitesimal_name ctx n) ;
  fprintf ppf "%a@\n" (pp_symbol ctx) (Z3.rcf_transcendental_name ctx n) ;
  fprintf ppf "coefficients: %a " (Array.pp " " pp_rcf_num)
    (Array.init (Z3.rcf_num_coefficients ctx n) ~f:(fun i ->
         Z3.rcf_coefficient ctx n i ) ) ;
  fprintf ppf "sign_conditions: @[%a@]@\n"
    (Array.pp "@\n" (fun ppf (sgn, sccs) ->
         fprintf ppf "%i %a" sgn (Array.pp " " pp_rcf_num) sccs ) )
    (Array.init (Z3.rcf_num_sign_conditions ctx n) ~f:(fun i ->
         ( Z3.rcf_sign_condition_sign ctx n i
         , Array.init (Z3.rcf_num_sign_condition_coefficients ctx n i)
             ~f:(fun j -> Z3.rcf_sign_condition_coefficient ctx n i j) ) )
    ) ;
  printf "@]@\n"

let print_rcf_num n = pp_rcf_num Format.std_formatter n

let print_rcf_num_opt = function
  | Some rcf_num -> print_rcf_num rcf_num
  | None -> printf "No RCF_NUM@\n"

(* ast_vectors *)

let ast_vector_of_array ctx a =
  let v = Z3.mk_ast_vector ctx in
  Array.iter ~f:(Z3.ast_vector_push ctx v) a ;
  v

let ast_vector_to_array ctx v =
  Array.init (Z3.ast_vector_size ctx v) ~f:(Z3.ast_vector_get ctx v)

let print_ast_vector v =
  let ctx = Z3.ast_vector_get_context v in
  printf "[@[%a@]]@\n %s@\n" (Array.pp ";@ " pp_ast)
    (ast_vector_to_array ctx v)
    (Z3.ast_vector_to_string ctx v)

(* ast_maps *)

let ast_map_of_array ctx a =
  let m = Z3.mk_ast_map ctx in
  Array.iter ~f:(fun (k, v) -> Z3.ast_map_insert ctx m k v) a ;
  m

let ast_map_to_array m =
  let ctx = Z3.ast_map_get_context m in
  Array.map
    ~f:(fun k -> (k, Z3.ast_map_find ctx m k))
    (ast_vector_to_array ctx (Z3.ast_map_keys ctx m))

let print_ast_map m =
  let ctx = Z3.ast_map_get_context m in
  printf "%i@ [@[%a@]]@\n %s@\n" (Z3.ast_map_size ctx m)
    (Array.pp ";@ " (fun ppf (k, v) ->
         Format.fprintf ppf "(@[%a,@ %a@])" pp_ast k pp_ast v ) )
    (ast_map_to_array m)
    (Z3.ast_map_to_string ctx m)

(* params and param_descrs *)

let param_kind_to_string pk =
  match (pk : Z3.param_kind) with
  | PK_UINT -> "uint"
  | PK_BOOL -> "bool"
  | PK_DOUBLE -> "double"
  | PK_SYMBOL -> "symbol"
  | PK_STRING -> "string"
  | PK_OTHER -> "other"
  | PK_INVALID -> "invalid"

(* models *)

let pp_func_entry ppf fe =
  let ctx = Z3.func_entry_get_context fe in
  Format.fprintf ppf "@[(@[%a@])@ -> %a@]" (Array.pp ",@ " pp_ast)
    (Array.init
       (Z3.func_entry_get_num_args ctx fe)
       ~f:(Z3.func_entry_get_arg ctx fe) )
    pp_ast
    (Z3.func_entry_get_value ctx fe)

let pp_func_interp ppf fi =
  let ctx = Z3.func_interp_get_context fi in
  Format.fprintf ppf "@[%i@ %a@\nelse -> %a@]"
    (Z3.func_interp_get_arity ctx fi)
    (Array.pp "@\n" pp_func_entry)
    (Array.init
       (Z3.func_interp_get_num_entries ctx fi)
       ~f:(Z3.func_interp_get_entry ctx fi) )
    pp_ast
    (Z3.func_interp_get_else ctx fi)

let print_model m =
  let ctx = Z3.model_get_context m in
  Format.printf "@[%s@\n%a@\n%a@\n%a@]@\n"
    (Z3.model_to_string ctx m)
    (Array.pp "@\n" (fun ppf (d, i) ->
         Format.fprintf ppf "(@[%a,@ %s@])" pp_sort_name d
           (Z3.ast_vector_to_string ctx i) ) )
    (Array.init (Z3.model_get_num_sorts ctx m) ~f:(fun i ->
         let sd = Z3.model_get_sort ctx m i in
         (sd, Z3.model_get_sort_universe ctx m sd) ) )
    (Array.pp "@\n" (fun ppf (d, i) ->
         Format.fprintf ppf "(@[%a,@ %a@])" (pp_symbol ctx)
           (Z3.get_decl_name ctx d) pp_ast i ) )
    (Array.init (Z3.model_get_num_consts ctx m) ~f:(fun i ->
         let cd = Z3.model_get_const_decl ctx m i in
         assert (Z3.model_has_interp ctx m cd) ;
         match Z3.model_get_const_interp ctx m cd with
         | Some ci -> (cd, ci)
         | None -> failwith "Z3.model_get_const_interp failed" ) )
    (Array.pp "@\n" (fun ppf (d, i) ->
         Format.fprintf ppf "(@[%a,@ %a@])" (pp_symbol ctx)
           (Z3.get_decl_name ctx d) pp_func_interp i ) )
    (Array.init (Z3.model_get_num_funcs ctx m) ~f:(fun i ->
         let fd = Z3.model_get_func_decl ctx m i in
         assert (Z3.model_has_interp ctx m fd) ;
         match Z3.model_get_func_interp ctx m fd with
         | Some fi -> (fd, fi)
         | None -> failwith "Z3.model_get_func_interp failed" ) )

(* goals *)

let goal_prec_to_string gp =
  match (gp : Z3.goal_prec) with
  | GOAL_PRECISE -> "precise"
  | GOAL_UNDER -> "under"
  | GOAL_OVER -> "over"
  | GOAL_UNDER_OVER -> "under_over"

let print_goal g =
  let ctx = Z3.goal_get_context g in
  printf "%s@\n%s %b %b %b %i %i@\n[@[%a@]]@\n" (Z3.goal_to_string ctx g)
    (goal_prec_to_string (Z3.goal_precision ctx g))
    (Z3.goal_inconsistent ctx g)
    (Z3.goal_is_decided_unsat ctx g)
    (Z3.goal_is_decided_sat ctx g)
    (Z3.goal_depth ctx g) (Z3.goal_num_exprs ctx g) (Array.pp ";@ " pp_ast)
    (Array.init (Z3.goal_size ctx g) ~f:(Z3.goal_formula ctx g))

let print_apply_result r =
  let ctx = Z3.apply_result_get_context r in
  printf "%s@\n%a@\n"
    (Z3.apply_result_to_string ctx r)
    (Array.pp " " Format.pp_print_string)
    (Array.init (Z3.apply_result_get_num_subgoals ctx r) ~f:(fun i ->
         Z3.goal_to_string ctx (Z3.apply_result_get_subgoal ctx r i) ) )
