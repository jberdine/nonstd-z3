/* File generated from z3.idl */

#include <stddef.h>
#include <string.h>
#include <caml/mlvalues.h>
#include <caml/memory.h>
#include <caml/alloc.h>
#include <caml/fail.h>
#include <caml/callback.h>
#ifdef Custom_tag
#include <caml/custom.h>
#include <caml/bigarray.h>
#endif
#include <caml/camlidlruntime.h>


#include "z3.h"


#include <assert.h>

void camlidl_ml2c_z3_bool(value _v1, bool * _c2, camlidl_ctx _ctx)
{
  (*_c2) = Bool_val(_v1);
}

value camlidl_c2ml_z3_bool(bool * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = Val_bool((*_c2));
  return _v1;
}

void camlidl_ml2c_z3_Z3_string(value _v1, Z3_string * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_malloc_string(_v1, _ctx);
}

value camlidl_c2ml_z3_Z3_string(Z3_string * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = caml_copy_string((*_c2));
  return _v1;
}

typedef Z3_string Z3_string_opt;
void camlidl_ml2c_z3_Z3_string_opt(value _v1, Z3_string_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_string(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_string_opt(Z3_string_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_string(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}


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

#define camlidl_ml2c_z3_Z3_symbol(v,c,ctx) ml2c_z3_symbol(v,c)

#define camlidl_c2ml_z3_Z3_symbol(c,ctx) c2ml_z3_symbol(c)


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

#define camlidl_ml2c_z3_Z3_context(v,c,ctx) ml2c_z3_context(v,c)

#define camlidl_c2ml_z3_Z3_context(c,ctx) c2ml_z3_context(c)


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


/* Z3 reference counted types are wrapped in custom blocks which hold
   pointers to the wrapped value and the context to which it belongs, which
   is needed to call dec_ref in the finalizer. This function gives access to
   the stored context, and assumes the context is the first field of all
   such wrappers. */

value get_context_z3_rc_val (value v)
{
  return c2ml_z3_context((Z3_context*) Data_custom_val(v));
}

#define camlidl_ml2c_z3_Z3_ast(v,c,ctx) ml2c_z3_ast(v,c)

#define camlidl_c2ml_z3_Z3_ast(c,ctx) c2ml_z3_ast(c)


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


/* Z3_sort, a subtype of Z3_ast, encoded as a private alias of ast */

void ml2c_z3_sort (value v, Z3_sort * c) { ml2c_z3_ast(v, (Z3_ast*) c); }
value c2ml_z3_sort (Z3_sort * c) { return c2ml_z3_ast((Z3_ast*) c); }

#define camlidl_ml2c_z3_Z3_sort(v,c,ctx) ml2c_z3_sort(v,c)

#define camlidl_c2ml_z3_Z3_sort(c,ctx) c2ml_z3_sort(c)


/* Z3_func_decl, a subtype of Z3_ast, encoded as a private alias of ast */

void ml2c_z3_func_decl (value v, Z3_func_decl * c) { ml2c_z3_ast(v, (Z3_ast*) c); }
value c2ml_z3_func_decl (Z3_func_decl * c) { return c2ml_z3_ast((Z3_ast*) c); }

#define camlidl_ml2c_z3_Z3_func_decl(v,c,ctx) ml2c_z3_func_decl(v,c)

#define camlidl_c2ml_z3_Z3_func_decl(c,ctx) c2ml_z3_func_decl(c)


/* Z3_app, a subtype of Z3_ast, encoded as a private alias of ast */

void ml2c_z3_app (value v, Z3_app * c) { ml2c_z3_ast(v, (Z3_ast*) c); }
value c2ml_z3_app (Z3_app * c) { return c2ml_z3_ast((Z3_ast*) c); }

#define camlidl_ml2c_z3_Z3_app(v,c,ctx) ml2c_z3_app(v,c)

#define camlidl_c2ml_z3_Z3_app(c,ctx) c2ml_z3_app(c)


/* Z3_pattern, a subtype of Z3_ast, encoded as a private alias of ast */

void ml2c_z3_pattern (value v, Z3_pattern * c) { ml2c_z3_ast(v, (Z3_ast*) c); }
value c2ml_z3_pattern (Z3_pattern * c) { return c2ml_z3_ast((Z3_ast*) c); }

#define camlidl_ml2c_z3_Z3_pattern(v,c,ctx) ml2c_z3_pattern(v,c)

#define camlidl_c2ml_z3_Z3_pattern(c,ctx) c2ml_z3_pattern(c)

#define camlidl_ml2c_z3_Z3_model(v,c,ctx) ml2c_z3_model(v,c)

#define camlidl_c2ml_z3_Z3_model(c,ctx) c2ml_z3_model(c)


/* Z3_model, a reference counted type without comparison and hashing */

typedef struct _Z3_model_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_model dat;
} Z3_model_context;

static void finalize_z3_model (value v)
{
  Z3_model_context* ac = Data_custom_val(v);
  Z3_model_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_model = {
  NULL,
  finalize_z3_model,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_model (Z3_model * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_model, sizeof(Z3_model_context), 64);
  Z3_model_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_model_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_model (value v, Z3_model * a)
{
  *a = ((Z3_model_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_params(v,c,ctx) ml2c_z3_params(v,c)

#define camlidl_c2ml_z3_Z3_params(c,ctx) c2ml_z3_params(c)


/* Z3_params, a reference counted type without comparison and hashing */

typedef struct _Z3_params_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_params dat;
} Z3_params_context;

static void finalize_z3_params (value v)
{
  Z3_params_context* ac = Data_custom_val(v);
  Z3_params_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_params = {
  NULL,
  finalize_z3_params,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_params (Z3_params * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_params, sizeof(Z3_params_context), 64);
  Z3_params_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_params_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_params (value v, Z3_params * a)
{
  *a = ((Z3_params_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_param_descrs(v,c,ctx) ml2c_z3_param_descrs(v,c)

#define camlidl_c2ml_z3_Z3_param_descrs(c,ctx) c2ml_z3_param_descrs(c)


/* Z3_param_descrs, a reference counted type without comparison and hashing */

typedef struct _Z3_param_descrs_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_param_descrs dat;
} Z3_param_descrs_context;

static void finalize_z3_param_descrs (value v)
{
  Z3_param_descrs_context* ac = Data_custom_val(v);
  Z3_param_descrs_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_param_descrs = {
  NULL,
  finalize_z3_param_descrs,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_param_descrs (Z3_param_descrs * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_param_descrs, sizeof(Z3_param_descrs_context), 64);
  Z3_param_descrs_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_param_descrs_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_param_descrs (value v, Z3_param_descrs * a)
{
  *a = ((Z3_param_descrs_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_parser_context(v,c,ctx) ml2c_z3_parser_context(v,c)

#define camlidl_c2ml_z3_Z3_parser_context(c,ctx) c2ml_z3_parser_context(c)


/* Z3_parser_context, a reference counted type without comparison and hashing */

typedef struct _Z3_parser_context_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_parser_context dat;
} Z3_parser_context_context;

static void finalize_z3_parser_context (value v)
{
  Z3_parser_context_context* ac = Data_custom_val(v);
  Z3_parser_context_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_parser_context = {
  NULL,
  finalize_z3_parser_context,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_parser_context (Z3_parser_context * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_parser_context, sizeof(Z3_parser_context_context), 64);
  Z3_parser_context_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_parser_context_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_parser_context (value v, Z3_parser_context * a)
{
  *a = ((Z3_parser_context_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_goal(v,c,ctx) ml2c_z3_goal(v,c)

#define camlidl_c2ml_z3_Z3_goal(c,ctx) c2ml_z3_goal(c)


/* Z3_goal, a reference counted type without comparison and hashing */

typedef struct _Z3_goal_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_goal dat;
} Z3_goal_context;

static void finalize_z3_goal (value v)
{
  Z3_goal_context* ac = Data_custom_val(v);
  Z3_goal_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_goal = {
  NULL,
  finalize_z3_goal,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_goal (Z3_goal * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_goal, sizeof(Z3_goal_context), 64);
  Z3_goal_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_goal_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_goal (value v, Z3_goal * a)
{
  *a = ((Z3_goal_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_tactic(v,c,ctx) ml2c_z3_tactic(v,c)

#define camlidl_c2ml_z3_Z3_tactic(c,ctx) c2ml_z3_tactic(c)


/* Z3_tactic, a reference counted type without comparison and hashing */

typedef struct _Z3_tactic_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_tactic dat;
} Z3_tactic_context;

static void finalize_z3_tactic (value v)
{
  Z3_tactic_context* ac = Data_custom_val(v);
  Z3_tactic_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_tactic = {
  NULL,
  finalize_z3_tactic,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_tactic (Z3_tactic * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_tactic, sizeof(Z3_tactic_context), 64);
  Z3_tactic_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_tactic_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_tactic (value v, Z3_tactic * a)
{
  *a = ((Z3_tactic_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_simplifier(v,c,ctx) ml2c_z3_simplifier(v,c)

#define camlidl_c2ml_z3_Z3_simplifier(c,ctx) c2ml_z3_simplifier(c)


/* Z3_simplifier, a reference counted type without comparison and hashing */

typedef struct _Z3_simplifier_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_simplifier dat;
} Z3_simplifier_context;

static void finalize_z3_simplifier (value v)
{
  Z3_simplifier_context* ac = Data_custom_val(v);
  Z3_simplifier_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_simplifier = {
  NULL,
  finalize_z3_simplifier,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_simplifier (Z3_simplifier * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_simplifier, sizeof(Z3_simplifier_context), 64);
  Z3_simplifier_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_simplifier_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_simplifier (value v, Z3_simplifier * a)
{
  *a = ((Z3_simplifier_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_probe(v,c,ctx) ml2c_z3_probe(v,c)

#define camlidl_c2ml_z3_Z3_probe(c,ctx) c2ml_z3_probe(c)


/* Z3_probe, a reference counted type without comparison and hashing */

typedef struct _Z3_probe_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_probe dat;
} Z3_probe_context;

static void finalize_z3_probe (value v)
{
  Z3_probe_context* ac = Data_custom_val(v);
  Z3_probe_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_probe = {
  NULL,
  finalize_z3_probe,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_probe (Z3_probe * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_probe, sizeof(Z3_probe_context), 64);
  Z3_probe_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_probe_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_probe (value v, Z3_probe * a)
{
  *a = ((Z3_probe_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_stats(v,c,ctx) ml2c_z3_stats(v,c)

#define camlidl_c2ml_z3_Z3_stats(c,ctx) c2ml_z3_stats(c)


/* Z3_stats, a reference counted type without comparison and hashing */

typedef struct _Z3_stats_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_stats dat;
} Z3_stats_context;

static void finalize_z3_stats (value v)
{
  Z3_stats_context* ac = Data_custom_val(v);
  Z3_stats_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_stats = {
  NULL,
  finalize_z3_stats,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_stats (Z3_stats * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_stats, sizeof(Z3_stats_context), 32);
  Z3_stats_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_stats_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_stats (value v, Z3_stats * a)
{
  *a = ((Z3_stats_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_solver(v,c,ctx) ml2c_z3_solver(v,c)

#define camlidl_c2ml_z3_Z3_solver(c,ctx) c2ml_z3_solver(c)


/* Z3_solver, a reference counted type without comparison and hashing */

typedef struct _Z3_solver_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_solver dat;
} Z3_solver_context;

static void finalize_z3_solver (value v)
{
  Z3_solver_context* ac = Data_custom_val(v);
  Z3_solver_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_solver = {
  NULL,
  finalize_z3_solver,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_solver (Z3_solver * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_solver, sizeof(Z3_solver_context), 20000);
  Z3_solver_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_solver_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_solver (value v, Z3_solver * a)
{
  *a = ((Z3_solver_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_ast_vector(v,c,ctx) ml2c_z3_ast_vector(v,c)

#define camlidl_c2ml_z3_Z3_ast_vector(c,ctx) c2ml_z3_ast_vector(c)


/* Z3_ast_vector, a reference counted type without comparison and hashing */

typedef struct _Z3_ast_vector_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_ast_vector dat;
} Z3_ast_vector_context;

static void finalize_z3_ast_vector (value v)
{
  Z3_ast_vector_context* ac = Data_custom_val(v);
  Z3_ast_vector_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_ast_vector = {
  NULL,
  finalize_z3_ast_vector,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_ast_vector (Z3_ast_vector * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_ast_vector, sizeof(Z3_ast_vector_context), 32);
  Z3_ast_vector_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_ast_vector_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_ast_vector (value v, Z3_ast_vector * a)
{
  *a = ((Z3_ast_vector_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_ast_map(v,c,ctx) ml2c_z3_ast_map(v,c)

#define camlidl_c2ml_z3_Z3_ast_map(c,ctx) c2ml_z3_ast_map(c)


/* Z3_ast_map, a reference counted type without comparison and hashing */

typedef struct _Z3_ast_map_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_ast_map dat;
} Z3_ast_map_context;

static void finalize_z3_ast_map (value v)
{
  Z3_ast_map_context* ac = Data_custom_val(v);
  Z3_ast_map_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_ast_map = {
  NULL,
  finalize_z3_ast_map,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_ast_map (Z3_ast_map * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_ast_map, sizeof(Z3_ast_map_context), 32);
  Z3_ast_map_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_ast_map_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_ast_map (value v, Z3_ast_map * a)
{
  *a = ((Z3_ast_map_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_apply_result(v,c,ctx) ml2c_z3_apply_result(v,c)

#define camlidl_c2ml_z3_Z3_apply_result(c,ctx) c2ml_z3_apply_result(c)


/* Z3_apply_result, a reference counted type without comparison and hashing */

typedef struct _Z3_apply_result_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_apply_result dat;
} Z3_apply_result_context;

static void finalize_z3_apply_result (value v)
{
  Z3_apply_result_context* ac = Data_custom_val(v);
  Z3_apply_result_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_apply_result = {
  NULL,
  finalize_z3_apply_result,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_apply_result (Z3_apply_result * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_apply_result, sizeof(Z3_apply_result_context), 32);
  Z3_apply_result_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_apply_result_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_apply_result (value v, Z3_apply_result * a)
{
  *a = ((Z3_apply_result_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_func_interp(v,c,ctx) ml2c_z3_func_interp(v,c)

#define camlidl_c2ml_z3_Z3_func_interp(c,ctx) c2ml_z3_func_interp(c)


/* Z3_func_interp, a reference counted type without comparison and hashing */

typedef struct _Z3_func_interp_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_func_interp dat;
} Z3_func_interp_context;

static void finalize_z3_func_interp (value v)
{
  Z3_func_interp_context* ac = Data_custom_val(v);
  Z3_func_interp_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_func_interp = {
  NULL,
  finalize_z3_func_interp,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_func_interp (Z3_func_interp * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_func_interp, sizeof(Z3_func_interp_context), 32);
  Z3_func_interp_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_func_interp_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_func_interp (value v, Z3_func_interp * a)
{
  *a = ((Z3_func_interp_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_func_entry(v,c,ctx) ml2c_z3_func_entry(v,c)

#define camlidl_c2ml_z3_Z3_func_entry(c,ctx) c2ml_z3_func_entry(c)


/* Z3_func_entry, a reference counted type without comparison and hashing */

typedef struct _Z3_func_entry_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_func_entry dat;
} Z3_func_entry_context;

static void finalize_z3_func_entry (value v)
{
  Z3_func_entry_context* ac = Data_custom_val(v);
  Z3_func_entry_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_func_entry = {
  NULL,
  finalize_z3_func_entry,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_func_entry (Z3_func_entry * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_func_entry, sizeof(Z3_func_entry_context), 32);
  Z3_func_entry_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_func_entry_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_func_entry (value v, Z3_func_entry * a)
{
  *a = ((Z3_func_entry_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_fixedpoint(v,c,ctx) ml2c_z3_fixedpoint(v,c)

#define camlidl_c2ml_z3_Z3_fixedpoint(c,ctx) c2ml_z3_fixedpoint(c)


/* Z3_fixedpoint, a reference counted type without comparison and hashing */

typedef struct _Z3_fixedpoint_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_fixedpoint dat;
} Z3_fixedpoint_context;

static void finalize_z3_fixedpoint (value v)
{
  Z3_fixedpoint_context* ac = Data_custom_val(v);
  Z3_fixedpoint_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_fixedpoint = {
  NULL,
  finalize_z3_fixedpoint,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_fixedpoint (Z3_fixedpoint * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_fixedpoint, sizeof(Z3_fixedpoint_context), 20000);
  Z3_fixedpoint_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_fixedpoint_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_fixedpoint (value v, Z3_fixedpoint * a)
{
  *a = ((Z3_fixedpoint_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_optimize(v,c,ctx) ml2c_z3_optimize(v,c)

#define camlidl_c2ml_z3_Z3_optimize(c,ctx) c2ml_z3_optimize(c)


/* Z3_optimize, a reference counted type without comparison and hashing */

typedef struct _Z3_optimize_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_optimize dat;
} Z3_optimize_context;

static void finalize_z3_optimize (value v)
{
  Z3_optimize_context* ac = Data_custom_val(v);
  Z3_optimize_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_optimize = {
  NULL,
  finalize_z3_optimize,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_optimize (Z3_optimize * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_optimize, sizeof(Z3_optimize_context), 20000);
  Z3_optimize_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_optimize_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_optimize (value v, Z3_optimize * a)
{
  *a = ((Z3_optimize_context*) Data_custom_val(v))->dat;
}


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

#define camlidl_ml2c_z3_Z3_rcf_num(v,c,ctx) ml2c_z3_rcf_num(v,c)

#define camlidl_c2ml_z3_Z3_rcf_num(c,ctx) c2ml_z3_rcf_num(c)


/* Z3_rcf_num, a reference counted type without comparison and hashing */

typedef struct _Z3_rcf_num_context {
  Z3_context ctx; /* must be first for get_context_z3_rc_val */
  Z3_rcf_num dat;
} Z3_rcf_num_context;

static void finalize_z3_rcf_num (value v)
{
  Z3_rcf_num_context* ac = Data_custom_val(v);
  Z3_rcf_num_dec_ref(ac->ctx, ac->dat);
}

static struct custom_operations custom_ops_z3_rcf_num = {
  NULL,
  finalize_z3_rcf_num,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

value c2ml_z3_rcf_num (Z3_rcf_num * a)
{
  value v =
    caml_alloc_custom_mem(
      &custom_ops_z3_rcf_num, sizeof(Z3_rcf_num_context), 8);
  Z3_rcf_num_context* ac = Data_custom_val(v);
  ac->dat = *a;
  ac->ctx = last_ctx;
  Z3_rcf_num_inc_ref(ac->ctx, ac->dat);
  return v;
}

void ml2c_z3_rcf_num (value v, Z3_rcf_num * a)
{
  *a = ((Z3_rcf_num_context*) Data_custom_val(v))->dat;
}

#define camlidl_ml2c_z3_Z3_solver_callback(v,c,ctx) ml2c_z3_solver_callback(v,c)

#define camlidl_c2ml_z3_Z3_solver_callback(c,ctx) c2ml_z3_solver_callback(c)


/* Z3_solver_callback pointers are tagged */

value c2ml_z3_solver_callback(Z3_solver_callback* s)
{
  return tag(*s);
}

void ml2c_z3_solver_callback(value v, Z3_solver_callback* s)
{
  *s = (Z3_solver_callback) untag(v);
}

typedef Z3_symbol Z3_symbol_opt;
void camlidl_ml2c_z3_Z3_symbol_opt(value _v1, Z3_symbol_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_symbol(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_symbol_opt(Z3_symbol_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_symbol(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

typedef Z3_ast Z3_ast_opt;
void camlidl_ml2c_z3_Z3_ast_opt(value _v1, Z3_ast_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_ast(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_ast_opt(Z3_ast_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_ast(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

typedef Z3_model Z3_model_opt;
void camlidl_ml2c_z3_Z3_model_opt(value _v1, Z3_model_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_model(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_model_opt(Z3_model_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_model(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

typedef Z3_sort Z3_sort_opt;
void camlidl_ml2c_z3_Z3_sort_opt(value _v1, Z3_sort_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_sort(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_sort_opt(Z3_sort_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_sort(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

typedef Z3_func_interp Z3_func_interp_opt;
void camlidl_ml2c_z3_Z3_func_interp_opt(value _v1, Z3_func_interp_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_func_interp(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_func_interp_opt(Z3_func_interp_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_func_interp(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

typedef Z3_rcf_num Z3_rcf_num_opt;
void camlidl_ml2c_z3_Z3_rcf_num_opt(value _v1, Z3_rcf_num_opt * _c2, camlidl_ctx _ctx)
{
value _v3;
  if (_v1 == Val_int(0)) {
    (*_c2) = NULL;
  } else {
    _v3 = Field(_v1, 0);
    camlidl_ml2c_z3_Z3_rcf_num(_v3, &(*_c2), _ctx);
  }
}

value camlidl_c2ml_z3_Z3_rcf_num_opt(Z3_rcf_num_opt * _c2, camlidl_ctx _ctx)
{
value _v1;
value _v3;
  if ((*_c2) == NULL) {
    _v1 = Val_int(0);
  } else {
    _v3 = camlidl_c2ml_z3_Z3_rcf_num(&(*_c2), _ctx);
    Begin_root(_v3)
      _v1 = camlidl_alloc_small(1, 0);
      Field(_v1, 0) = _v3;
    End_roots();
  }
  return _v1;
}

void camlidl_ml2c_z3_Z3_config(value _v1, Z3_config * _c2, camlidl_ctx _ctx)
{
  *_c2 = *((Z3_config *) Bp_val(_v1));
}

value camlidl_c2ml_z3_Z3_config(Z3_config * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_alloc((sizeof(Z3_config) + sizeof(value) - 1) / sizeof(value), Abstract_tag);
  *((Z3_config *) Bp_val(_v1)) = *_c2;
  return _v1;
}

void camlidl_ml2c_z3_Z3_constructor(value _v1, Z3_constructor * _c2, camlidl_ctx _ctx)
{
  *_c2 = *((Z3_constructor *) Bp_val(_v1));
}

value camlidl_c2ml_z3_Z3_constructor(Z3_constructor * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_alloc((sizeof(Z3_constructor) + sizeof(value) - 1) / sizeof(value), Abstract_tag);
  *((Z3_constructor *) Bp_val(_v1)) = *_c2;
  return _v1;
}

void camlidl_ml2c_z3_Z3_constructor_list(value _v1, Z3_constructor_list * _c2, camlidl_ctx _ctx)
{
  *_c2 = *((Z3_constructor_list *) Bp_val(_v1));
}

value camlidl_c2ml_z3_Z3_constructor_list(Z3_constructor_list * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_alloc((sizeof(Z3_constructor_list) + sizeof(value) - 1) / sizeof(value), Abstract_tag);
  *((Z3_constructor_list *) Bp_val(_v1)) = *_c2;
  return _v1;
}

int camlidl_transl_table_z3_enum_1[3] = {
  Z3_L_FALSE,
  Z3_L_UNDEF,
  Z3_L_TRUE,
};

int camlidl_ml2c_z3_enum_lbool(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_1[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_lbool(int _c1)
{
  value _v2;
  switch(_c1) {
  case Z3_L_FALSE: _v2 = Val_int(0); break;
  case Z3_L_UNDEF: _v2 = Val_int(1); break;
  case Z3_L_TRUE: _v2 = Val_int(2); break;
  default: caml_invalid_argument("enum lbool: bad enum lbool value");
  }
  return _v2;
}

void camlidl_ml2c_z3_Z3_lbool(value _v1, Z3_lbool * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_lbool(_v1);
}

value camlidl_c2ml_z3_Z3_lbool(Z3_lbool * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_lbool((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_2[2] = {
  Z3_INT_SYMBOL,
  Z3_STRING_SYMBOL,
};

int camlidl_ml2c_z3_enum_symbol_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_2[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_symbol_kind(int _c1)
{
  value _v2;
  switch(_c1) {
  case Z3_INT_SYMBOL: _v2 = Val_int(0); break;
  case Z3_STRING_SYMBOL: _v2 = Val_int(1); break;
  default: caml_invalid_argument("enum symbol_kind: bad enum symbol_kind value");
  }
  return _v2;
}

void camlidl_ml2c_z3_Z3_symbol_kind(value _v1, Z3_symbol_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_symbol_kind(_v1);
}

value camlidl_c2ml_z3_Z3_symbol_kind(Z3_symbol_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_symbol_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_3[9] = {
  Z3_PARAMETER_INT,
  Z3_PARAMETER_DOUBLE,
  Z3_PARAMETER_RATIONAL,
  Z3_PARAMETER_SYMBOL,
  Z3_PARAMETER_SORT,
  Z3_PARAMETER_AST,
  Z3_PARAMETER_FUNC_DECL,
  Z3_PARAMETER_INTERNAL,
  Z3_PARAMETER_ZSTRING,
};

int camlidl_ml2c_z3_enum_parameter_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_3[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_parameter_kind(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_3, 9, "enum parameter_kind: bad enum parameter_kind value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_parameter_kind(value _v1, Z3_parameter_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_parameter_kind(_v1);
}

value camlidl_c2ml_z3_Z3_parameter_kind(Z3_parameter_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_parameter_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_4[18] = {
  Z3_UNINTERPRETED_SORT,
  Z3_BOOL_SORT,
  Z3_INT_SORT,
  Z3_REAL_SORT,
  Z3_BV_SORT,
  Z3_ARRAY_SORT,
  Z3_DATATYPE_SORT,
  Z3_RELATION_SORT,
  Z3_FINITE_DOMAIN_SORT,
  Z3_FLOATING_POINT_SORT,
  Z3_ROUNDING_MODE_SORT,
  Z3_SEQ_SORT,
  Z3_RE_SORT,
  Z3_CHAR_SORT,
  Z3_TYPE_VAR,
  Z3_FINITE_FIELD_SORT,
  Z3_COMPLEX_SORT,
  Z3_UNKNOWN_SORT,
};

int camlidl_ml2c_z3_enum_sort_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_4[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_sort_kind(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_4, 18, "enum sort_kind: bad enum sort_kind value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_sort_kind(value _v1, Z3_sort_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_sort_kind(_v1);
}

value camlidl_c2ml_z3_Z3_sort_kind(Z3_sort_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_sort_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_5[7] = {
  Z3_NUMERAL_AST,
  Z3_APP_AST,
  Z3_VAR_AST,
  Z3_QUANTIFIER_AST,
  Z3_SORT_AST,
  Z3_FUNC_DECL_AST,
  Z3_UNKNOWN_AST,
};

int camlidl_ml2c_z3_enum_ast_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_5[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_ast_kind(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_5, 7, "enum ast_kind: bad enum ast_kind value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_ast_kind(value _v1, Z3_ast_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_ast_kind(_v1);
}

value camlidl_c2ml_z3_Z3_ast_kind(Z3_ast_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_ast_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_6[304] = {
  Z3_OP_TRUE,
  Z3_OP_FALSE,
  Z3_OP_EQ,
  Z3_OP_DISTINCT,
  Z3_OP_ITE,
  Z3_OP_AND,
  Z3_OP_OR,
  Z3_OP_IFF,
  Z3_OP_XOR,
  Z3_OP_NOT,
  Z3_OP_IMPLIES,
  Z3_OP_OEQ,
  Z3_OP_ANUM,
  Z3_OP_AGNUM,
  Z3_OP_LE,
  Z3_OP_GE,
  Z3_OP_LT,
  Z3_OP_GT,
  Z3_OP_ADD,
  Z3_OP_SUB,
  Z3_OP_UMINUS,
  Z3_OP_MUL,
  Z3_OP_DIV,
  Z3_OP_IDIV,
  Z3_OP_REM,
  Z3_OP_MOD,
  Z3_OP_TO_REAL,
  Z3_OP_TO_INT,
  Z3_OP_IS_INT,
  Z3_OP_POWER,
  Z3_OP_ABS,
  Z3_OP_COMPLEX,
  Z3_OP_REAL_PART,
  Z3_OP_IMAG_PART,
  Z3_OP_STORE,
  Z3_OP_SELECT,
  Z3_OP_CONST_ARRAY,
  Z3_OP_ARRAY_MAP,
  Z3_OP_ARRAY_DEFAULT,
  Z3_OP_SET_UNION,
  Z3_OP_SET_INTERSECT,
  Z3_OP_SET_DIFFERENCE,
  Z3_OP_SET_COMPLEMENT,
  Z3_OP_SET_SUBSET,
  Z3_OP_AS_ARRAY,
  Z3_OP_ARRAY_EXT,
  Z3_OP_BNUM,
  Z3_OP_BIT1,
  Z3_OP_BIT0,
  Z3_OP_BNEG,
  Z3_OP_BADD,
  Z3_OP_BSUB,
  Z3_OP_BMUL,
  Z3_OP_BSDIV,
  Z3_OP_BUDIV,
  Z3_OP_BSREM,
  Z3_OP_BUREM,
  Z3_OP_BSMOD,
  Z3_OP_BSDIV0,
  Z3_OP_BUDIV0,
  Z3_OP_BSREM0,
  Z3_OP_BUREM0,
  Z3_OP_BSMOD0,
  Z3_OP_ULEQ,
  Z3_OP_SLEQ,
  Z3_OP_UGEQ,
  Z3_OP_SGEQ,
  Z3_OP_ULT,
  Z3_OP_SLT,
  Z3_OP_UGT,
  Z3_OP_SGT,
  Z3_OP_BAND,
  Z3_OP_BOR,
  Z3_OP_BNOT,
  Z3_OP_BXOR,
  Z3_OP_BNAND,
  Z3_OP_BNOR,
  Z3_OP_BXNOR,
  Z3_OP_CONCAT,
  Z3_OP_SIGN_EXT,
  Z3_OP_ZERO_EXT,
  Z3_OP_EXTRACT,
  Z3_OP_REPEAT,
  Z3_OP_BREDOR,
  Z3_OP_BREDAND,
  Z3_OP_BCOMP,
  Z3_OP_BSHL,
  Z3_OP_BLSHR,
  Z3_OP_BASHR,
  Z3_OP_ROTATE_LEFT,
  Z3_OP_ROTATE_RIGHT,
  Z3_OP_EXT_ROTATE_LEFT,
  Z3_OP_EXT_ROTATE_RIGHT,
  Z3_OP_BIT2BOOL,
  Z3_OP_INT2BV,
  Z3_OP_BV2INT,
  Z3_OP_SBV2INT,
  Z3_OP_CARRY,
  Z3_OP_XOR3,
  Z3_OP_BSMUL_NO_OVFL,
  Z3_OP_BUMUL_NO_OVFL,
  Z3_OP_BSMUL_NO_UDFL,
  Z3_OP_BSDIV_I,
  Z3_OP_BUDIV_I,
  Z3_OP_BSREM_I,
  Z3_OP_BUREM_I,
  Z3_OP_BSMOD_I,
  Z3_OP_MKBV,
  Z3_OP_PR_UNDEF,
  Z3_OP_PR_TRUE,
  Z3_OP_PR_ASSERTED,
  Z3_OP_PR_GOAL,
  Z3_OP_PR_MODUS_PONENS,
  Z3_OP_PR_REFLEXIVITY,
  Z3_OP_PR_SYMMETRY,
  Z3_OP_PR_TRANSITIVITY,
  Z3_OP_PR_TRANSITIVITY_STAR,
  Z3_OP_PR_MONOTONICITY,
  Z3_OP_PR_QUANT_INTRO,
  Z3_OP_PR_BIND,
  Z3_OP_PR_DISTRIBUTIVITY,
  Z3_OP_PR_AND_ELIM,
  Z3_OP_PR_NOT_OR_ELIM,
  Z3_OP_PR_REWRITE,
  Z3_OP_PR_REWRITE_STAR,
  Z3_OP_PR_PULL_QUANT,
  Z3_OP_PR_PUSH_QUANT,
  Z3_OP_PR_ELIM_UNUSED_VARS,
  Z3_OP_PR_DER,
  Z3_OP_PR_QUANT_INST,
  Z3_OP_PR_HYPOTHESIS,
  Z3_OP_PR_LEMMA,
  Z3_OP_PR_UNIT_RESOLUTION,
  Z3_OP_PR_IFF_TRUE,
  Z3_OP_PR_IFF_FALSE,
  Z3_OP_PR_COMMUTATIVITY,
  Z3_OP_PR_DEF_AXIOM,
  Z3_OP_PR_ASSUMPTION_ADD,
  Z3_OP_PR_LEMMA_ADD,
  Z3_OP_PR_REDUNDANT_DEL,
  Z3_OP_PR_CLAUSE_TRAIL,
  Z3_OP_PR_DEF_INTRO,
  Z3_OP_PR_APPLY_DEF,
  Z3_OP_PR_IFF_OEQ,
  Z3_OP_PR_NNF_POS,
  Z3_OP_PR_NNF_NEG,
  Z3_OP_PR_SKOLEMIZE,
  Z3_OP_PR_MODUS_PONENS_OEQ,
  Z3_OP_PR_TH_LEMMA,
  Z3_OP_PR_HYPER_RESOLVE,
  Z3_OP_PR_TH_ASSUMPTION_ADD,
  Z3_OP_PR_TH_LEMMA_ADD,
  Z3_OP_RA_STORE,
  Z3_OP_RA_EMPTY,
  Z3_OP_RA_IS_EMPTY,
  Z3_OP_RA_JOIN,
  Z3_OP_RA_UNION,
  Z3_OP_RA_WIDEN,
  Z3_OP_RA_PROJECT,
  Z3_OP_RA_FILTER,
  Z3_OP_RA_NEGATION_FILTER,
  Z3_OP_RA_RENAME,
  Z3_OP_RA_COMPLEMENT,
  Z3_OP_RA_SELECT,
  Z3_OP_RA_CLONE,
  Z3_OP_FD_CONSTANT,
  Z3_OP_FD_LT,
  Z3_OP_SEQ_UNIT,
  Z3_OP_SEQ_EMPTY,
  Z3_OP_SEQ_CONCAT,
  Z3_OP_SEQ_PREFIX,
  Z3_OP_SEQ_SUFFIX,
  Z3_OP_SEQ_CONTAINS,
  Z3_OP_SEQ_EXTRACT,
  Z3_OP_SEQ_REPLACE,
  Z3_OP_SEQ_REPLACE_RE,
  Z3_OP_SEQ_REPLACE_RE_ALL,
  Z3_OP_SEQ_REPLACE_ALL,
  Z3_OP_SEQ_AT,
  Z3_OP_SEQ_NTH,
  Z3_OP_SEQ_LENGTH,
  Z3_OP_SEQ_INDEX,
  Z3_OP_SEQ_LAST_INDEX,
  Z3_OP_SEQ_TO_RE,
  Z3_OP_SEQ_IN_RE,
  Z3_OP_SEQ_MAP,
  Z3_OP_SEQ_MAPI,
  Z3_OP_SEQ_FOLDL,
  Z3_OP_SEQ_FOLDLI,
  Z3_OP_SEQ_POWER,
  Z3_OP_STR_TO_INT,
  Z3_OP_INT_TO_STR,
  Z3_OP_UBV_TO_STR,
  Z3_OP_SBV_TO_STR,
  Z3_OP_STR_TO_CODE,
  Z3_OP_STR_FROM_CODE,
  Z3_OP_STRING_LT,
  Z3_OP_STRING_LE,
  Z3_OP_RE_PLUS,
  Z3_OP_RE_STAR,
  Z3_OP_RE_OPTION,
  Z3_OP_RE_CONCAT,
  Z3_OP_RE_UNION,
  Z3_OP_RE_RANGE,
  Z3_OP_RE_DIFF,
  Z3_OP_RE_INTERSECT,
  Z3_OP_RE_LOOP,
  Z3_OP_RE_POWER,
  Z3_OP_RE_COMPLEMENT,
  Z3_OP_RE_EMPTY_SET,
  Z3_OP_RE_FULL_SET,
  Z3_OP_RE_FULL_CHAR_SET,
  Z3_OP_RE_OF_PRED,
  Z3_OP_RE_REVERSE,
  Z3_OP_RE_DERIVATIVE,
  Z3_OP_CHAR_CONST,
  Z3_OP_CHAR_LE,
  Z3_OP_CHAR_TO_INT,
  Z3_OP_CHAR_TO_BV,
  Z3_OP_CHAR_FROM_BV,
  Z3_OP_CHAR_IS_DIGIT,
  Z3_OP_LABEL,
  Z3_OP_LABEL_LIT,
  Z3_OP_DT_CONSTRUCTOR,
  Z3_OP_DT_RECOGNISER,
  Z3_OP_DT_IS,
  Z3_OP_DT_ACCESSOR,
  Z3_OP_DT_UPDATE_FIELD,
  Z3_OP_PB_AT_MOST,
  Z3_OP_PB_AT_LEAST,
  Z3_OP_PB_LE,
  Z3_OP_PB_GE,
  Z3_OP_PB_EQ,
  Z3_OP_SPECIAL_RELATION_LO,
  Z3_OP_SPECIAL_RELATION_PO,
  Z3_OP_SPECIAL_RELATION_PLO,
  Z3_OP_SPECIAL_RELATION_TO,
  Z3_OP_SPECIAL_RELATION_TC,
  Z3_OP_SPECIAL_RELATION_TRC,
  Z3_OP_FPA_RM_NEAREST_TIES_TO_EVEN,
  Z3_OP_FPA_RM_NEAREST_TIES_TO_AWAY,
  Z3_OP_FPA_RM_TOWARD_POSITIVE,
  Z3_OP_FPA_RM_TOWARD_NEGATIVE,
  Z3_OP_FPA_RM_TOWARD_ZERO,
  Z3_OP_FPA_NUM,
  Z3_OP_FPA_PLUS_INF,
  Z3_OP_FPA_MINUS_INF,
  Z3_OP_FPA_NAN,
  Z3_OP_FPA_PLUS_ZERO,
  Z3_OP_FPA_MINUS_ZERO,
  Z3_OP_FPA_ADD,
  Z3_OP_FPA_SUB,
  Z3_OP_FPA_NEG,
  Z3_OP_FPA_MUL,
  Z3_OP_FPA_DIV,
  Z3_OP_FPA_REM,
  Z3_OP_FPA_ABS,
  Z3_OP_FPA_MIN,
  Z3_OP_FPA_MAX,
  Z3_OP_FPA_FMA,
  Z3_OP_FPA_SQRT,
  Z3_OP_FPA_ROUND_TO_INTEGRAL,
  Z3_OP_FPA_EQ,
  Z3_OP_FPA_LT,
  Z3_OP_FPA_GT,
  Z3_OP_FPA_LE,
  Z3_OP_FPA_GE,
  Z3_OP_FPA_IS_NAN,
  Z3_OP_FPA_IS_INF,
  Z3_OP_FPA_IS_ZERO,
  Z3_OP_FPA_IS_NORMAL,
  Z3_OP_FPA_IS_SUBNORMAL,
  Z3_OP_FPA_IS_NEGATIVE,
  Z3_OP_FPA_IS_POSITIVE,
  Z3_OP_FPA_FP,
  Z3_OP_FPA_TO_FP,
  Z3_OP_FPA_TO_FP_UNSIGNED,
  Z3_OP_FPA_TO_UBV,
  Z3_OP_FPA_TO_SBV,
  Z3_OP_FPA_TO_REAL,
  Z3_OP_FPA_TO_IEEE_BV,
  Z3_OP_FPA_BVWRAP,
  Z3_OP_FPA_BV2RM,
  Z3_OP_FINITE_SET_EMPTY,
  Z3_OP_FINITE_SET_SINGLETON,
  Z3_OP_FINITE_SET_UNION,
  Z3_OP_FINITE_SET_INTERSECT,
  Z3_OP_FINITE_SET_DIFFERENCE,
  Z3_OP_FINITE_SET_IN,
  Z3_OP_FINITE_SET_SIZE,
  Z3_OP_FINITE_SET_SUBSET,
  Z3_OP_FINITE_SET_MAP,
  Z3_OP_FINITE_SET_FILTER,
  Z3_OP_FINITE_SET_RANGE,
  Z3_OP_FINITE_SET_EXT,
  Z3_OP_FINITE_SET_MAP_INVERSE,
  Z3_OP_INTERNAL,
  Z3_OP_RECURSIVE,
  Z3_OP_UNINTERPRETED,
  Z3_OP_FF_NUM,
  Z3_OP_FF_ADD,
  Z3_OP_FF_MUL,
  Z3_OP_FF_NEG,
  Z3_OP_FF_BITSUM,
};

int camlidl_ml2c_z3_enum_decl_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_6[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_decl_kind(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_6, 304, "enum decl_kind: bad enum decl_kind value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_decl_kind(value _v1, Z3_decl_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_decl_kind(_v1);
}

value camlidl_c2ml_z3_Z3_decl_kind(Z3_decl_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_decl_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_7[7] = {
  Z3_PK_UINT,
  Z3_PK_BOOL,
  Z3_PK_DOUBLE,
  Z3_PK_SYMBOL,
  Z3_PK_STRING,
  Z3_PK_OTHER,
  Z3_PK_INVALID,
};

int camlidl_ml2c_z3_enum_param_kind(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_7[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_param_kind(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_7, 7, "enum param_kind: bad enum param_kind value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_param_kind(value _v1, Z3_param_kind * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_param_kind(_v1);
}

value camlidl_c2ml_z3_Z3_param_kind(Z3_param_kind * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_param_kind((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_8[3] = {
  Z3_PRINT_SMTLIB_FULL,
  Z3_PRINT_LOW_LEVEL,
  Z3_PRINT_SMTLIB2_COMPLIANT,
};

int camlidl_ml2c_z3_enum_ast_print_mode(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_8[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_ast_print_mode(int _c1)
{
  value _v2;
  switch(_c1) {
  case Z3_PRINT_SMTLIB_FULL: _v2 = Val_int(0); break;
  case Z3_PRINT_LOW_LEVEL: _v2 = Val_int(1); break;
  case Z3_PRINT_SMTLIB2_COMPLIANT: _v2 = Val_int(2); break;
  default: caml_invalid_argument("enum ast_print_mode: bad enum ast_print_mode value");
  }
  return _v2;
}

void camlidl_ml2c_z3_Z3_ast_print_mode(value _v1, Z3_ast_print_mode * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_ast_print_mode(_v1);
}

value camlidl_c2ml_z3_Z3_ast_print_mode(Z3_ast_print_mode * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_ast_print_mode((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_9[13] = {
  Z3_OK,
  Z3_SORT_ERROR,
  Z3_IOB,
  Z3_INVALID_ARG,
  Z3_PARSER_ERROR,
  Z3_NO_PARSER,
  Z3_INVALID_PATTERN,
  Z3_MEMOUT_FAIL,
  Z3_FILE_ACCESS_ERROR,
  Z3_INTERNAL_FATAL,
  Z3_INVALID_USAGE,
  Z3_DEC_REF_ERROR,
  Z3_EXCEPTION,
};

int camlidl_ml2c_z3_enum_error_code(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_9[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_error_code(int _c1)
{
  value _v2;
  _v2 = camlidl_find_enum(_c1, camlidl_transl_table_z3_enum_9, 13, "enum error_code: bad enum error_code value");
  return _v2;
}

void camlidl_ml2c_z3_Z3_error_code(value _v1, Z3_error_code * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_error_code(_v1);
}

value camlidl_c2ml_z3_Z3_error_code(Z3_error_code * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_error_code((*_c2));
  return _v1;
}

int camlidl_transl_table_z3_enum_10[4] = {
  Z3_GOAL_PRECISE,
  Z3_GOAL_UNDER,
  Z3_GOAL_OVER,
  Z3_GOAL_UNDER_OVER,
};

int camlidl_ml2c_z3_enum_goal_prec(value _v1)
{
  int _c2;
  _c2 = camlidl_transl_table_z3_enum_10[Int_val(_v1)];
  return _c2;
}

value camlidl_c2ml_z3_enum_goal_prec(int _c1)
{
  value _v2;
  switch(_c1) {
  case Z3_GOAL_PRECISE: _v2 = Val_int(0); break;
  case Z3_GOAL_UNDER: _v2 = Val_int(1); break;
  case Z3_GOAL_OVER: _v2 = Val_int(2); break;
  case Z3_GOAL_UNDER_OVER: _v2 = Val_int(3); break;
  default: caml_invalid_argument("enum goal_prec: bad enum goal_prec value");
  }
  return _v2;
}

void camlidl_ml2c_z3_Z3_goal_prec(value _v1, Z3_goal_prec * _c2, camlidl_ctx _ctx)
{
  (*_c2) = camlidl_ml2c_z3_enum_goal_prec(_v1);
}

value camlidl_c2ml_z3_Z3_goal_prec(Z3_goal_prec * _c2, camlidl_ctx _ctx)
{
value _v1;
  _v1 = camlidl_c2ml_z3_enum_goal_prec((*_c2));
  return _v1;
}

value camlidl_z3_Z3_global_param_set(
	value _v_x0,
	value _v_x1)
{
  Z3_string x0; /*in*/
  Z3_string x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  Z3_global_param_set(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_global_param_reset_all(value _unit)
{
  Z3_global_param_reset_all();
  return Val_unit;
}

value camlidl_z3_Z3_global_param_get(
	value _v_x0)
{
  Z3_string x0; /*in*/
  Z3_string_opt *x1; /*out*/
  Z3_string_opt _c1;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  x1 = &_c1;
  Z3_global_param_get(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string_opt(&*x1, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_config(value _unit)
{
  Z3_config _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  _res = Z3_mk_config();
  _vres = camlidl_c2ml_z3_Z3_config(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_del_config(
	value _v_x0)
{
  Z3_config x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_config(_v_x0, &x0, _ctx);
  Z3_del_config(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_set_param_value(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_config x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_config(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_set_param_value(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_update_param_value(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_update_param_value(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_get_global_param_descrs(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_get_global_param_descrs(x0);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_interrupt(
	value _v_x0)
{
  Z3_context x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  Z3_interrupt(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_enable_concurrent_dec_ref(
	value _v_x0)
{
  Z3_context x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  Z3_enable_concurrent_dec_ref(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_mk_params(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_params _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_params(x0);
  _vres = camlidl_c2ml_z3_Z3_params(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_params_set_bool(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_symbol x2; /*in*/
  bool x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  Z3_params_set_bool(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_params_set_uint(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_symbol x2; /*in*/
  unsigned int x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  Z3_params_set_uint(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_params_set_double(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_symbol x2; /*in*/
  double x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  x3 = Double_val(_v_x3);
  Z3_params_set_double(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_params_set_symbol(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_symbol x2; /*in*/
  Z3_symbol x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x3, &x3, _ctx);
  Z3_params_set_symbol(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_params_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  _res = Z3_params_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_params_validate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_params x1; /*in*/
  Z3_param_descrs x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x2, &x2, _ctx);
  Z3_params_validate(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_param_descrs_get_kind(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_param_descrs x1; /*in*/
  Z3_symbol x2; /*in*/
  Z3_param_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  _res = Z3_param_descrs_get_kind(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_param_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_param_descrs_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_param_descrs x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x1, &x1, _ctx);
  _res = Z3_param_descrs_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_param_descrs_get_name(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_param_descrs x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_param_descrs_get_name(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_param_descrs_get_documentation(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_param_descrs x1; /*in*/
  Z3_symbol x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  _res = Z3_param_descrs_get_documentation(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_param_descrs_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_param_descrs x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_param_descrs(_v_x1, &x1, _ctx);
  _res = Z3_param_descrs_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int_symbol(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  int x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_mk_int_symbol(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_string_symbol(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_string_symbol(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_uninterpreted_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_mk_uninterpreted_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_type_variable(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_mk_type_variable(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bool_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_bool_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_int_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_real_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_real_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_complex_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_complex_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_complex(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_complex(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_real_part(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_real_part(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_imag_part(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_imag_part(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bv_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_mk_bv_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_domain_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned long long x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  x2 = Int64_val(_v_x2);
  _res = Z3_mk_finite_domain_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_field_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_finite_field_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_finite_field_sort_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_finite_field_sort_size(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ff_add(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_ff_add(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ff_mul(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_ff_mul(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ff_neg(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_ff_neg(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ff_bitsum(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_ff_bitsum(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_array_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_array_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_array_sort_n(
	value _v_x0,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_sort *x2; /*in*/
  Z3_sort x3; /*in*/
  Z3_sort _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  camlidl_ml2c_z3_Z3_sort(_v_x3, &x3, _ctx);
  _res = Z3_mk_array_sort_n(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_tuple_sort(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol *x3; /*in*/
  Z3_sort *x4; /*in*/
  Z3_func_decl *x5; /*out*/
  Z3_func_decl *x6; /*out*/
  Z3_sort _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  Z3_func_decl _c7;
  mlsize_t _c8;
  value _v9;
  value _vresult;
  value _vres[3] = { Val_unit, Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x4[_c5], _ctx);
  }
  x2 = _c4;
  x5 = &_c7;
  x6 = camlidl_malloc(x2 * sizeof(Z3_func_decl ), _ctx);
  _res = Z3_mk_tuple_sort(x0, x1, x2, x3, x4, x5, x6);
  Begin_roots_block(_vres, 3)
    _vres[0] = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
    _vres[1] = camlidl_c2ml_z3_Z3_func_decl(&*x5, _ctx);
    _vres[2] = camlidl_alloc(x2, 0);
    Begin_root(_vres[2])
      for (_c8 = 0; _c8 < x2; _c8++) {
        _v9 = camlidl_c2ml_z3_Z3_func_decl(&x6[_c8], _ctx);
        caml_modify(&Field(_vres[2], _c8), _v9);
      }
    End_roots()
    _vresult = camlidl_alloc_small(3, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
    Field(_vresult, 2) = _vres[2];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_mk_enumeration_sort(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol *x3; /*in*/
  Z3_func_decl *x4; /*out*/
  Z3_func_decl *x5; /*out*/
  Z3_sort _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  value _v5;
  mlsize_t _c6;
  value _v7;
  value _vresult;
  value _vres[3] = { Val_unit, Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  x4 = camlidl_malloc(x2 * sizeof(Z3_func_decl ), _ctx);
  x5 = camlidl_malloc(x2 * sizeof(Z3_func_decl ), _ctx);
  _res = Z3_mk_enumeration_sort(x0, x1, x2, x3, x4, x5);
  Begin_roots_block(_vres, 3)
    _vres[0] = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
    _vres[1] = camlidl_alloc(x2, 0);
    Begin_root(_vres[1])
      for (_c4 = 0; _c4 < x2; _c4++) {
        _v5 = camlidl_c2ml_z3_Z3_func_decl(&x4[_c4], _ctx);
        caml_modify(&Field(_vres[1], _c4), _v5);
      }
    End_roots()
    _vres[2] = camlidl_alloc(x2, 0);
    Begin_root(_vres[2])
      for (_c6 = 0; _c6 < x2; _c6++) {
        _v7 = camlidl_c2ml_z3_Z3_func_decl(&x5[_c6], _ctx);
        caml_modify(&Field(_vres[2], _c6), _v7);
      }
    End_roots()
    _vresult = camlidl_alloc_small(3, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
    Field(_vresult, 2) = _vres[2];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_mk_list_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_func_decl *x3; /*out*/
  Z3_func_decl *x4; /*out*/
  Z3_func_decl *x5; /*out*/
  Z3_func_decl *x6; /*out*/
  Z3_func_decl *x7; /*out*/
  Z3_func_decl *x8; /*out*/
  Z3_sort _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  Z3_func_decl _c1;
  Z3_func_decl _c2;
  Z3_func_decl _c3;
  Z3_func_decl _c4;
  Z3_func_decl _c5;
  Z3_func_decl _c6;
  value _vresult;
  value _vres[7] = { Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  x3 = &_c1;
  x4 = &_c2;
  x5 = &_c3;
  x6 = &_c4;
  x7 = &_c5;
  x8 = &_c6;
  _res = Z3_mk_list_sort(x0, x1, x2, x3, x4, x5, x6, x7, x8);
  Begin_roots_block(_vres, 7)
    _vres[0] = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
    _vres[1] = camlidl_c2ml_z3_Z3_func_decl(&*x3, _ctx);
    _vres[2] = camlidl_c2ml_z3_Z3_func_decl(&*x4, _ctx);
    _vres[3] = camlidl_c2ml_z3_Z3_func_decl(&*x5, _ctx);
    _vres[4] = camlidl_c2ml_z3_Z3_func_decl(&*x6, _ctx);
    _vres[5] = camlidl_c2ml_z3_Z3_func_decl(&*x7, _ctx);
    _vres[6] = camlidl_c2ml_z3_Z3_func_decl(&*x8, _ctx);
    _vresult = camlidl_alloc_small(7, 0);
    for (mlsize_t _c7 = 0; _c7 < 7; _c7++) Field(_vresult, _c7) = _vres[_c7];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_mk_constructor(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x4,
	value _v_x5,
	value _v_x6)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_symbol x2; /*in*/
  unsigned int x3; /*in*/
  Z3_symbol *x4; /*in*/
  Z3_sort_opt *x5; /*in*/
  unsigned int *x6; /*in*/
  Z3_constructor _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x2, &x2, _ctx);
  _c1 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x4, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x4[_c2], _ctx);
  }
  x3 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_sort_opt const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_sort_opt(_v6, &x5[_c5], _ctx);
  }
  x3 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(unsigned int const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    x6[_c8] = Int_val(_v9);
  }
  x3 = _c7;
  _res = Z3_mk_constructor(x0, x1, x2, x3, x4, x5, x6);
  _vres = camlidl_c2ml_z3_Z3_constructor(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_constructor_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_constructor(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_del_constructor(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_constructor x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_constructor(_v_x1, &x1, _ctx);
  Z3_del_constructor(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_mk_polymorphic_datatype(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_constructor *x5; /*in*/
  Z3_sort _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_constructor const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_constructor(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  _res = Z3_mk_polymorphic_datatype(x0, x1, x2, x3, x4, x5);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_datatype_sort(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  Z3_sort _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_mk_datatype_sort(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_constructor_list(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_constructor *x2; /*in*/
  Z3_constructor_list _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_constructor const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_constructor(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_constructor_list(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_constructor_list(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_del_constructor_list(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_constructor_list x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_constructor_list(_v_x1, &x1, _ctx);
  Z3_del_constructor_list(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_mk_datatypes(
	value _v_x0,
	value _v_x2,
	value _v_x4)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_symbol *x2; /*in*/
  Z3_sort *x3; /*out*/
  Z3_constructor_list *x4; /*in*/
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  value _v8;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_constructor_list const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_constructor_list(_v6, &x4[_c5], _ctx);
  }
  x1 = _c4;
  x3 = camlidl_malloc(x1 * sizeof(Z3_sort ), _ctx);
  Z3_mk_datatypes(x0, x1, x2, x3, x4);
  _vres = camlidl_alloc(x1, 0);
  Begin_root(_vres)
    for (_c7 = 0; _c7 < x1; _c7++) {
      _v8 = camlidl_c2ml_z3_Z3_sort(&x3[_c7], _ctx);
      caml_modify(&Field(_vres, _c7), _v8);
    }
  End_roots()
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_func_decl(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_func_decl _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_func_decl(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_app(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_mk_app(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_const(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_const(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fresh_func_decl(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_func_decl _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_fresh_func_decl(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fresh_const(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_fresh_const(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_rec_func_decl(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_func_decl _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_rec_func_decl(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_add_rec_def(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast x4; /*in*/
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  Z3_add_rec_def(x0, x1, x2, x3, x4);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_mk_true(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_true(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_false(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_false(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_eq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_eq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_distinct(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_distinct(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_not(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_not(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ite(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_ite(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_iff(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_iff(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_implies(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_implies(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_xor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_xor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_and(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_and(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_or(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_or(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_add(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_add(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_mul(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_mul(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_sub(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_sub(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_unary_minus(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_unary_minus(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_div(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_div(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_mod(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_mod(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_rem(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_rem(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_power(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_power(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_abs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_abs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_gt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_gt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_ge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_divides(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_divides(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int2real(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_int2real(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_real2int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_real2int(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_is_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_is_int(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvnot(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_bvnot(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvredand(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_bvredand(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvredor(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_bvredor(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvand(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvand(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvxor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvxor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvnand(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvnand(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvnor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvnor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvxnor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvxnor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvneg(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_bvneg(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvadd(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvadd(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsub(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsub(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvmul(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvmul(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvudiv(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvudiv(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsdiv(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsdiv(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvurem(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvurem(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsrem(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsrem(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsmod(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsmod(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvult(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvult(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvslt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvslt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvule(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvule(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsle(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsle(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvuge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvuge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvugt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvugt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsgt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsgt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_concat(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_concat(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_extract(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_extract(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_sign_ext(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_sign_ext(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_zero_ext(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_zero_ext(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_repeat(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_repeat(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bit2bool(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bit2bool(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvshl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvshl(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvlshr(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvlshr(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvashr(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvashr(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_rotate_left(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_rotate_left(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_rotate_right(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_rotate_right(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ext_rotate_left(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_ext_rotate_left(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ext_rotate_right(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_ext_rotate_right(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int2bv(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_int2bv(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bv2int(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_mk_bv2int(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvadd_no_overflow(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  _res = Z3_mk_bvadd_no_overflow(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvadd_no_underflow(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvadd_no_underflow(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsub_no_overflow(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsub_no_overflow(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsub_no_underflow(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  _res = Z3_mk_bvsub_no_underflow(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvsdiv_no_overflow(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvsdiv_no_overflow(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvneg_no_overflow(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_bvneg_no_overflow(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvmul_no_overflow(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  _res = Z3_mk_bvmul_no_overflow(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bvmul_no_underflow(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_bvmul_no_underflow(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_select(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_select(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_select_n(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_mk_select_n(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_store(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_store(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_store_n(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  _res = Z3_mk_store_n(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_const_array(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_const_array(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_map(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_mk_map(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_array_default(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_array_default(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_as_array(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_mk_as_array(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_set_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_empty_set(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_empty_set(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_full_set(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_full_set(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_add(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_set_add(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_del(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_set_del(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_union(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_set_union(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_intersect(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_set_intersect(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_difference(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_set_difference(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_complement(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_set_complement(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_member(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_set_member(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_set_subset(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_set_subset(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_array_ext(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_array_ext(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_finite_set_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_finite_set_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_finite_set_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_finite_set_sort_basis(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_finite_set_sort_basis(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_empty(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_finite_set_empty(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_singleton(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_finite_set_singleton(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_union(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_union(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_intersect(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_intersect(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_difference(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_difference(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_member(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_member(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_finite_set_size(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_subset(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_subset(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_map(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_map(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_filter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_filter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_finite_set_range(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_finite_set_range(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_numeral(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_numeral(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_real(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  int x1; /*in*/
  int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_real(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_real_int64(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  long long x1; /*in*/
  long long x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int64_val(_v_x1);
  x2 = Int64_val(_v_x2);
  _res = Z3_mk_real_int64(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  int x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_int(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_unsigned_int(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_unsigned_int(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int64(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  long long x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int64_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_int64(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_unsigned_int64(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned long long x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int64_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_unsigned_int64(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bv_numeral(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  bool *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(bool const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_bool(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_bv_numeral(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_seq_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_seq_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_seq_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_seq_sort_basis(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_seq_sort_basis(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_re_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_re_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_re_sort_basis(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_re_sort_basis(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_string_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_string_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_char_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_string_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_string_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_char_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_char_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_lstring(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_string x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  _res = Z3_mk_lstring(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_u32string(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(unsigned int const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    x2[_c2] = Int_val(_v3);
  }
  x1 = _c1;
  _res = Z3_mk_u32string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_string(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_string_length(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_string_length(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_string_contents(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int *x3; /*out*/
  mlsize_t _c1;
  value _v2;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  x3 = camlidl_malloc(x2 * sizeof(unsigned int ), _ctx);
  Z3_get_string_contents(x0, x1, x2, x3);
  _vres = camlidl_alloc(x2, 0);
  for (_c1 = 0; _c1 < x2; _c1++) {
    _v2 = Val_int(x3[_c1]);
    caml_modify(&Field(_vres, _c1), _v2);
  }
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_empty(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_seq_empty(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_unit(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_seq_unit(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_concat(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_seq_concat(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_prefix(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_prefix(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_suffix(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_suffix(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_contains(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_contains(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_str_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_str_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_str_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_str_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_extract(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_extract(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_replace(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_replace(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_replace_all(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_replace_all(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_replace_re(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_replace_re(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_replace_re_all(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_replace_re_all(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_at(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_at(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_nth(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_nth(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_power(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_power(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_length(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_seq_length(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_index(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_index(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_last_index(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_last_index(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_map(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_map(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_mapi(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_mapi(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_foldl(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_seq_foldl(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_foldli(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  _res = Z3_mk_seq_foldli(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_str_to_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_str_to_int(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_int_to_str(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_int_to_str(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_string_to_code(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_string_to_code(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_string_from_code(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_string_from_code(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ubv_to_str(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_ubv_to_str(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_sbv_to_str(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_sbv_to_str(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_to_re(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_seq_to_re(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_seq_in_re(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_seq_in_re(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_plus(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_plus(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_star(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_star(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_option(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_option(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_union(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_re_union(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_concat(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_re_concat(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_range(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_re_range(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_allchar(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_allchar(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_loop(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  x3 = Int_val(_v_x3);
  _res = Z3_mk_re_loop(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_power(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_re_power(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_intersect(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_re_intersect(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_complement(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_complement(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_diff(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_re_diff(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_empty(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_empty(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_re_full(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_re_full(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_mk_char(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_char_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_to_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_char_to_int(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_to_bv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_char_to_bv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_from_bv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_char_from_bv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_char_is_digit(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_char_is_digit(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_linear_order(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_linear_order(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_partial_order(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_partial_order(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_piecewise_linear_order(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_piecewise_linear_order(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_tree_order(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_tree_order(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_transitive_closure(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_mk_transitive_closure(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_pattern(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  Z3_pattern _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_mk_pattern(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_pattern(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_bound(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_bound(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_forall(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_pattern *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_sort *x5; /*in*/
  Z3_symbol *x6; /*in*/
  Z3_ast x7; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_pattern const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_pattern(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(Z3_symbol const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    camlidl_ml2c_z3_Z3_symbol(_v9, &x6[_c8], _ctx);
  }
  x4 = _c7;
  camlidl_ml2c_z3_Z3_ast(_v_x7, &x7, _ctx);
  _res = Z3_mk_forall(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_forall_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_forall(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_mk_exists(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_pattern *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_sort *x5; /*in*/
  Z3_symbol *x6; /*in*/
  Z3_ast x7; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_pattern const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_pattern(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(Z3_symbol const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    camlidl_ml2c_z3_Z3_symbol(_v9, &x6[_c8], _ctx);
  }
  x4 = _c7;
  camlidl_ml2c_z3_Z3_ast(_v_x7, &x7, _ctx);
  _res = Z3_mk_exists(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_exists_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_exists(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_mk_quantifier(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x4,
	value _v_x6,
	value _v_x7,
	value _v_x8)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_pattern *x4; /*in*/
  unsigned int x5; /*in*/
  Z3_sort *x6; /*in*/
  Z3_symbol *x7; /*in*/
  Z3_ast x8; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _c1 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c1 * sizeof(Z3_pattern const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x4, _c2);
    camlidl_ml2c_z3_Z3_pattern(_v3, &x4[_c2], _ctx);
  }
  x3 = _c1;
  _c4 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x6, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x6[_c5], _ctx);
  }
  x5 = _c4;
  _c7 = Wosize_val(_v_x7);
  x7 = camlidl_malloc(_c7 * sizeof(Z3_symbol const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x7, _c8);
    camlidl_ml2c_z3_Z3_symbol(_v9, &x7[_c8], _ctx);
  }
  x5 = _c7;
  camlidl_ml2c_z3_Z3_ast(_v_x8, &x8, _ctx);
  _res = Z3_mk_quantifier(x0, x1, x2, x3, x4, x5, x6, x7, x8);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_quantifier_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_quantifier(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

value camlidl_z3_Z3_mk_quantifier_ex(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4,
	value _v_x6,
	value _v_x8,
	value _v_x10,
	value _v_x11,
	value _v_x12)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol x3; /*in*/
  Z3_symbol x4; /*in*/
  unsigned int x5; /*in*/
  Z3_pattern *x6; /*in*/
  unsigned int x7; /*in*/
  Z3_ast *x8; /*in*/
  unsigned int x9; /*in*/
  Z3_sort *x10; /*in*/
  Z3_symbol *x11; /*in*/
  Z3_ast x12; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  mlsize_t _c10;
  mlsize_t _c11;
  value _v12;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_symbol(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x4, &x4, _ctx);
  _c1 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c1 * sizeof(Z3_pattern const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x6, _c2);
    camlidl_ml2c_z3_Z3_pattern(_v3, &x6[_c2], _ctx);
  }
  x5 = _c1;
  _c4 = Wosize_val(_v_x8);
  x8 = camlidl_malloc(_c4 * sizeof(Z3_ast const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x8, _c5);
    camlidl_ml2c_z3_Z3_ast(_v6, &x8[_c5], _ctx);
  }
  x7 = _c4;
  _c7 = Wosize_val(_v_x10);
  x10 = camlidl_malloc(_c7 * sizeof(Z3_sort const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x10, _c8);
    camlidl_ml2c_z3_Z3_sort(_v9, &x10[_c8], _ctx);
  }
  x9 = _c7;
  _c10 = Wosize_val(_v_x11);
  x11 = camlidl_malloc(_c10 * sizeof(Z3_symbol const ), _ctx);
  for (_c11 = 0; _c11 < _c10; _c11++) {
    _v12 = Field(_v_x11, _c11);
    camlidl_ml2c_z3_Z3_symbol(_v12, &x11[_c11], _ctx);
  }
  x9 = _c10;
  camlidl_ml2c_z3_Z3_ast(_v_x12, &x12, _ctx);
  _res = Z3_mk_quantifier_ex(x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_quantifier_ex_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_quantifier_ex(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8], argv[9]);
}

value camlidl_z3_Z3_mk_forall_const(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5,
	value _v_x6)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_app *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_pattern *x5; /*in*/
  Z3_ast x6; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_pattern const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_pattern(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  camlidl_ml2c_z3_Z3_ast(_v_x6, &x6, _ctx);
  _res = Z3_mk_forall_const(x0, x1, x2, x3, x4, x5, x6);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_exists_const(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5,
	value _v_x6)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_app *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_pattern *x5; /*in*/
  Z3_ast x6; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_pattern const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_pattern(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  camlidl_ml2c_z3_Z3_ast(_v_x6, &x6, _ctx);
  _res = Z3_mk_exists_const(x0, x1, x2, x3, x4, x5, x6);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_quantifier_const(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x4,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_app *x4; /*in*/
  unsigned int x5; /*in*/
  Z3_pattern *x6; /*in*/
  Z3_ast x7; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _c1 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x4, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x4[_c2], _ctx);
  }
  x3 = _c1;
  _c4 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c4 * sizeof(Z3_pattern const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x6, _c5);
    camlidl_ml2c_z3_Z3_pattern(_v6, &x6[_c5], _ctx);
  }
  x5 = _c4;
  camlidl_ml2c_z3_Z3_ast(_v_x7, &x7, _ctx);
  _res = Z3_mk_quantifier_const(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_quantifier_const_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_quantifier_const(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_mk_quantifier_const_ex(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4,
	value _v_x6,
	value _v_x8,
	value _v_x10,
	value _v_x11)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol x3; /*in*/
  Z3_symbol x4; /*in*/
  unsigned int x5; /*in*/
  Z3_app *x6; /*in*/
  unsigned int x7; /*in*/
  Z3_pattern *x8; /*in*/
  unsigned int x9; /*in*/
  Z3_ast *x10; /*in*/
  Z3_ast x11; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_symbol(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x4, &x4, _ctx);
  _c1 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x6, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x6[_c2], _ctx);
  }
  x5 = _c1;
  _c4 = Wosize_val(_v_x8);
  x8 = camlidl_malloc(_c4 * sizeof(Z3_pattern const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x8, _c5);
    camlidl_ml2c_z3_Z3_pattern(_v6, &x8[_c5], _ctx);
  }
  x7 = _c4;
  _c7 = Wosize_val(_v_x10);
  x10 = camlidl_malloc(_c7 * sizeof(Z3_ast const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x10, _c8);
    camlidl_ml2c_z3_Z3_ast(_v9, &x10[_c8], _ctx);
  }
  x9 = _c7;
  camlidl_ml2c_z3_Z3_ast(_v_x11, &x11, _ctx);
  _res = Z3_mk_quantifier_const_ex(x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_quantifier_const_ex_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_mk_quantifier_const_ex(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);
}

value camlidl_z3_Z3_mk_lambda(
	value _v_x0,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_sort *x2; /*in*/
  Z3_symbol *x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _c4 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c4 * sizeof(Z3_symbol const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x3, _c5);
    camlidl_ml2c_z3_Z3_symbol(_v6, &x3[_c5], _ctx);
  }
  x1 = _c4;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  _res = Z3_mk_lambda(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_lambda_const(
	value _v_x0,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_app *x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_lambda_const(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_symbol_kind(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_symbol_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_get_symbol_kind(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_symbol_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_get_symbol_int(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_symbol_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_get_symbol_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_sort_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_sort_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_sort_id(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_sort_id(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_sort_to_ast(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_sort_to_ast(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_eq_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_is_eq_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_sort_kind(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_sort_kind(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_bv_sort_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_bv_sort_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_finite_domain_sort_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned long long *x2; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  unsigned long long _c1;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = &_c1;
  _res = Z3_get_finite_domain_sort_size(x0, x1, x2);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = caml_copy_int64(*x2);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_array_arity(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_array_arity(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_array_sort_domain(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_array_sort_domain(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_array_sort_domain_n(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_array_sort_domain_n(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_array_sort_range(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_array_sort_range(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_tuple_sort_mk_decl(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_tuple_sort_mk_decl(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_tuple_sort_num_fields(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_tuple_sort_num_fields(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_tuple_sort_field_decl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_tuple_sort_field_decl(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_recursive_datatype_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_is_recursive_datatype_sort(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_datatype_sort_num_constructors(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_datatype_sort_num_constructors(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_datatype_sort_constructor(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_datatype_sort_constructor(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_datatype_sort_recognizer(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_datatype_sort_recognizer(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_datatype_sort_constructor_accessor(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  x3 = Int_val(_v_x3);
  _res = Z3_get_datatype_sort_constructor_accessor(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_datatype_update_field(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_datatype_update_field(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_relation_arity(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_get_relation_arity(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_relation_column(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_relation_column(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_atmost(
	value _v_x0,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  x3 = Int_val(_v_x3);
  _res = Z3_mk_atmost(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_atleast(
	value _v_x0,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  x3 = Int_val(_v_x3);
  _res = Z3_mk_atleast(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_pble(
	value _v_x0,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  int *x3; /*in*/
  int x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _c4 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c4 * sizeof(int const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x3, _c5);
    x3[_c5] = Int_val(_v6);
  }
  x1 = _c4;
  x4 = Int_val(_v_x4);
  _res = Z3_mk_pble(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_pbge(
	value _v_x0,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  int *x3; /*in*/
  int x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _c4 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c4 * sizeof(int const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x3, _c5);
    x3[_c5] = Int_val(_v6);
  }
  x1 = _c4;
  x4 = Int_val(_v_x4);
  _res = Z3_mk_pbge(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_pbeq(
	value _v_x0,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_ast *x2; /*in*/
  int *x3; /*in*/
  int x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _c4 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c4 * sizeof(int const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x3, _c5);
    x3[_c5] = Int_val(_v6);
  }
  x1 = _c4;
  x4 = Int_val(_v_x4);
  _res = Z3_mk_pbeq(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_decl_to_ast(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_func_decl_to_ast(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_eq_func_decl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_func_decl x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_is_eq_func_decl(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_func_decl_id(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_func_decl_id(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_decl_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_kind(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_decl_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_decl_kind(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_decl_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_domain_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_domain_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_domain(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_domain(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_range(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_range(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_num_parameters(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_get_decl_num_parameters(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_parameter_kind(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_parameter_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_parameter_kind(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_parameter_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_int_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_int_parameter(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_double_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  double _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_double_parameter(x0, x1, x2);
  _vres = caml_copy_double(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_symbol_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_symbol_parameter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_sort_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_sort_parameter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_ast_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_ast_parameter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_func_decl_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_func_decl_parameter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_decl_rational_parameter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  unsigned int x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_decl_rational_parameter(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_app_to_ast(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_app x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_app(_v_x1, &x1, _ctx);
  _res = Z3_app_to_ast(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_app_decl(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_app x1; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_app(_v_x1, &x1, _ctx);
  _res = Z3_get_app_decl(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_app_num_args(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_app x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_app(_v_x1, &x1, _ctx);
  _res = Z3_get_app_num_args(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_app_arg(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_app x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_app(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_app_arg(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_eq_ast(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_is_eq_ast(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_ast_id(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_ast_id(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_ast_hash(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_ast_hash(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_sort(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_sort(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_well_sorted(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_well_sorted(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_bool_value(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_lbool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_bool_value(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_ast_kind(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast_kind _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_ast_kind(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_kind(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_app(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_app(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_ground(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_ground(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_depth(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_depth(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_numeral_ast(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_numeral_ast(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_algebraic_number(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_algebraic_number(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_to_app(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_app _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_to_app(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_app(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_to_func_decl(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_to_func_decl(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numeral_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_numeral_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numeral_binary_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_numeral_binary_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numeral_decimal_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_numeral_decimal_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numeral_double(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  double _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_numeral_double(x0, x1);
  _vres = caml_copy_double(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numerator(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_numerator(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_denominator(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_denominator(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_numeral_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  int *x2; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  int _c1;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  _res = Z3_get_numeral_int(x0, x1, x2);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = Val_int(*x2);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_numeral_uint(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int *x2; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  unsigned int _c1;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  _res = Z3_get_numeral_uint(x0, x1, x2);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = Val_int(*x2);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_numeral_uint64(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned long long *x2; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  unsigned long long _c1;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  _res = Z3_get_numeral_uint64(x0, x1, x2);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = caml_copy_int64(*x2);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_numeral_int64(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  long long *x2; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  long long _c1;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  _res = Z3_get_numeral_int64(x0, x1, x2);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = caml_copy_int64(*x2);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_numeral_rational_int64(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  long long *x2; /*out*/
  long long *x3; /*out*/
  bool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  long long _c1;
  long long _c2;
  value _vresult;
  value _vres[3] = { Val_unit, Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  x3 = &_c2;
  _res = Z3_get_numeral_rational_int64(x0, x1, x2, x3);
  Begin_roots_block(_vres, 3)
    _vres[0] = camlidl_c2ml_z3_bool(&_res, _ctx);
    _vres[1] = caml_copy_int64(*x2);
    _vres[2] = caml_copy_int64(*x3);
    _vresult = camlidl_alloc_small(3, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
    Field(_vresult, 2) = _vres[2];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_get_algebraic_number_lower(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_algebraic_number_lower(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_algebraic_number_upper(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_algebraic_number_upper(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_pattern_to_ast(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_pattern x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_pattern(_v_x1, &x1, _ctx);
  _res = Z3_pattern_to_ast(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_pattern_num_terms(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_pattern x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_pattern(_v_x1, &x1, _ctx);
  _res = Z3_get_pattern_num_terms(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_pattern(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_pattern x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_pattern(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_pattern(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_index_value(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_index_value(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_quantifier_forall(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_quantifier_forall(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_quantifier_exists(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_quantifier_exists(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_lambda(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_lambda(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_weight(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_weight(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_skolem_id(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_skolem_id(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_id(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_id(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_num_patterns(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_num_patterns(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_pattern_ast(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_pattern _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_quantifier_pattern_ast(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_pattern(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_num_no_patterns(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_num_no_patterns(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_no_pattern_ast(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_quantifier_no_pattern_ast(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_num_bound(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_num_bound(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_bound_name(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_quantifier_bound_name(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_bound_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_get_quantifier_bound_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_quantifier_body(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_quantifier_body(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplify(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_simplify(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplify_ex(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_params x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  _res = Z3_simplify_ex(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplify_get_help(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_simplify_get_help(x0);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplify_get_param_descrs(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_simplify_get_param_descrs(x0);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_update_term(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_update_term(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_substitute(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast *x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_ast const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_ast(_v6, &x4[_c5], _ctx);
  }
  x2 = _c4;
  _res = Z3_substitute(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_substitute_vars(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_substitute_vars(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_substitute_funs(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl *x3; /*in*/
  Z3_ast *x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_func_decl const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_func_decl(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_ast const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_ast(_v6, &x4[_c5], _ctx);
  }
  x2 = _c4;
  _res = Z3_substitute_funs(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_context x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_model(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_model _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_model(x0);
  _vres = camlidl_c2ml_z3_Z3_model(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_eval(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_ast x2; /*in*/
  bool x3; /*in*/
  Z3_ast_opt *x4; /*out*/
  Z3_ast_opt _c1;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  x4 = &_c1;
  Z3_model_eval(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast_opt(&*x4, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_const_interp(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_ast_opt _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_model_get_const_interp(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_opt(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_has_interp(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_func_decl x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_model_has_interp(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_func_interp(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_func_interp_opt _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_model_get_func_interp(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_interp_opt(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_num_consts(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _res = Z3_model_get_num_consts(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_const_decl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_model_get_const_decl(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_num_funcs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _res = Z3_model_get_num_funcs(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_func_decl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_model_get_func_decl(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_num_sorts(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _res = Z3_model_get_num_sorts(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_model_get_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_get_sort_universe(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_model_get_sort_universe(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_context x2; /*in*/
  Z3_model _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_model_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_model(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_is_as_array(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_is_as_array(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_as_array_func_decl(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_func_decl _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_get_as_array_func_decl(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_add_func_interp(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_func_interp _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_add_func_interp(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_func_interp(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_add_const_interp(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_add_const_interp(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_func_interp_get_num_entries(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  _res = Z3_func_interp_get_num_entries(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_interp_get_entry(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_entry _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_func_interp_get_entry(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_func_entry(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_interp_get_else(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  _res = Z3_func_interp_get_else(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_interp_set_else(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_func_interp_set_else(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_func_interp_get_arity(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  _res = Z3_func_interp_get_arity(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_interp_add_entry(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_func_interp x1; /*in*/
  Z3_ast_vector x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_interp(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_func_interp_add_entry(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_func_entry_get_value(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_entry x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_entry(_v_x1, &x1, _ctx);
  _res = Z3_func_entry_get_value(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_entry_get_num_args(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_entry x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_entry(_v_x1, &x1, _ctx);
  _res = Z3_func_entry_get_num_args(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_entry_get_arg(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_func_entry x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_entry(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_func_entry_get_arg(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_open_log(
	value _v_x0)
{
  Z3_string x0; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  _res = Z3_open_log(x0);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_append_log(
	value _v_x0)
{
  Z3_string x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  Z3_append_log(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_close_log(value _unit)
{
  Z3_close_log();
  return Val_unit;
}

value camlidl_z3_Z3_toggle_warning_messages(
	value _v_x0)
{
  bool x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_bool(_v_x0, &x0, _ctx);
  Z3_toggle_warning_messages(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_set_ast_print_mode(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_print_mode x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_print_mode(_v_x1, &x1, _ctx);
  Z3_set_ast_print_mode(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_ast_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_pattern_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_pattern x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_pattern(_v_x1, &x1, _ctx);
  _res = Z3_pattern_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_sort_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_sort_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_func_decl_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_func_decl x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x1, &x1, _ctx);
  _res = Z3_func_decl_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _res = Z3_model_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_benchmark_to_smtlib_string(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string x2; /*in*/
  Z3_string x3; /*in*/
  Z3_string x4; /*in*/
  unsigned int x5; /*in*/
  Z3_ast *x6; /*in*/
  Z3_ast x7; /*in*/
  Z3_string _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x4, &x4, _ctx);
  _c1 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x6, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x6[_c2], _ctx);
  }
  x5 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x7, &x7, _ctx);
  _res = Z3_benchmark_to_smtlib_string(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_benchmark_to_smtlib_string_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_benchmark_to_smtlib_string(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

value camlidl_z3_Z3_parse_smtlib2_string(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol *x3; /*in*/
  Z3_sort *x4; /*in*/
  unsigned int x5; /*in*/
  Z3_symbol *x6; /*in*/
  Z3_func_decl *x7; /*in*/
  Z3_ast_vector _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  mlsize_t _c10;
  mlsize_t _c11;
  value _v12;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x4[_c5], _ctx);
  }
  x2 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(Z3_symbol const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    camlidl_ml2c_z3_Z3_symbol(_v9, &x6[_c8], _ctx);
  }
  x5 = _c7;
  _c10 = Wosize_val(_v_x7);
  x7 = camlidl_malloc(_c10 * sizeof(Z3_func_decl const ), _ctx);
  for (_c11 = 0; _c11 < _c10; _c11++) {
    _v12 = Field(_v_x7, _c11);
    camlidl_ml2c_z3_Z3_func_decl(_v12, &x7[_c11], _ctx);
  }
  x5 = _c10;
  _res = Z3_parse_smtlib2_string(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_parse_smtlib2_string_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_parse_smtlib2_string(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_parse_smtlib2_file(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  unsigned int x2; /*in*/
  Z3_symbol *x3; /*in*/
  Z3_sort *x4; /*in*/
  unsigned int x5; /*in*/
  Z3_symbol *x6; /*in*/
  Z3_func_decl *x7; /*in*/
  Z3_ast_vector _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  mlsize_t _c10;
  mlsize_t _c11;
  value _v12;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c4 * sizeof(Z3_sort const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x4, _c5);
    camlidl_ml2c_z3_Z3_sort(_v6, &x4[_c5], _ctx);
  }
  x2 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(Z3_symbol const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    camlidl_ml2c_z3_Z3_symbol(_v9, &x6[_c8], _ctx);
  }
  x5 = _c7;
  _c10 = Wosize_val(_v_x7);
  x7 = camlidl_malloc(_c10 * sizeof(Z3_func_decl const ), _ctx);
  for (_c11 = 0; _c11 < _c10; _c11++) {
    _v12 = Field(_v_x7, _c11);
    camlidl_ml2c_z3_Z3_func_decl(_v12, &x7[_c11], _ctx);
  }
  x5 = _c10;
  _res = Z3_parse_smtlib2_file(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_parse_smtlib2_file_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_parse_smtlib2_file(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_eval_smtlib2_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_eval_smtlib2_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_parser_context(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_parser_context _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_parser_context(x0);
  _vres = camlidl_c2ml_z3_Z3_parser_context(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_parser_context_add_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_parser_context x1; /*in*/
  Z3_sort x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_parser_context(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  Z3_parser_context_add_sort(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_parser_context_add_decl(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_parser_context x1; /*in*/
  Z3_func_decl x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_parser_context(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  Z3_parser_context_add_decl(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_parser_context_from_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_parser_context x1; /*in*/
  Z3_string x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_parser_context(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  _res = Z3_parser_context_from_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_set_error(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_error_code x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_error_code(_v_x1, &x1, _ctx);
  Z3_set_error(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_get_version(value _unit)
{
  unsigned int *x0; /*out*/
  unsigned int *x1; /*out*/
  unsigned int *x2; /*out*/
  unsigned int *x3; /*out*/
  unsigned int _c1;
  unsigned int _c2;
  unsigned int _c3;
  unsigned int _c4;
  value _vresult;
  value _vres[4] = { Val_unit, Val_unit, Val_unit, Val_unit, };

  x0 = &_c1;
  x1 = &_c2;
  x2 = &_c3;
  x3 = &_c4;
  Z3_get_version(x0, x1, x2, x3);
  Begin_roots_block(_vres, 4)
    _vres[0] = Val_int(*x0);
    _vres[1] = Val_int(*x1);
    _vres[2] = Val_int(*x2);
    _vres[3] = Val_int(*x3);
    _vresult = camlidl_alloc_small(4, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
    Field(_vresult, 2) = _vres[2];
    Field(_vresult, 3) = _vres[3];
  End_roots()
  return _vresult;
}

value camlidl_z3_Z3_get_full_version(value _unit)
{
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  _res = Z3_get_full_version();
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_enable_trace(
	value _v_x0)
{
  Z3_string x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  Z3_enable_trace(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_disable_trace(
	value _v_x0)
{
  Z3_string x0; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_string(_v_x0, &x0, _ctx);
  Z3_disable_trace(x0);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_mk_goal(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  bool x2; /*in*/
  bool x3; /*in*/
  Z3_goal _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  _res = Z3_mk_goal(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_goal(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_precision(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  Z3_goal_prec _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_precision(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_goal_prec(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_assert(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_goal_assert(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_goal_inconsistent(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_inconsistent(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_depth(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_depth(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_reset(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  Z3_goal_reset(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_goal_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_formula(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_goal_formula(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_num_exprs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_num_exprs(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_is_decided_sat(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_is_decided_sat(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_is_decided_unsat(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_is_decided_unsat(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  Z3_context x2; /*in*/
  Z3_goal _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_goal_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_goal(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_convert_model(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  Z3_model_opt x2; /*in*/
  Z3_model_opt _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_model_opt(_v_x2, &x2, _ctx);
  _res = Z3_goal_convert_model(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_model_opt(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  _res = Z3_goal_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_goal_to_dimacs_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_goal x1; /*in*/
  bool x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_goal_to_dimacs_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_tactic(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_tactic(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_probe(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_probe(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_and_then(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_tactic x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x2, &x2, _ctx);
  _res = Z3_tactic_and_then(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_or_else(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_tactic x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x2, &x2, _ctx);
  _res = Z3_tactic_or_else(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_par_or(
	value _v_x0,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_tactic *x2; /*in*/
  Z3_tactic _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _c1 = Wosize_val(_v_x2);
  x2 = camlidl_malloc(_c1 * sizeof(Z3_tactic const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x2, _c2);
    camlidl_ml2c_z3_Z3_tactic(_v3, &x2[_c2], _ctx);
  }
  x1 = _c1;
  _res = Z3_tactic_par_or(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_par_and_then(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_tactic x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x2, &x2, _ctx);
  _res = Z3_tactic_par_and_then(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_try_for(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  unsigned int x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_tactic_try_for(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_when(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_tactic x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x2, &x2, _ctx);
  _res = Z3_tactic_when(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_cond(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_tactic x2; /*in*/
  Z3_tactic x3; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x3, &x3, _ctx);
  _res = Z3_tactic_cond(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_repeat(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  unsigned int x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_tactic_repeat(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_skip(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_tactic_skip(x0);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_fail(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_tactic_fail(x0);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_fail_if(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  _res = Z3_tactic_fail_if(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_fail_if_not_decided(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_tactic_fail_if_not_decided(x0);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_using_params(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_params x2; /*in*/
  Z3_tactic _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  _res = Z3_tactic_using_params(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_tactic(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_simplifier(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_simplifier _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_mk_simplifier(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_simplifier(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_add_simplifier(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_simplifier x2; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x2, &x2, _ctx);
  _res = Z3_solver_add_simplifier(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplifier_and_then(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_simplifier x1; /*in*/
  Z3_simplifier x2; /*in*/
  Z3_simplifier _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x2, &x2, _ctx);
  _res = Z3_simplifier_and_then(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_simplifier(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplifier_using_params(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_simplifier x1; /*in*/
  Z3_params x2; /*in*/
  Z3_simplifier _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  _res = Z3_simplifier_using_params(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_simplifier(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_num_simplifiers(
	value _v_x0)
{
  Z3_context x0; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_get_num_simplifiers(x0);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_simplifier_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_get_simplifier_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplifier_get_help(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_simplifier x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x1, &x1, _ctx);
  _res = Z3_simplifier_get_help(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplifier_get_param_descrs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_simplifier x1; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_simplifier(_v_x1, &x1, _ctx);
  _res = Z3_simplifier_get_param_descrs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_simplifier_get_descr(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_simplifier_get_descr(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_const(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  double x1; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Double_val(_v_x1);
  _res = Z3_probe_const(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_gt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_gt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_ge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_ge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_eq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_eq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_and(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_and(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_or(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe x2; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x2, &x2, _ctx);
  _res = Z3_probe_or(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_not(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_probe _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  _res = Z3_probe_not(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_probe(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_num_tactics(
	value _v_x0)
{
  Z3_context x0; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_get_num_tactics(x0);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_tactic_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_get_tactic_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_num_probes(
	value _v_x0)
{
  Z3_context x0; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_get_num_probes(x0);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_probe_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_get_probe_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_get_help(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  _res = Z3_tactic_get_help(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_get_param_descrs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  _res = Z3_tactic_get_param_descrs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_get_descr(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_tactic_get_descr(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_get_descr(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_probe_get_descr(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_probe_apply(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_probe x1; /*in*/
  Z3_goal x2; /*in*/
  double _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_probe(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x2, &x2, _ctx);
  _res = Z3_probe_apply(x0, x1, x2);
  _vres = caml_copy_double(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_apply(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_goal x2; /*in*/
  Z3_apply_result _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x2, &x2, _ctx);
  _res = Z3_tactic_apply(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_apply_result(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_tactic_apply_ex(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_goal x2; /*in*/
  Z3_params x3; /*in*/
  Z3_apply_result _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_goal(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x3, &x3, _ctx);
  _res = Z3_tactic_apply_ex(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_apply_result(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_apply_result_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_apply_result x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_apply_result(_v_x1, &x1, _ctx);
  _res = Z3_apply_result_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_apply_result_get_num_subgoals(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_apply_result x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_apply_result(_v_x1, &x1, _ctx);
  _res = Z3_apply_result_get_num_subgoals(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_apply_result_get_subgoal(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_apply_result x1; /*in*/
  unsigned int x2; /*in*/
  Z3_goal _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_apply_result(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_apply_result_get_subgoal(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_goal(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_solver(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_solver(x0);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_simple_solver(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_simple_solver(x0);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_solver_for_logic(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _res = Z3_mk_solver_for_logic(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_solver_from_tactic(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_tactic x1; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_tactic(_v_x1, &x1, _ctx);
  _res = Z3_mk_solver_from_tactic(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_context x2; /*in*/
  Z3_solver _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_solver_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_solver(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_import_model_converter(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_solver x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x2, &x2, _ctx);
  Z3_solver_import_model_converter(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_get_help(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_help(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_param_descrs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_param_descrs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_set_params(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_params x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  Z3_solver_set_params(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_interrupt(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  Z3_solver_interrupt(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_push(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  Z3_solver_push(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_pop(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  unsigned int x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  Z3_solver_pop(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_reset(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  Z3_solver_reset(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_get_num_scopes(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_num_scopes(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_assert(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_solver_assert(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_assert_and_track(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_solver_assert_and_track(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_from_file(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_solver_from_file(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_from_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_solver_from_string(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_get_assertions(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_assertions(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_units(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_units(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_trail(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_trail(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_non_units(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_non_units(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_levels(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector x2; /*in*/
  unsigned int x3; /*in*/
  unsigned int *x4; /*out*/
  mlsize_t _c1;
  value _v2;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  x4 = camlidl_malloc(x3 * sizeof(unsigned int ), _ctx);
  Z3_solver_get_levels(x0, x1, x2, x3, x4);
  _vres = camlidl_alloc(x3, 0);
  for (_c1 = 0; _c1 < x3; _c1++) {
    _v2 = Val_int(x4[_c1]);
    caml_modify(&Field(_vres, _c1), _v2);
  }
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_congruence_root(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_solver_congruence_root(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_congruence_next(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_solver_congruence_next(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_congruence_explain(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_solver_congruence_explain(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_solve_for(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector x2; /*in*/
  Z3_ast_vector x3; /*in*/
  Z3_ast_vector x4; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x4, &x4, _ctx);
  Z3_solver_solve_for(x0, x1, x2, x3, x4);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_next_split(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_solver_callback x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int x3; /*in*/
  Z3_lbool x4; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver_callback(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  camlidl_ml2c_z3_Z3_lbool(_v_x4, &x4, _ctx);
  _res = Z3_solver_next_split(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_propagate_declare(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_symbol x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort *x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_func_decl _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_sort const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_sort(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_solver_propagate_declare(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_func_decl(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_propagate_register(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_solver_propagate_register(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_propagate_register_cb(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver_callback x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver_callback(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_solver_propagate_register_cb(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_propagate_consequence(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x5,
	value _v_x6,
	value _v_x7)
{
  Z3_context x0; /*in*/
  Z3_solver_callback x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  unsigned int x4; /*in*/
  Z3_ast *x5; /*in*/
  Z3_ast *x6; /*in*/
  Z3_ast x7; /*in*/
  bool _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  mlsize_t _c5;
  value _v6;
  mlsize_t _c7;
  mlsize_t _c8;
  value _v9;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver_callback(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _c4 = Wosize_val(_v_x5);
  x5 = camlidl_malloc(_c4 * sizeof(Z3_ast const ), _ctx);
  for (_c5 = 0; _c5 < _c4; _c5++) {
    _v6 = Field(_v_x5, _c5);
    camlidl_ml2c_z3_Z3_ast(_v6, &x5[_c5], _ctx);
  }
  x4 = _c4;
  _c7 = Wosize_val(_v_x6);
  x6 = camlidl_malloc(_c7 * sizeof(Z3_ast const ), _ctx);
  for (_c8 = 0; _c8 < _c7; _c8++) {
    _v9 = Field(_v_x6, _c8);
    camlidl_ml2c_z3_Z3_ast(_v9, &x6[_c8], _ctx);
  }
  x4 = _c7;
  camlidl_ml2c_z3_Z3_ast(_v_x7, &x7, _ctx);
  _res = Z3_solver_propagate_consequence(x0, x1, x2, x3, x4, x5, x6, x7);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_propagate_consequence_bytecode(value * argv, int argn)
{
  return camlidl_z3_Z3_solver_propagate_consequence(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

value camlidl_z3_Z3_solver_set_initial_value(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_solver_set_initial_value(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_solver_check(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_lbool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_check(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_check_assumptions(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_lbool _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_solver_check_assumptions(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_implied_equalities(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  unsigned int *x4; /*out*/
  Z3_lbool _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  value _v5;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  x4 = camlidl_malloc(x2 * sizeof(unsigned int ), _ctx);
  _res = Z3_get_implied_equalities(x0, x1, x2, x3, x4);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
    _vres[1] = camlidl_alloc(x2, 0);
    for (_c4 = 0; _c4 < x2; _c4++) {
      _v5 = Val_int(x4[_c4]);
      caml_modify(&Field(_vres[1], _c4), _v5);
    }
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_solver_get_consequences(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector x2; /*in*/
  Z3_ast_vector x3; /*in*/
  Z3_ast_vector x4; /*in*/
  Z3_lbool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x4, &x4, _ctx);
  _res = Z3_solver_get_consequences(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_cube(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  _res = Z3_solver_cube(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_model(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_model _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_model(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_model(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_proof(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_proof(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_unsat_core(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_unsat_core(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_reason_unknown(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_reason_unknown(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_get_statistics(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_stats _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_get_statistics(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_stats(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  _res = Z3_solver_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_solver_to_dimacs_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_solver x1; /*in*/
  bool x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_solver(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_solver_to_dimacs_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  _res = Z3_stats_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  _res = Z3_stats_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_get_key(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_stats_get_key(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_is_uint(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_stats_is_uint(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_is_double(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_stats_is_double(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_get_uint_value(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_stats_get_uint_value(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_stats_get_double_value(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_stats x1; /*in*/
  unsigned int x2; /*in*/
  double _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_stats(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_stats_get_double_value(x0, x1, x2);
  _vres = caml_copy_double(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_estimated_alloc_size(value _unit)
{
  unsigned long long _res;
  value _vres;

  _res = Z3_get_estimated_alloc_size();
  _vres = caml_copy_int64(_res);
  return _vres;
}

value camlidl_z3_Z3_mk_ast_vector(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_ast_vector(x0);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_vector_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  _res = Z3_ast_vector_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_vector_get(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_ast_vector_get(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_vector_set(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_ast_vector_set(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_vector_resize(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  unsigned int x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  Z3_ast_vector_resize(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_vector_push(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_ast_vector_push(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_vector_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  Z3_context x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_ast_vector_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_vector_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  _res = Z3_ast_vector_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_ast_map(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast_map _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_ast_map(x0);
  _vres = camlidl_c2ml_z3_Z3_ast_map(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_map_contains(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_ast_map_contains(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_map_find(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_ast_map_find(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_map_insert(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_ast_map_insert(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_map_erase(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_ast_map_erase(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_map_reset(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  Z3_ast_map_reset(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_ast_map_size(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  _res = Z3_ast_map_size(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_map_keys(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  _res = Z3_ast_map_keys(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_ast_map_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast_map x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x1, &x1, _ctx);
  _res = Z3_ast_map_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_is_value(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_is_value(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_is_pos(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_is_pos(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_is_neg(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_is_neg(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_is_zero(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_is_zero(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_sign(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_sign(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_add(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_add(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_sub(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_sub(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_mul(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_mul(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_div(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_div(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_root(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_algebraic_root(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_power(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_algebraic_power(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_gt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_gt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_ge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_ge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_eq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_eq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_neq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_algebraic_neq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_roots(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_ast_vector _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_algebraic_roots(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_eval(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  int _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_algebraic_eval(x0, x1, x2, x3);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_get_poly(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_get_poly(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_algebraic_get_i(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_algebraic_get_i(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_polynomial_subresultants(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_polynomial_subresultants(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_rational(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_string x1; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x1, &x1, _ctx);
  _res = Z3_rcf_mk_rational(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_small_int(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  int x1; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  _res = Z3_rcf_mk_small_int(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_pi(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_rcf_mk_pi(x0);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_e(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_rcf_mk_e(x0);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_infinitesimal(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_rcf_mk_infinitesimal(x0);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_add(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_add(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_sub(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_sub(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mul(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_mul(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_div(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_div(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_neg(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_neg(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_inv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_inv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_power(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_rcf_power(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_gt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_gt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_le(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_le(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_ge(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_ge(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_eq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_eq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_neq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num x2; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x2, &x2, _ctx);
  _res = Z3_rcf_neq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_num_to_string(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool x2; /*in*/
  bool x3; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  _res = Z3_rcf_num_to_string(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_num_to_decimal_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_rcf_num_to_decimal_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_get_numerator_denominator(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_rcf_num *x2; /*out*/
  Z3_rcf_num *x3; /*out*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  Z3_rcf_num _c1;
  Z3_rcf_num _c2;
  value _vresult;
  value _vres[2] = { Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = &_c1;
  x3 = &_c2;
  Z3_rcf_get_numerator_denominator(x0, x1, x2, x3);
  Begin_roots_block(_vres, 2)
    _vres[0] = camlidl_c2ml_z3_Z3_rcf_num(&*x2, _ctx);
    _vres[1] = camlidl_c2ml_z3_Z3_rcf_num(&*x3, _ctx);
    _vresult = camlidl_alloc_small(2, 0);
    Field(_vresult, 0) = _vres[0];
    Field(_vresult, 1) = _vres[1];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_rcf_is_rational(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_is_rational(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_is_algebraic(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_is_algebraic(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_is_infinitesimal(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_is_infinitesimal(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_is_transcendental(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_is_transcendental(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_extension_index(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_extension_index(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_transcendental_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_transcendental_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_infinitesimal_name(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_infinitesimal_name(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_num_coefficients(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_num_coefficients(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_coefficient(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_rcf_coefficient(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_interval(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  bool *x2; /*out*/
  bool *x3; /*out*/
  Z3_rcf_num_opt *x4; /*out*/
  bool *x5; /*out*/
  bool *x6; /*out*/
  Z3_rcf_num_opt *x7; /*out*/
  int _res;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  bool _c1;
  bool _c2;
  Z3_rcf_num_opt _c3;
  bool _c4;
  bool _c5;
  Z3_rcf_num_opt _c6;
  value _vresult;
  value _vres[7] = { Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, Val_unit, };

  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = &_c1;
  x3 = &_c2;
  x4 = &_c3;
  x5 = &_c4;
  x6 = &_c5;
  x7 = &_c6;
  _res = Z3_rcf_interval(x0, x1, x2, x3, x4, x5, x6, x7);
  Begin_roots_block(_vres, 7)
    _vres[0] = Val_int(_res);
    _vres[1] = camlidl_c2ml_z3_bool(&*x2, _ctx);
    _vres[2] = camlidl_c2ml_z3_bool(&*x3, _ctx);
    _vres[3] = camlidl_c2ml_z3_Z3_rcf_num_opt(&*x4, _ctx);
    _vres[4] = camlidl_c2ml_z3_bool(&*x5, _ctx);
    _vres[5] = camlidl_c2ml_z3_bool(&*x6, _ctx);
    _vres[6] = camlidl_c2ml_z3_Z3_rcf_num_opt(&*x7, _ctx);
    _vresult = camlidl_alloc_small(7, 0);
    for (mlsize_t _c7 = 0; _c7 < 7; _c7++) Field(_vresult, _c7) = _vres[_c7];
  End_roots()
  camlidl_free(_ctx);
  return _vresult;
}

value camlidl_z3_Z3_rcf_num_sign_conditions(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  _res = Z3_rcf_num_sign_conditions(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_sign_condition_sign(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_rcf_sign_condition_sign(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_num_sign_condition_coefficients(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_rcf_num_sign_condition_coefficients(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_sign_condition_coefficient(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_rcf_num x1; /*in*/
  unsigned int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_rcf_num _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_rcf_num(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  x3 = Int_val(_v_x3);
  _res = Z3_rcf_sign_condition_coefficient(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_rcf_num(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fixedpoint(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fixedpoint(x0);
  _vres = camlidl_c2ml_z3_Z3_fixedpoint(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_add_rule(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_symbol x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x3, &x3, _ctx);
  Z3_fixedpoint_add_rule(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_add_fact(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  unsigned int x3; /*in*/
  unsigned int *x4; /*in*/
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _c1 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c1 * sizeof(unsigned int const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x4, _c2);
    x4[_c2] = Int_val(_v3);
  }
  x3 = _c1;
  Z3_fixedpoint_add_fact(x0, x1, x2, x3, x4);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_assert(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_fixedpoint_assert(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_query(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_lbool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_fixedpoint_query(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_query_relations(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  unsigned int x2; /*in*/
  Z3_func_decl *x3; /*in*/
  Z3_lbool _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_func_decl const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_func_decl(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_fixedpoint_query_relations(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_answer(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_answer(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_reason_unknown(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_reason_unknown(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_update_rule(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_symbol x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_symbol(_v_x3, &x3, _ctx);
  Z3_fixedpoint_update_rule(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_get_num_levels(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_fixedpoint_get_num_levels(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_cover_delta(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  int x2; /*in*/
  Z3_func_decl x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_func_decl(_v_x3, &x3, _ctx);
  _res = Z3_fixedpoint_get_cover_delta(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_add_cover(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  int x2; /*in*/
  Z3_func_decl x3; /*in*/
  Z3_ast x4; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  camlidl_ml2c_z3_Z3_func_decl(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  Z3_fixedpoint_add_cover(x0, x1, x2, x3, x4);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_get_statistics(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_stats _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_statistics(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_stats(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_register_relation(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  Z3_fixedpoint_register_relation(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_set_predicate_representation(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  unsigned int x3; /*in*/
  Z3_symbol *x4; /*in*/
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _c1 = Wosize_val(_v_x4);
  x4 = camlidl_malloc(_c1 * sizeof(Z3_symbol const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x4, _c2);
    camlidl_ml2c_z3_Z3_symbol(_v3, &x4[_c2], _ctx);
  }
  x3 = _c1;
  Z3_fixedpoint_set_predicate_representation(x0, x1, x2, x3, x4);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_get_rules(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_rules(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_assertions(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_assertions(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_set_params(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_params x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  Z3_fixedpoint_set_params(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_get_help(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_help(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_param_descrs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_param_descrs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_to_string(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_string _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_fixedpoint_to_string(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_from_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_string x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  _res = Z3_fixedpoint_from_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_from_file(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_string x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  _res = Z3_fixedpoint_from_file(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_optimize(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_optimize _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_optimize(x0);
  _vres = camlidl_c2ml_z3_Z3_optimize(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_assert(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  Z3_optimize_assert(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_assert_and_track(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_optimize_assert_and_track(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_assert_soft(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_string x3; /*in*/
  Z3_symbol_opt x4; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_symbol_opt(_v_x4, &x4, _ctx);
  _res = Z3_optimize_assert_soft(x0, x1, x2, x3, x4);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_maximize(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_optimize_maximize(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_minimize(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_optimize_minimize(x0, x1, x2);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_push(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  Z3_optimize_push(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_pop(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  Z3_optimize_pop(x0, x1);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_set_initial_value(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_optimize_set_initial_value(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_check(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast *x3; /*in*/
  Z3_lbool _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_ast const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_ast(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  _res = Z3_optimize_check(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_reason_unknown(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_reason_unknown(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_model(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_model _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_model(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_model(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_unsat_core(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_unsat_core(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_set_params(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_params x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_params(_v_x2, &x2, _ctx);
  Z3_optimize_set_params(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_get_param_descrs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_param_descrs _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_param_descrs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_param_descrs(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_lower(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_optimize_get_lower(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_upper(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_optimize_get_upper(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_lower_as_vector(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_optimize_get_lower_as_vector(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_upper_as_vector(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  unsigned int x2; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  _res = Z3_optimize_get_upper_as_vector(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_to_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_to_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_from_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_optimize_from_string(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_from_file(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_string x2; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_string(_v_x2, &x2, _ctx);
  Z3_optimize_from_file(x0, x1, x2);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_optimize_get_help(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_help(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_statistics(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_stats _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_statistics(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_stats(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_assertions(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_assertions(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_get_objectives(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  _res = Z3_optimize_get_objectives(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_optimize_translate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_optimize x1; /*in*/
  Z3_context x2; /*in*/
  Z3_optimize _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_optimize(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_context(_v_x2, &x2, _ctx);
  _res = Z3_optimize_translate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_optimize(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rounding_mode_sort(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rounding_mode_sort(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_nearest_ties_to_even(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_round_nearest_ties_to_even(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rne(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rne(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_nearest_ties_to_away(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_round_nearest_ties_to_away(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rna(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rna(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_toward_positive(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_round_toward_positive(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rtp(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rtp(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_toward_negative(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_round_toward_negative(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rtn(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rtn(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_toward_zero(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_round_toward_zero(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rtz(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_rtz(x0);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  unsigned int x1; /*in*/
  unsigned int x2; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  x2 = Int_val(_v_x2);
  _res = Z3_mk_fpa_sort(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_half(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_half(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_16(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_16(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_single(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_single(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_32(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_32(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_double(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_double(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_64(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_64(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_quadruple(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_quadruple(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sort_128(
	value _v_x0)
{
  Z3_context x0; /*in*/
  Z3_sort _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  _res = Z3_mk_fpa_sort_128(x0);
  _vres = camlidl_c2ml_z3_Z3_sort(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_nan(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_nan(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_inf(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_inf(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_zero(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  bool x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_zero(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_fp(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_fp(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_numeral_float(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  float x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Double_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_numeral_float(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_numeral_double(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  double x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Double_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_numeral_double(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_numeral_int(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  int x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  x1 = Int_val(_v_x1);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_numeral_int(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_numeral_int_uint(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  int x2; /*in*/
  unsigned int x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int_val(_v_x2);
  x3 = Int_val(_v_x3);
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_fpa_numeral_int_uint(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_numeral_int64_uint64(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  bool x1; /*in*/
  long long x2; /*in*/
  unsigned long long x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_bool(_v_x1, &x1, _ctx);
  x2 = Int64_val(_v_x2);
  x3 = Int64_val(_v_x3);
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_fpa_numeral_int64_uint64(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_abs(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_abs(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_neg(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_neg(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_add(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_add(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sub(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_sub(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_mul(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_mul(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_div(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_div(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_fma(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  _res = Z3_mk_fpa_fma(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_sqrt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_sqrt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_rem(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_rem(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_round_to_integral(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_round_to_integral(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_min(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_min(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_max(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_max(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_leq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_leq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_lt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_lt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_geq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_geq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_gt(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_gt(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_eq(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_eq(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_normal(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_normal(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_subnormal(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_subnormal(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_zero(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_zero(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_infinite(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_infinite(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_nan(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_nan(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_negative(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_negative(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_is_positive(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_is_positive(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_bv(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_sort x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x2, &x2, _ctx);
  _res = Z3_mk_fpa_to_fp_bv(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_float(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_sort x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_to_fp_float(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_real(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_sort x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_to_fp_real(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_signed(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_sort x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_to_fp_signed(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_unsigned(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_sort x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x3, &x3, _ctx);
  _res = Z3_mk_fpa_to_fp_unsigned(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_ubv(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  _res = Z3_mk_fpa_to_ubv(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_sbv(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int x3; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  _res = Z3_mk_fpa_to_sbv(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_real(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_to_real(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_ebits(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_fpa_get_ebits(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_sbits(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_sort x1; /*in*/
  unsigned int _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x1, &x1, _ctx);
  _res = Z3_fpa_get_sbits(x0, x1);
  _vres = Val_int(_res);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_nan(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_nan(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_inf(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_inf(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_zero(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_zero(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_normal(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_normal(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_subnormal(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_subnormal(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_positive(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_positive(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_is_numeral_negative(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_is_numeral_negative(x0, x1);
  _vres = camlidl_c2ml_z3_bool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_sign_bv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_get_numeral_sign_bv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_significand_bv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_get_numeral_significand_bv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_sign(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool *x2; /*out*/
  bool _c1;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  Z3_fpa_get_numeral_sign(x0, x1, x2);
  _vres = camlidl_c2ml_z3_bool(&*x2, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_significand_string(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_fpa_get_numeral_significand_string(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_significand_uint64(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  unsigned long long *x2; /*out*/
  unsigned long long _c1;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  x2 = &_c1;
  Z3_fpa_get_numeral_significand_uint64(x0, x1, x2);
  _vres = caml_copy_int64(*x2);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_exponent_string(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool x2; /*in*/
  Z3_string _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_fpa_get_numeral_exponent_string(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_string(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_exponent_int64(
	value _v_x0,
	value _v_x1,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  long long *x2; /*out*/
  bool x3; /*in*/
  long long _c1;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x3, &x3, _ctx);
  x2 = &_c1;
  Z3_fpa_get_numeral_exponent_int64(x0, x1, x2, x3);
  _vres = caml_copy_int64(*x2);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fpa_get_numeral_exponent_bv(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  bool x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_bool(_v_x2, &x2, _ctx);
  _res = Z3_fpa_get_numeral_exponent_bv(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_ieee_bv(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  _res = Z3_mk_fpa_to_ieee_bv(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_mk_fpa_to_fp_int_real(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_ast x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast x3; /*in*/
  Z3_sort x4; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  camlidl_ml2c_z3_Z3_sort(_v_x4, &x4, _ctx);
  _res = Z3_mk_fpa_to_fp_int_real(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_query_from_lvl(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast x2; /*in*/
  unsigned int x3; /*in*/
  Z3_lbool _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  x3 = Int_val(_v_x3);
  _res = Z3_fixedpoint_query_from_lvl(x0, x1, x2, x3);
  _vres = camlidl_c2ml_z3_Z3_lbool(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_ground_sat_answer(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_ground_sat_answer(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_rules_along_trace(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_ast_vector _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_rules_along_trace(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_ast_vector(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_get_rule_names_along_trace(
	value _v_x0,
	value _v_x1)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_symbol _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  _res = Z3_fixedpoint_get_rule_names_along_trace(x0, x1);
  _vres = camlidl_c2ml_z3_Z3_symbol(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_fixedpoint_add_invariant(
	value _v_x0,
	value _v_x1,
	value _v_x2,
	value _v_x3)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_ast x3; /*in*/
  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x3, &x3, _ctx);
  Z3_fixedpoint_add_invariant(x0, x1, x2, x3);
  camlidl_free(_ctx);
  return Val_unit;
}

value camlidl_z3_Z3_fixedpoint_get_reachable(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_fixedpoint x1; /*in*/
  Z3_func_decl x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_fixedpoint(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_func_decl(_v_x2, &x2, _ctx);
  _res = Z3_fixedpoint_get_reachable(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_qe_model_project(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_app *x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  _res = Z3_qe_model_project(x0, x1, x2, x3, x4);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_qe_model_project_skolem(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4,
	value _v_x5)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_app *x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast_map x5; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x5, &x5, _ctx);
  _res = Z3_qe_model_project_skolem(x0, x1, x2, x3, x4, x5);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_qe_model_project_with_witness(
	value _v_x0,
	value _v_x1,
	value _v_x3,
	value _v_x4,
	value _v_x5)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  unsigned int x2; /*in*/
  Z3_app *x3; /*in*/
  Z3_ast x4; /*in*/
  Z3_ast_map x5; /*in*/
  Z3_ast _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  _c1 = Wosize_val(_v_x3);
  x3 = camlidl_malloc(_c1 * sizeof(Z3_app const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_x3, _c2);
    camlidl_ml2c_z3_Z3_app(_v3, &x3[_c2], _ctx);
  }
  x2 = _c1;
  camlidl_ml2c_z3_Z3_ast(_v_x4, &x4, _ctx);
  camlidl_ml2c_z3_Z3_ast_map(_v_x5, &x5, _ctx);
  _res = Z3_qe_model_project_with_witness(x0, x1, x2, x3, x4, x5);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_model_extrapolate(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_model x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_model(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_model_extrapolate(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_qe_lite(
	value _v_x0,
	value _v_x1,
	value _v_x2)
{
  Z3_context x0; /*in*/
  Z3_ast_vector x1; /*in*/
  Z3_ast x2; /*in*/
  Z3_ast _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_x0, &x0, _ctx);
  camlidl_ml2c_z3_Z3_ast_vector(_v_x1, &x1, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_x2, &x2, _ctx);
  _res = Z3_qe_lite(x0, x1, x2);
  _vres = camlidl_c2ml_z3_Z3_ast(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_get_lstring(
	value _v_c,
	value _v_s)
{
  Z3_context c; /*in*/
  Z3_ast s; /*in*/
  unsigned int *length; /*out*/
  char const *_res;
  unsigned int _c1;
  mlsize_t _c2;
  value _v3;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_c, &c, _ctx);
  camlidl_ml2c_z3_Z3_ast(_v_s, &s, _ctx);
  length = &_c1;
  _res = Z3_get_lstring(c, s, length);
  _vres = camlidl_alloc(*length, 0);
  for (_c2 = 0; _c2 < *length; _c2++) {
    _v3 = Val_int((unsigned char)(_res[_c2]));
    caml_modify(&Field(_vres, _c2), _v3);
  }
  camlidl_free(_ctx);
  return _vres;
}

value camlidl_z3_Z3_rcf_mk_roots(
	value _v_c,
	value _v_a)
{
  Z3_context c; /*in*/
  unsigned int n; /*in*/
  Z3_rcf_num *a; /*in*/
  Z3_rcf_num *roots; /*out*/
  unsigned int _res;
  mlsize_t _c1;
  mlsize_t _c2;
  value _v3;
  mlsize_t _c4;
  value _v5;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_context(_v_c, &c, _ctx);
  _c1 = Wosize_val(_v_a);
  a = camlidl_malloc(_c1 * sizeof(Z3_rcf_num const ), _ctx);
  for (_c2 = 0; _c2 < _c1; _c2++) {
    _v3 = Field(_v_a, _c2);
    camlidl_ml2c_z3_Z3_rcf_num(_v3, &a[_c2], _ctx);
  }
  n = _c1;
  roots = camlidl_malloc(n * sizeof(Z3_rcf_num ), _ctx);
  _res = Z3_rcf_mk_roots(c, n, a, roots);
  _vres = camlidl_alloc(_res, 0);
  Begin_root(_vres)
    for (_c4 = 0; _c4 < _res; _c4++) {
      _v5 = camlidl_c2ml_z3_Z3_rcf_num(&roots[_c4], _ctx);
      caml_modify(&Field(_vres, _c4), _v5);
    }
  End_roots()
  camlidl_free(_ctx);
  return _vres;
}


static void error_handler(Z3_context c, Z3_error_code e)
{
  caml_raise_with_string(
    *caml_named_value("Z3.Fatal"),
    Z3_get_error_msg(c, e));
}

value camlidl_z3_Z3_mk_context_rc(
	value _v_x0)
{
  Z3_config x0; /*in*/
  Z3_context _res;
  value _vres;

  struct camlidl_ctx_struct _ctxs = { CAMLIDL_TRANSIENT, NULL };
  camlidl_ctx _ctx = &_ctxs;
  camlidl_ml2c_z3_Z3_config(_v_x0, &x0, _ctx);
  /* begin user-supplied calling sequence */

  _res = Z3_mk_context_rc(x0);
  Z3_set_error_handler(_res, error_handler);

  /* end user-supplied calling sequence */
  _vres = camlidl_c2ml_z3_Z3_context(&_res, _ctx);
  camlidl_free(_ctx);
  return _vres;
}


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

