open Util

(* symbols *)
let () =
  printf "@\n=== symbols ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  print_symbol ctx (Z3.mk_int_symbol ctx 42) ;
  print_symbol ctx (Z3.mk_string_symbol ctx "42") ;
  ()

(* uninterpreted constants and applications *)
let () =
  printf "@\n=== uninterpreted constants and applications ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "free") in
  print_sort s ;
  print_ast (Z3.sort_to_ast ctx s) ;
  let k = Z3.mk_func_decl ctx (Z3.mk_string_symbol ctx "k") [||] s in
  print_func_decl k ;
  print_ast (Z3.func_decl_to_ast ctx k) ;
  let a = Z3.mk_app ctx k [||] in
  print_ast a ;
  let a' = Z3.mk_const ctx (Z3.mk_string_symbol ctx "k") s in
  print_ast a' ;
  print_ast (Z3.mk_fresh_const ctx "" s) ;
  let f = Z3.mk_func_decl ctx (Z3.mk_string_symbol ctx "f") [|s|] s in
  print_func_decl f ;
  let f' = Z3.mk_fresh_func_decl ctx "f" [|s|] s in
  print_func_decl f' ;
  let b = Z3.mk_app ctx f [|a|] in
  print_ast b ;
  let g = Z3.mk_func_decl ctx (Z3.mk_string_symbol ctx "g") [|s; s|] s in
  print_func_decl g ;
  let g' = Z3.mk_fresh_func_decl ctx "f" [|s; s|] s in
  print_func_decl g' ;
  let c = Z3.mk_app ctx g [|a; b|] in
  print_ast c ;
  let h = Z3.mk_rec_func_decl ctx (Z3.mk_string_symbol ctx "h") [|s|] s in
  print_func_decl h ;
  let () =
    let arg = Z3.mk_fresh_const ctx "x" s in
    let body = Z3.mk_app ctx h [|arg|] in
    Z3.add_rec_def ctx h [|arg|] body
  in
  print_func_decl h ;
  (* equality, id, hash *)
  printf "%i@\n" (Z3.get_sort_id ctx s) ;
  printf "%b@\n" (Z3.is_eq_ast ctx a a') ;
  printf "%i %i@\n" (Z3.get_ast_id ctx a) (Z3.get_ast_id ctx a') ;
  printf "%i %i@\n" (Z3.get_ast_hash ctx a) (Z3.get_ast_hash ctx a') ;
  printf "%b@\n" (Z3.is_eq_func_decl ctx f f') ;
  printf "%i %i@\n" (Z3.get_func_decl_id ctx f) (Z3.get_func_decl_id ctx f') ;
  (* print mode *)
  let d = Z3.mk_app ctx g [|c; c|] in
  let d = Z3.mk_app ctx g [|d; d|] in
  let d = Z3.mk_app ctx g [|d; d|] in
  Z3.set_ast_print_mode ctx PRINT_LOW_LEVEL ;
  printf "%s@\n" (Z3.ast_to_string ctx d) ;
  Z3.set_ast_print_mode ctx PRINT_SMTLIB2_COMPLIANT ;
  printf "%s@\n" (Z3.ast_to_string ctx d) ;
  Z3.set_ast_print_mode ctx PRINT_SMTLIB_FULL ;
  printf "%s@\n" (Z3.ast_to_string ctx d) ;
  ()

(* parametric sorts *)
let () =
  printf "@\n=== parametric sorts ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_type_variable ctx (Z3.mk_string_symbol ctx "s") in
  print_sort s ;
  ()

(* booleans *)
let () =
  printf "@\n=== booleans ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_bool_sort ctx in
  print_sort s ;
  let tt = Z3.mk_true ctx in
  print_ast tt ;
  let ff = Z3.mk_false ctx in
  print_ast ff ;
  print_ast (Z3.mk_eq ctx tt ff) ;
  print_ast (Z3.mk_distinct ctx [|tt; ff|]) ;
  print_ast (Z3.mk_not ctx tt) ;
  print_ast (Z3.mk_ite ctx tt tt ff) ;
  print_ast (Z3.mk_iff ctx tt ff) ;
  print_ast (Z3.mk_implies ctx tt ff) ;
  print_ast (Z3.mk_xor ctx tt ff) ;
  print_ast (Z3.mk_and ctx [|tt; ff|]) ;
  print_ast (Z3.mk_or ctx [|tt; ff|]) ;
  ()

(* pseudo-boolean relations *)
let () =
  printf "@\n=== pseudo-boolean relations ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let b0 = Z3.mk_false ctx in
  let b1 = Z3.mk_true ctx in
  print_ast (Z3.mk_atmost ctx [|b0; b1|] 1) ;
  print_ast (Z3.mk_atleast ctx [|b0; b1|] 1) ;
  print_ast (Z3.mk_pble ctx [|b0; b1|] [|1; 0|] 1) ;
  print_ast (Z3.mk_pbge ctx [|b0; b1|] [|1; 0|] 1) ;
  print_ast (Z3.mk_pbeq ctx [|b0; b1|] [|1; 0|] 1) ;
  ()

(* special relations *)
let () =
  printf "@\n=== special relations ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let f0 = Z3.mk_linear_order ctx i 0 in
  print_func_decl f0 ;
  print_func_decl (Z3.mk_partial_order ctx i 1) ;
  print_func_decl (Z3.mk_piecewise_linear_order ctx i 2) ;
  print_func_decl (Z3.mk_tree_order ctx i 3) ;
  print_func_decl (Z3.mk_transitive_closure ctx f0) ;
  ()

(* quantifiers *)
let () =
  printf "@\n=== quantifiers ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let f = Z3.mk_fresh_func_decl ctx "f" [|i|] i in
  let v = Z3.mk_bound ctx 0 i in
  print_ast v ;
  let fv = Z3.mk_app ctx f [|v|] in
  let p = Z3.mk_pattern ctx [|fv|] in
  printf "%s@\n" (Z3.pattern_to_string ctx p) ;
  let b = Z3.mk_gt ctx v (Z3.mk_int ctx 0 i) in
  let v = Z3.mk_int_symbol ctx 0 in
  print_ast (Z3.mk_forall ctx 0 [|p|] [|i|] [|v|] b) ;
  print_ast (Z3.mk_exists ctx 0 [|p|] [|i|] [|v|] b) ;
  print_ast (Z3.mk_quantifier ctx true 0 [|p|] [|i|] [|v|] b) ;
  let q = Z3.mk_int_symbol ctx 1 in
  let k = Z3.mk_int_symbol ctx 2 in
  print_ast (Z3.mk_quantifier_ex ctx false 0 q k [|p|] [||] [|i|] [|v|] b) ;
  print_ast (Z3.mk_quantifier_ex ctx true 0 q k [||] [|fv|] [|i|] [|v|] b) ;
  print_ast (Z3.mk_lambda ctx [|i|] [|v|] b) ;
  let v = Z3.mk_fresh_const ctx "v" i in
  let b = Z3.mk_gt ctx v (Z3.mk_int ctx 0 i) in
  let v' = Z3.to_app ctx v in
  printf "%s@\n" (Z3.ast_to_string ctx (Z3.app_to_ast ctx v')) ;
  let fv = Z3.mk_app ctx f [|v|] in
  let p = Z3.mk_pattern ctx [|fv|] in
  print_ast (Z3.mk_forall_const ctx 0 [|v'|] [|p|] b) ;
  print_ast (Z3.mk_exists_const ctx 0 [|v'|] [|p|] b) ;
  print_ast (Z3.mk_quantifier_const ctx true 0 [|v'|] [|p|] b) ;
  print_ast (Z3.mk_quantifier_const_ex ctx false 0 q k [|v'|] [|p|] [||] b) ;
  print_ast (Z3.mk_quantifier_const_ex ctx true 0 q k [|v'|] [||] [|fv|] b) ;
  print_ast (Z3.mk_lambda_const ctx [|v'|] b) ;
  ()

(* quantifier elimination *)
let () =
  printf "@\n=== quantifier elimination ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let v = Z3.mk_fresh_const ctx "v" i in
  let v' = Z3.to_app ctx v in
  let u = Z3.mk_fresh_const ctx "u" i in
  let b =
    Z3.mk_exists_const ctx 0 [|v'|] [||]
      (Z3.mk_and ctx
         [|Z3.mk_eq ctx u v; Z3.mk_eq ctx v (Z3.mk_int ctx 10 i)|] )
  in
  print_ast b ;
  let body =
    Z3.mk_and ctx [|Z3.mk_eq ctx u v; Z3.mk_eq ctx v (Z3.mk_int ctx 10 i)|]
  in
  print_ast body ;
  print_ast (Z3.qe_lite ctx (ast_vector_of_array ctx [|v|]) body) ;
  let slv = Z3.mk_solver ctx in
  Z3.solver_assert ctx slv b ;
  let is_sat = Z3.solver_check ctx slv in
  printf "%a@\n" pp_lbool is_sat ;
  if is_sat = L_TRUE then (
    let m = Z3.solver_get_model ctx slv in
    print_ast (Z3.qe_model_project ctx m [|v'|] b) ;
    print_ast
      (Z3.qe_model_project_skolem ctx m [|v'|] b (Z3.mk_ast_map ctx)) ;
    print_ast
      (Z3.qe_model_project_with_witness ctx m [|v'|] b (Z3.mk_ast_map ctx)) ;
    print_ast (Z3.model_extrapolate ctx m b) ) ;
  ()
