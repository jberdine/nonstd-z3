open Util

(* optimization *)

let optimize1 ctx opt c =
  Z3.optimize_push ctx opt ;
  Z3.optimize_assert ctx opt (Z3.mk_not ctx c) ;
  let is_sat = Z3.optimize_check ctx opt [||] in
  printf "%a@\n" pp_lbool is_sat ;
  if is_sat = L_FALSE then
    printf "%s@\n"
      (Z3.ast_vector_to_string ctx (Z3.optimize_get_unsat_core ctx opt))
  else
    printf "%s@\n" (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt)) ;
  Z3.optimize_pop ctx opt

let optimize2 ctx opt c =
  Z3.optimize_push ctx opt ;
  let p = Z3.mk_fresh_const ctx "p" (Z3.mk_bool_sort ctx) in
  Z3.optimize_assert_and_track ctx opt (Z3.mk_not ctx c) p ;
  let is_sat = Z3.optimize_check ctx opt [||] in
  printf "%a@\n" pp_lbool is_sat ;
  if is_sat = L_FALSE then
    printf "%s@\n"
      (Z3.ast_vector_to_string ctx (Z3.optimize_get_unsat_core ctx opt))
  else
    printf "%s@\n" (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt)) ;
  Z3.optimize_pop ctx opt

let optimize ctx opt c =
  match Z3.optimize_check ctx opt [|Z3.mk_not ctx c|] with
  | L_FALSE ->
      printf "unsat %s@\n"
        (Z3.ast_vector_to_string ctx (Z3.optimize_get_unsat_core ctx opt))
  | L_TRUE ->
      printf "sat %s@\n"
        (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt))
  | L_UNDEF ->
      printf "unknown %s@ %s@\n"
        (Z3.optimize_get_reason_unknown ctx opt)
        (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt))

let () =
  printf "@\n=== optimize 1 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let opt = Z3.mk_optimize ctx in
  let stats = Z3.optimize_get_statistics ctx opt in
  printf "%a@\n" pp_stats stats ;
  printf "%s@\n%s@\n"
    (Z3.optimize_get_help ctx opt)
    (Z3.param_descrs_to_string ctx (Z3.optimize_get_param_descrs ctx opt)) ;
  let params = Z3.mk_params ctx in
  Z3.params_set_uint ctx params
    (Z3.mk_string_symbol ctx "maxres.max_core_size")
    3 ;
  Z3.optimize_set_params ctx opt params ;
  printf "%s@\n" (Z3.optimize_to_string ctx opt) ;
  let u = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "u") in
  let f = Z3.mk_fresh_func_decl ctx "f" [|u|] u in
  let a = Z3.mk_fresh_const ctx "a" u in
  let b = Z3.mk_fresh_const ctx "b" u in
  let a_eq_b = Z3.mk_eq ctx a b in
  let fa_eq_fb =
    Z3.mk_eq ctx (Z3.mk_app ctx f [|a|]) (Z3.mk_app ctx f [|b|])
  in
  let ffa_eq_fb =
    Z3.mk_eq ctx
      (Z3.mk_app ctx f [|Z3.mk_app ctx f [|a|]|])
      (Z3.mk_app ctx f [|b|])
  in
  let example optimize =
    Z3.optimize_assert ctx opt a_eq_b ;
    optimize ctx opt fa_eq_fb ;
    optimize ctx opt ffa_eq_fb
  in
  example optimize1 ;
  example optimize2 ;
  example optimize ;
  let ctx' = Z3.mk_context [] in
  let opt' = Z3.optimize_translate ctx opt ctx' in
  printf "%s@\n" (Z3.optimize_to_string ctx' opt') ;
  ()

let () =
  printf "@\n=== optimize 2 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let opt = Z3.mk_optimize ctx in
  let s = Z3.mk_int_sort ctx in
  let a = Z3.mk_fresh_const ctx "a" s in
  let b = Z3.mk_fresh_const ctx "b" s in
  let objective1 =
    Z3.optimize_maximize ctx opt
      (Z3.mk_add ctx [|a; Z3.mk_mul ctx [|Z3.mk_int ctx 2 s; b|]|])
  in
  let objective2 = Z3.optimize_minimize ctx opt (Z3.mk_sub ctx [|a; b|]) in
  let objective3 =
    Z3.optimize_assert_soft ctx opt
      (Z3.mk_gt ctx a (Z3.mk_int ctx 4 s))
      "1" None
  in
  printf "objectives: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.optimize_get_objectives ctx opt)) ;
  Z3.optimize_set_initial_value ctx opt a (Z3.mk_int ctx 2 s) ;
  match Z3.optimize_check ctx opt [||] with
  | L_FALSE ->
      printf "unsat %s@\n"
        (Z3.ast_vector_to_string ctx (Z3.optimize_get_unsat_core ctx opt))
  | L_TRUE ->
      let ctx = Z3.optimize_get_context opt in
      printf "sat %s@\n"
        (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt)) ;
      printf "objective 1: %s %s@\n"
        (Z3.ast_to_string ctx (Z3.optimize_get_lower ctx opt objective1))
        (Z3.ast_to_string ctx (Z3.optimize_get_upper ctx opt objective1)) ;
      printf "objective 2: %s %s@\n"
        (Z3.ast_to_string ctx (Z3.optimize_get_lower ctx opt objective2))
        (Z3.ast_to_string ctx (Z3.optimize_get_upper ctx opt objective2)) ;
      printf "objective 3: %s %s@\n"
        (Z3.ast_to_string ctx (Z3.optimize_get_lower ctx opt objective3))
        (Z3.ast_to_string ctx (Z3.optimize_get_upper ctx opt objective3)) ;
      printf "objective 1: %s %s@\n"
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_lower_as_vector ctx opt objective1) )
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_upper_as_vector ctx opt objective1) ) ;
      printf "objective 2: %s %s@\n"
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_lower_as_vector ctx opt objective2) )
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_upper_as_vector ctx opt objective2) ) ;
      printf "objective 3: %s %s@\n"
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_lower_as_vector ctx opt objective3) )
        (Z3.ast_vector_to_string ctx
           (Z3.optimize_get_upper_as_vector ctx opt objective3) )
  | L_UNDEF ->
      printf "unknown %s@ %s@\n"
        (Z3.optimize_get_reason_unknown ctx opt)
        (Z3.model_to_string ctx (Z3.optimize_get_model ctx opt))

let () =
  printf "@\n=== optimize 3 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let opt = Z3.mk_optimize ctx in
  let str =
    {| (declare-fun d!28 () Bool)
       (declare-fun c!27 () Bool)
       (declare-fun b!26 () Bool)
       (declare-fun a!25 () Bool)
       (assert (not (=> (not (ite a!25 b!26 c!27)) d!28))) |}
  in
  Z3.optimize_from_string ctx opt str ;
  printf "%s@\n" (Z3.optimize_to_string ctx opt) ;
  printf "assertions: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.optimize_get_assertions ctx opt)) ;
  let opt = Z3.mk_optimize ctx in
  let tmp, oc = Filename.open_temp_file "" "" in
  Out_channel.output_string oc str ;
  Out_channel.close oc ;
  Z3.optimize_from_file ctx opt tmp ;
  printf "%s@\n" (Z3.optimize_to_string ctx opt) ;
  ()

(* [TODO] Bind Z3_optimize_register_model_eh.
 * Z3_optimize_register_model_eh(c, o, m, x, f) calls f(x), returns void.
 * So binding could use the x as a key into a table of unit -> unit closures.
 *)
