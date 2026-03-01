open Util

(* simplifier *)
let () =
  printf "@\n=== simplifier ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_real_sort ctx in
  print_sort s ;
  let z = Z3.mk_numeral ctx "0" s in
  print_ast z ;
  print_ast (Z3.simplify ctx z) ;
  let r = Z3.mk_real ctx 2 3 in
  print_ast r ;
  print_ast (Z3.simplify ctx r) ;
  let t = Z3.mk_real ctx 2 1 in
  print_ast t ;
  print_ast (Z3.simplify ctx (Z3.mk_is_int ctx t)) ;
  printf "%s@\n" (Z3.simplify_get_help ctx) ;
  printf "%s@\n@\n"
    (Z3.param_descrs_to_string ctx (Z3.simplify_get_param_descrs ctx)) ;
  let params = Z3.mk_params ctx in
  Z3.params_set_bool ctx params
    (Z3.mk_string_symbol ctx "blast_distinct")
    true ;
  let distinct =
    Z3.mk_distinct ctx
      [| Z3.mk_fresh_const ctx "x" (Z3.mk_int_sort ctx)
       ; Z3.mk_fresh_const ctx "y" (Z3.mk_int_sort ctx)
       ; Z3.mk_fresh_const ctx "z" (Z3.mk_int_sort ctx) |]
  in
  print_ast distinct ;
  print_ast (Z3.simplify ctx distinct) ;
  print_ast (Z3.simplify_ex ctx distinct params) ;
  ()

(* modifiers *)
let () =
  printf "@\n=== modifiers ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "free") in
  let h = Z3.mk_const ctx (Z3.mk_string_symbol ctx "h") s in
  let k = Z3.mk_const ctx (Z3.mk_string_symbol ctx "k") s in
  let f = Z3.mk_fresh_func_decl ctx "f" [|s; s|] s in
  let a0 = Z3.mk_app ctx f [|h; k|] in
  print_ast a0 ;
  let i = Z3.mk_const ctx (Z3.mk_string_symbol ctx "i") s in
  let j = Z3.mk_const ctx (Z3.mk_string_symbol ctx "j") s in
  let a1 = Z3.update_term ctx a0 [|i; j|] in
  print_ast a1 ;
  let a2 = Z3.substitute ctx a0 [|h; k|] [|i; j|] in
  print_ast a2 ;
  let v = Z3.mk_bound ctx 0 s in
  print_ast v ;
  print_ast (Z3.substitute_vars ctx v [|h|]) ;
  print_ast (Z3.substitute_funs ctx a0 [|f|] [|v|]) ;
  let ctx' = Z3.mk_context [] in
  let a' = Z3.translate ctx a0 ctx' in
  printf "%s@\n" (Z3.ast_to_string ctx' a') ;
  ()

(* goals *)
let () =
  printf "@\n=== goals ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let g = Z3.mk_goal ctx true true false in
  printf "@\n%s@\n" (Z3.goal_to_string ctx g) ;
  let s = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "free") in
  let k = Z3.mk_func_decl ctx (Z3.mk_string_symbol ctx "k") [||] s in
  let a = Z3.mk_app ctx k [||] in
  let a' = Z3.mk_const ctx (Z3.mk_string_symbol ctx "k") s in
  let f = Z3.mk_fresh_func_decl ctx "f" [|s|] (Z3.mk_bool_sort ctx) in
  let b = Z3.mk_app ctx f [|a|] in
  Z3.goal_assert ctx g (Z3.mk_eq ctx a a') ;
  Z3.goal_assert ctx g b ;
  print_goal g ;
  (* tactics, simplifiers and probes *)
  let () =
    printf "%a@\n"
      (Array.pp " " Format.pp_print_string)
      (Array.init (Z3.get_num_tactics ctx) ~f:(Z3.get_tactic_name ctx)) ;
    let name = "nnf" in
    let t = Z3.mk_tactic ctx name in
    let ctx = Z3.tactic_get_context t in
    printf "%s@\n%s@\n%s@\n"
      (Z3.tactic_get_descr ctx name)
      (Z3.param_descrs_to_string ctx (Z3.tactic_get_param_descrs ctx t))
      (Z3.tactic_get_help ctx t)
  in
  let () =
    printf "%a@\n"
      (Array.pp " " Format.pp_print_string)
      (Array.init
         (Z3.get_num_simplifiers ctx)
         ~f:(Z3.get_simplifier_name ctx) ) ;
    let name = "solve-eqs" in
    let s = Z3.mk_simplifier ctx name in
    let ctx = Z3.simplifier_get_context s in
    printf "%s@\n%s@\n%s@\n"
      (Z3.simplifier_get_descr ctx name)
      (Z3.param_descrs_to_string ctx (Z3.simplifier_get_param_descrs ctx s))
      (Z3.simplifier_get_help ctx s)
  in
  let () =
    printf "%a@\n%s@\n"
      (Array.pp " " Format.pp_print_string)
      (Array.init (Z3.get_num_probes ctx) ~f:(Z3.get_probe_name ctx))
      (Z3.probe_get_descr ctx "is-propositional")
  in
  let p =
    Z3.probe_or ctx
      (Z3.probe_or ctx
         (Z3.probe_and ctx
            (Z3.probe_lt ctx
               (Z3.mk_probe ctx "num-exprs")
               (Z3.probe_const ctx 100.0) )
            (Z3.probe_gt ctx
               (Z3.probe_const ctx 500.0)
               (Z3.mk_probe ctx "num-consts") ) )
         (Z3.probe_and ctx
            (Z3.probe_le ctx (Z3.mk_probe ctx "depth")
               (Z3.probe_const ctx 10.0) )
            (Z3.probe_ge ctx (Z3.probe_const ctx 50.0)
               (Z3.mk_probe ctx "size") ) ) )
      (Z3.probe_eq ctx
         (Z3.mk_probe ctx "arith-max-deg")
         (Z3.mk_probe ctx "arith-avg-deg") )
  in
  let ctx = Z3.probe_get_context p in
  printf "%f@\n" (Z3.probe_apply ctx p g) ;
  let params = Z3.mk_params ctx in
  Z3.params_set_bool ctx params
    (Z3.mk_string_symbol ctx "core.minimize")
    true ;
  let t =
    Z3.tactic_using_params ctx
      (Z3.tactic_and_then ctx
         (Z3.tactic_par_or ctx
            [| Z3.tactic_or_else ctx (Z3.tactic_fail ctx)
                 (Z3.tactic_skip ctx)
             ; Z3.tactic_cond ctx
                 (Z3.mk_probe ctx "is-propositional")
                 (Z3.tactic_try_for ctx (Z3.mk_tactic ctx "sat") 10)
                 (Z3.tactic_try_for ctx (Z3.mk_tactic ctx "smt") 10)
             ; Z3.tactic_par_and_then ctx
                 (Z3.tactic_when ctx p
                    (Z3.tactic_repeat ctx (Z3.mk_tactic ctx "nnf") 32) )
                 (Z3.tactic_fail_if ctx (Z3.probe_not ctx p)) |] )
         (Z3.tactic_fail_if_not_decided ctx) )
      params
  in
  printf "%s@\n"
    (Z3.param_descrs_to_string ctx (Z3.tactic_get_param_descrs ctx t)) ;
  let r = Z3.tactic_apply ctx (Z3.mk_tactic ctx "simplify") g in
  print_apply_result r ;
  let r =
    let params = Z3.mk_params ctx in
    Z3.params_set_bool ctx params
      (Z3.mk_string_symbol ctx "blast_distinct")
      true ;
    Z3.tactic_apply_ex ctx (Z3.mk_tactic ctx "simplify") g params
  in
  print_apply_result r ;
  print_goal g ;
  () ;
  let ctx' = Z3.mk_context [] in
  let g' = Z3.goal_translate ctx g ctx' in
  Z3.goal_reset ctx g ;
  print_goal g ;
  print_goal g' ;
  printf "@\n%s@\n" (Z3.goal_to_dimacs_string ctx g' true) ;
  ()

(* tactics *)
let () =
  printf "@\n=== tactics ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let t =
    Z3.tactic_and_then ctx
      (Z3.tactic_and_then ctx
         (Z3.mk_tactic ctx "simplify")
         (Z3.mk_tactic ctx "normalize-bounds") )
      (Z3.mk_tactic ctx "solve-eqs")
  in
  let i = Z3.mk_int_sort ctx in
  let a = Z3.mk_fresh_const ctx "a" i in
  let b = Z3.mk_fresh_const ctx "b" i in
  let c = Z3.mk_fresh_const ctx "c" i in
  let g = Z3.mk_goal ctx true true false in
  Z3.goal_assert ctx g (Z3.mk_gt ctx a (Z3.mk_int ctx 10 i)) ;
  Z3.goal_assert ctx g
    (Z3.mk_eq ctx b (Z3.mk_add ctx [|a; Z3.mk_int ctx 3 i|])) ;
  Z3.goal_assert ctx g (Z3.mk_gt ctx c b) ;
  let r = Z3.tactic_apply ctx t g in
  printf "apply_result: %s@\n" (Z3.apply_result_to_string ctx r) ;
  let subgoal = Z3.apply_result_get_subgoal ctx r 0 in
  let slv = Z3.mk_solver ctx in
  let params = Z3.mk_params ctx in
  Z3.params_set_bool ctx params (Z3.mk_string_symbol ctx "compact") false ;
  Z3.params_validate ctx params (Z3.solver_get_param_descrs ctx slv) ;
  Z3.solver_set_params ctx slv params ;
  for j = 0 to Z3.goal_size ctx subgoal - 1 do
    Z3.solver_assert ctx slv (Z3.goal_formula ctx subgoal j)
  done ;
  let sat = Z3.solver_check ctx slv in
  printf "is_sat: %a@\n" pp_lbool sat ;
  printf "goal is_sat: %b  is_unsat: %b@\n"
    (Z3.goal_is_decided_sat ctx g)
    (Z3.goal_is_decided_unsat ctx g) ;
  printf "subgoal is_sat: %b  is_unsat: %b@\n"
    (Z3.goal_is_decided_sat ctx subgoal)
    (Z3.goal_is_decided_unsat ctx subgoal) ;
  let m = Z3.solver_get_model ctx slv in
  printf "subgoal model:@\n%s" (Z3.model_to_string ctx m) ;
  ( match Z3.goal_convert_model ctx subgoal None with
  | Some m' -> printf "goal model:@\n%s" (Z3.model_to_string ctx m')
  | None -> printf "goal model: -@\n" ) ;
  ( match Z3.goal_convert_model ctx subgoal (Some m) with
  | Some m' -> printf "goal model:@\n%s" (Z3.model_to_string ctx m')
  | None -> printf "goal model: -@\n" ) ;
  ()
