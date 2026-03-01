open Util

(* fixedpoint *)
let () =
  printf "@\n=== fixedpoint ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let fxp = Z3.mk_fixedpoint ctx in
  printf "%a@\n" pp_stats (Z3.fixedpoint_get_statistics ctx fxp) ;
  printf "%s@\n%s@\n"
    (Z3.fixedpoint_get_help ctx fxp)
    (Z3.param_descrs_to_string ctx (Z3.fixedpoint_get_param_descrs ctx fxp)) ;
  let params = Z3.mk_params ctx in
  Z3.params_set_symbol ctx params
    (Z3.mk_string_symbol ctx "engine")
    (Z3.mk_string_symbol ctx "spacer") ;
  Z3.params_set_bool ctx params
    (Z3.mk_string_symbol ctx "xform.slice")
    false ;
  Z3.fixedpoint_set_params ctx fxp params ;
  let s = Z3.mk_bool_sort ctx in
  let a = Z3.mk_fresh_const ctx "a" s in
  let b = Z3.mk_fresh_const ctx "b" s in
  let c = Z3.mk_fresh_const ctx "c" s in
  let d = Z3.mk_fresh_const ctx "d" s in
  Z3.fixedpoint_register_relation ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx a)) ;
  Z3.fixedpoint_register_relation ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx b)) ;
  Z3.fixedpoint_register_relation ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx c)) ;
  Z3.fixedpoint_register_relation ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx d)) ;
  Z3.fixedpoint_set_predicate_representation ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx d))
    [|Z3.mk_string_symbol ctx "fd"|] ;
  Z3.fixedpoint_add_rule ctx fxp (Z3.mk_implies ctx b c)
    (fresh_symbol ctx "") ;
  let name = fresh_symbol ctx "" in
  Z3.fixedpoint_add_rule ctx fxp (Z3.mk_implies ctx c d) name ;
  printf "rules: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.fixedpoint_get_rules ctx fxp)) ;
  Z3.fixedpoint_add_fact ctx fxp (Z3.get_app_decl ctx (Z3.to_app ctx b)) [||] ;
  printf "rules: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.fixedpoint_get_rules ctx fxp)) ;
  ( match Z3.fixedpoint_query_from_lvl ctx fxp d 0 with
  | L_FALSE -> printf "UNSAT@\n"
  | L_UNDEF ->
      printf "UNKNOWN: %s@\n" (Z3.fixedpoint_get_reason_unknown ctx fxp)
  | L_TRUE ->
      let ctx = Z3.fixedpoint_get_context fxp in
      printf "SAT@\n%i@\n"
        (Z3.fixedpoint_get_num_levels ctx fxp
           (Z3.get_app_decl ctx (Z3.to_app ctx d)) ) ;
      printf "%s@\n"
        (Z3.ast_to_string ctx
           (Z3.fixedpoint_get_cover_delta ctx fxp 1
              (Z3.get_app_decl ctx (Z3.to_app ctx d)) ) ) ;
      printf "%s@\n"
        (Z3.ast_to_string ctx (Z3.fixedpoint_get_answer ctx fxp)) ;
      printf "%s@\n"
        (Z3.ast_to_string ctx (Z3.fixedpoint_get_ground_sat_answer ctx fxp)) ;
      printf "%a@\n" (pp_symbol ctx)
        (Z3.fixedpoint_get_rule_names_along_trace ctx fxp) ;
      printf "%s@\n"
        (Z3.ast_vector_to_string ctx
           (Z3.fixedpoint_get_rules_along_trace ctx fxp) ) ) ;
  let fxp_str = Z3.fixedpoint_to_string ctx fxp [|d|] in
  printf "%s@\n"
    (Z3.ast_to_string ctx
       (Z3.fixedpoint_get_reachable ctx fxp
          (Z3.get_app_decl ctx (Z3.to_app ctx b)) ) ) ;
  printf "%s@\n" fxp_str ;
  Z3.fixedpoint_update_rule ctx fxp
    (Z3.mk_implies ctx (Z3.mk_and ctx [|a; c|]) d)
    name ;
  Z3.fixedpoint_add_invariant ctx fxp
    (Z3.get_app_decl ctx (Z3.to_app ctx a))
    a ;
  printf "%a@\n" pp_lbool (Z3.fixedpoint_query ctx fxp d) ;
  Z3.fixedpoint_add_cover ctx fxp (-1)
    (Z3.get_app_decl ctx (Z3.to_app ctx d))
    a ;
  printf "%a@\n" pp_lbool (Z3.fixedpoint_query ctx fxp d) ;
  ( match
      Z3.fixedpoint_query_relations ctx fxp
        [| Z3.get_app_decl ctx (Z3.to_app ctx b)
         ; Z3.get_app_decl ctx (Z3.to_app ctx d) |]
    with
  | L_FALSE -> printf "UNSAT@\n"
  | L_UNDEF ->
      printf "UNKNOWN: %s@\n" (Z3.fixedpoint_get_reason_unknown ctx fxp)
  | L_TRUE ->
      printf "SAT@\n" ;
      print_ast (Z3.fixedpoint_get_answer ctx fxp) ) ;
  (* from string *)
  let fxp = Z3.mk_fixedpoint ctx in
  let params = Z3.mk_params ctx in
  Z3.params_set_symbol ctx params
    (Z3.mk_string_symbol ctx "engine")
    (Z3.mk_string_symbol ctx "bmc") ;
  Z3.fixedpoint_set_params ctx fxp params ;
  let query = Z3.fixedpoint_from_string ctx fxp fxp_str in
  printf "%s@\n" (Z3.ast_vector_to_string ctx query) ;
  Z3.fixedpoint_assert ctx fxp a ;
  printf "asserts: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.fixedpoint_get_assertions ctx fxp)) ;
  printf "%a@\n" pp_lbool
    (Z3.fixedpoint_query_relations ctx fxp
       (Array.map
          ~f:(fun a -> Z3.get_app_decl ctx (Z3.to_app ctx a))
          (ast_vector_to_array ctx query) ) ) ;
  (* from file *)
  let fxp = Z3.mk_fixedpoint ctx in
  let tmp, oc = Filename.open_temp_file "" "" in
  Out_channel.output_string oc fxp_str ;
  Out_channel.close oc ;
  let query = Z3.fixedpoint_from_file ctx fxp tmp in
  Sys.remove tmp ;
  printf "%s@\n" (Z3.ast_vector_to_string ctx query) ;
  printf "%a@\n" pp_lbool
    (Z3.fixedpoint_query_relations ctx fxp
       (Array.map
          ~f:(fun a -> Z3.get_app_decl ctx (Z3.to_app ctx a))
          (ast_vector_to_array ctx query) ) ) ;
  ()

(* [TODO] Add binding for Z3_fixedpoint_add_constraint, though it is
   undocumented. *)

(* [TODO] Add support for using the fixedpoint solver on user-defined
   domains by binding Z3_fixedpoint_init,
   Z3_fixedpoint_set_reduce_assign_callback,
   Z3_fixedpoint_set_reduce_app_callback, Z3_fixedpoint_add_callback. *)
