open Util

(* solvers *)

let check1 slv c =
  let ctx = Z3.solver_get_context slv in
  Z3.solver_push ctx slv ;
  printf "%i@\n" (Z3.solver_get_num_scopes ctx slv) ;
  Z3.solver_assert ctx slv (Z3.mk_not ctx c) ;
  let is_sat = Z3.solver_check ctx slv in
  printf "%a@\n" pp_lbool is_sat ;
  if is_sat = L_FALSE then
    printf "%s@\n" (Z3.ast_to_string ctx (Z3.solver_get_proof ctx slv))
  else printf "%s@\n" (Z3.model_to_string ctx (Z3.solver_get_model ctx slv)) ;
  Z3.solver_pop ctx slv 1

let check2 slv c =
  let ctx = Z3.solver_get_context slv in
  Z3.solver_push ctx slv ;
  let p = Z3.mk_fresh_const ctx "p" (Z3.mk_bool_sort ctx) in
  Z3.solver_assert_and_track ctx slv (Z3.mk_not ctx c) p ;
  let is_sat = Z3.solver_check ctx slv in
  printf "%a@\n" pp_lbool is_sat ;
  ( if is_sat = L_FALSE then
    printf "%s@\n%s@\n"
      (Z3.ast_vector_to_string ctx (Z3.solver_get_unsat_core ctx slv))
      (Z3.ast_to_string ctx (Z3.solver_get_proof ctx slv))
  else
    let levels =
      let lits = Z3.mk_ast_vector ctx in
      Z3.ast_vector_push ctx lits p ;
      Z3.solver_get_levels ctx slv lits
    in
    printf "%a@\n" (Array.pp "" Format.pp_print_int) levels ;
    printf "%s@\n" (Z3.model_to_string ctx (Z3.solver_get_model ctx slv)) ) ;
  Z3.solver_pop ctx slv 1

let check slv c =
  let ctx = Z3.solver_get_context slv in
  match Z3.solver_check_assumptions ctx slv [|Z3.mk_not ctx c|] with
  | L_FALSE ->
      printf "unsat %s@\n%s@\n"
        (Z3.ast_vector_to_string ctx (Z3.solver_get_unsat_core ctx slv))
        (Z3.ast_to_string ctx (Z3.solver_get_proof ctx slv))
  | L_TRUE ->
      printf "sat %s@\n"
        (Z3.model_to_string ctx (Z3.solver_get_model ctx slv))
  | L_UNDEF ->
      printf "unknown %s@ %s@\n"
        (Z3.solver_get_reason_unknown ctx slv)
        (Z3.model_to_string ctx (Z3.solver_get_model ctx slv))

let () =
  printf "@\n=== solvers 1 ===@\n@\n" ;
  let ctx = Z3.mk_context [("proof", "true")] in
  Z3.enable_trace "mk_modus_ponens" ;
  let _success = Z3.open_log "test.log" in
  let u = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "u") in
  let f = Z3.mk_fresh_func_decl ctx "f" [|u|] u in
  let x = Z3.mk_fresh_const ctx "x" u in
  let y = Z3.mk_fresh_const ctx "y" u in
  let x_eq_y = Z3.mk_eq ctx x y in
  let fx_eq_fy =
    Z3.mk_eq ctx (Z3.mk_app ctx f [|x|]) (Z3.mk_app ctx f [|y|])
  in
  let ffx_eq_fy =
    Z3.mk_eq ctx
      (Z3.mk_app ctx f [|Z3.mk_app ctx f [|x|]|])
      (Z3.mk_app ctx f [|y|])
  in
  let example check slv =
    Z3.solver_assert (Z3.solver_get_context slv) slv x_eq_y ;
    check slv fx_eq_fy ;
    check slv ffx_eq_fy
  in
  let slv = Z3.mk_solver ctx in
  example check1 slv ;
  example check2 slv ;
  example check slv ;
  example check
    (Z3.solver_add_simplifier ctx (Z3.mk_solver ctx)
       (Z3.simplifier_and_then ctx
          (Z3.mk_simplifier ctx "euf-completion")
          (Z3.simplifier_using_params ctx
             (Z3.mk_simplifier ctx "solve-eqs")
             (let params = Z3.mk_params ctx in
              Z3.params_set_bool ctx params
                (Z3.mk_string_symbol ctx "theory_solver")
                false ;
              params ) ) ) ) ;
  let slv2 = Z3.mk_simple_solver ctx in
  example check slv2 ;
  let slv3 = Z3.mk_solver_for_logic ctx (Z3.mk_string_symbol ctx "QF_UF") in
  example check slv3 ;
  printf "assertions: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.solver_get_assertions ctx slv3)) ;
  printf "units: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.solver_get_units ctx slv3)) ;
  printf "non-units: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.solver_get_non_units ctx slv3)) ;
  printf "trail: %s@\n"
    (Z3.ast_vector_to_string ctx (Z3.solver_get_trail ctx slv3)) ;
  example check (Z3.mk_solver_from_tactic ctx (Z3.mk_tactic ctx "qfuf")) ;
  let slv = Z3.mk_solver_from_tactic ctx (Z3.mk_tactic ctx "skip") in
  printf "%s@\n%s@\n"
    (Z3.solver_get_help ctx slv)
    (Z3.param_descrs_to_string ctx (Z3.solver_get_param_descrs ctx slv)) ;
  ()

let () =
  printf "@\n=== solvers 2 ===@\n@\n" ;
  let ctx = Z3.mk_context [("proof", "true")] in
  let slv = Z3.mk_solver ctx in
  let params = Z3.mk_params ctx in
  Z3.params_set_uint ctx params
    (Z3.mk_string_symbol ctx "mbqi.max_iterations")
    3 ;
  Z3.solver_set_params ctx slv params ;
  let int = Z3.mk_int_sort ctx in
  let f = Z3.mk_fresh_func_decl ctx "f" [|int; int|] int in
  let i = Z3.mk_fresh_func_decl ctx "i" [|int|] int in
  let ax =
    let x = Z3.mk_fresh_const ctx "x" int in
    let y = Z3.mk_fresh_const ctx "y" int in
    Z3.mk_forall_const ctx 0
      [|Z3.to_app ctx x; Z3.to_app ctx y|]
      [||]
      (Z3.mk_eq ctx (Z3.mk_app ctx i [|Z3.mk_app ctx f [|x; y|]|]) y)
  in
  Z3.solver_assert ctx slv ax ;
  let w = Z3.mk_fresh_const ctx "w" int in
  let x = Z3.mk_fresh_const ctx "x" int in
  let y = Z3.mk_fresh_const ctx "y" int in
  let z = Z3.mk_fresh_const ctx "z" int in
  Z3.solver_assert ctx slv
    (Z3.mk_eq ctx (Z3.mk_app ctx f [|w; x|]) (Z3.mk_app ctx f [|y; z|])) ;
  printf "@\n%s@\n" (Z3.solver_to_dimacs_string ctx slv true) ;
  check slv (Z3.mk_eq ctx x z) ;
  check slv (Z3.mk_eq ctx w y) ;
  ()

let () =
  printf "@\n=== solvers 3 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let params = Z3.mk_params ctx in
  Z3.params_set_bool ctx params
    (Z3.mk_string_symbol ctx "theory_solver")
    false ;
  let slv = Z3.mk_solver ctx in
  let u = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "u") in
  let f = Z3.mk_fresh_func_decl ctx "f" [|u|] u in
  let a = Z3.mk_fresh_const ctx "a" u in
  let b = Z3.mk_fresh_const ctx "b" u in
  let fa = Z3.mk_app ctx f [|a|] in
  let fb = Z3.mk_app ctx f [|b|] in
  Z3.solver_assert ctx slv (Z3.mk_eq ctx a b) ;
  Z3.solver_assert ctx slv (Z3.mk_distinct ctx [|fa; fb|]) ;
  let status, reps = Z3.get_implied_equalities ctx slv [|a; b; fa; fb|] in
  printf "@[%a@ [@[%a@]]@]@\n" pp_lbool status
    (Array.pp "@;" Format.pp_print_int)
    reps ;
  Z3.solver_reset ctx slv ;
  Z3.solver_assert ctx slv (Z3.mk_eq ctx a b) ;
  let status, reps = Z3.get_implied_equalities ctx slv [|a; b; fa; fb|] in
  printf "@[%a@ [@[%a@]]@]@\n" pp_lbool status
    (Array.pp "@;" Format.pp_print_int)
    reps ;
  let b' = Z3.solver_congruence_root ctx slv a in
  printf "%a@\n" pp_ast b' ;
  let a' = Z3.solver_congruence_next ctx slv b' in
  printf "%a@\n" pp_ast a' ;
  printf "%a@\n" pp_ast (Z3.solver_congruence_explain ctx slv a b') ;
  let b'' = Z3.solver_congruence_next ctx slv a' in
  printf "%a@\n" pp_ast b'' ;
  ()

let () =
  printf "@\n=== solvers 4 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let bool = Z3.mk_bool_sort ctx in
  let a = Z3.mk_fresh_const ctx "a" bool in
  let b = Z3.mk_fresh_const ctx "b" bool in
  let c = Z3.mk_fresh_const ctx "c" bool in
  let d = Z3.mk_fresh_const ctx "d" bool in
  let slv = Z3.mk_solver ctx in
  Z3.solver_assert ctx slv (Z3.mk_implies ctx a b) ;
  Z3.solver_assert ctx slv (Z3.mk_implies ctx c d) ;
  let assumptions = Z3.mk_ast_vector ctx in
  Z3.ast_vector_push ctx assumptions a ;
  Z3.ast_vector_push ctx assumptions c ;
  let variables = Z3.mk_ast_vector ctx in
  Z3.ast_vector_push ctx variables b ;
  Z3.ast_vector_push ctx variables c ;
  Z3.ast_vector_push ctx variables d ;
  let consequences = Z3.mk_ast_vector ctx in
  let status =
    Z3.solver_get_consequences ctx slv assumptions variables consequences
  in
  printf "%a@ %s@\n" pp_lbool status
    (Z3.ast_vector_to_string ctx consequences) ;
  ()

let () =
  printf "@\n=== solvers 5 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let slv = Z3.mk_solver ctx in
  let str =
    {| (declare-fun d!28 () Bool)
       (declare-fun c!27 () Bool)
       (declare-fun b!26 () Bool)
       (declare-fun a!25 () Bool)
       (assert (not (=> (not (ite a!25 b!26 c!27)) d!28))) |}
  in
  Z3.solver_from_string ctx slv str ;
  printf "%s@\n" (Z3.solver_to_string ctx slv) ;
  let slv = Z3.mk_solver ctx in
  let tmp, oc = Filename.open_temp_file "" "" in
  Out_channel.output_string oc str ;
  Out_channel.close oc ;
  Z3.solver_from_file ctx slv tmp ;
  printf "%s@\n" (Z3.solver_to_string ctx slv) ;
  ()

let solver_solve_for ctx slv vars =
  let vars = ast_vector_of_array ctx vars in
  let terms = Z3.mk_ast_vector ctx in
  let guards = Z3.mk_ast_vector ctx in
  Z3.solver_solve_for ctx slv vars terms guards ;
  Array.init (Z3.ast_vector_size ctx vars) ~f:(fun i ->
      ( Z3.ast_vector_get ctx vars i
      , Z3.ast_vector_get ctx terms i
      , Z3.ast_vector_get ctx guards i ) )

let () =
  printf "@\n=== solvers 6 ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let slv = Z3.mk_solver ctx in
  let s = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "s") in
  let f = Z3.mk_fresh_func_decl ctx "f" [|s|] s in
  let x = Z3.mk_fresh_const ctx "x" s in
  let y = Z3.mk_fresh_const ctx "y" s in
  let t = Z3.mk_fresh_const ctx "t" s in
  let u = Z3.mk_fresh_const ctx "u" s in
  let fx = Z3.mk_app ctx f [|x|] in
  let fx_eq_t = Z3.mk_eq ctx fx t in
  let fy = Z3.mk_app ctx f [|y|] in
  let fy_eq_u = Z3.mk_eq ctx fy u in
  let x_eq_y = Z3.mk_eq ctx x y in
  Z3.solver_assert ctx slv fx_eq_t ;
  Z3.solver_assert ctx slv fy_eq_u ;
  Z3.solver_assert ctx slv x_eq_y ;
  let status, reps =
    Z3.get_implied_equalities ctx slv [|x; y; t; u; fx; fy|]
  in
  printf "@[%a@ [@[%a@]]@]@\n" pp_lbool status
    (Array.pp "@;" Format.pp_print_int)
    reps ;
  let x' = Z3.solver_congruence_root ctx slv x in
  printf "%a@\n" pp_ast x' ;
  let z = Z3.solver_congruence_next ctx slv x' in
  printf "%a@\n" pp_ast z ;
  printf "%a@\n" pp_ast (Z3.solver_congruence_explain ctx slv x y) ;
  let w = Z3.solver_congruence_next ctx slv z in
  printf "%a@\n" pp_ast w ;
  let soln = solver_solve_for ctx slv [|x; y|] in
  printf "@[%a@]"
    (Array.pp "@; " (fun ppf (v, t, g) ->
         fprintf ppf "@[%a@ = %a@ when %a@]" pp_ast v pp_ast t pp_ast g ) )
    soln ;
  ()

type cube = Z3.ast array
type 'a or_done = More of 'a | Done of Z3.lbool
type cubes = backtrack_level:int -> cube or_done

let cube ctx slv : cubes =
 fun ~backtrack_level ->
  match
    Z3.solver_cube ctx slv (Z3.mk_ast_vector ctx) backtrack_level
    |> ast_vector_to_array ctx
  with
  | [||] -> Done L_UNDEF
  | [|tt|] when is_true ctx tt -> Done L_TRUE
  | [|ff|] when is_false ctx ff -> Done L_FALSE
  | cube -> More cube

let rec enumerate_cubes :
    f:(cube -> int or_done) -> cubes -> backtrack_level:int -> Z3.lbool =
 fun ~f cubes ~backtrack_level ->
  match cubes ~backtrack_level with
  | Done result -> result
  | More cube -> (
    match f cube with
    | Done result -> result
    | More backtrack_level -> enumerate_cubes ~f cubes ~backtrack_level )

let rec cube_and_conquer ctx slv : Z3.lbool =
  enumerate_cubes (cube ctx slv) ~backtrack_level:max_int ~f:(fun cube ->
      printf "cube: @[%a@]@\n" (Array.pp ",@ " pp_ast) cube ;
      match Z3.solver_check_assumptions ctx slv cube with
      | L_FALSE -> More max_int
      | L_UNDEF -> (
          let slv' = Z3.solver_translate ctx slv ctx in
          Z3.solver_import_model_converter ctx slv slv' ;
          Array.iter ~f:(Z3.solver_assert ctx slv') cube ;
          match cube_and_conquer ctx slv' with
          | L_FALSE -> More max_int
          | is_sat -> Done is_sat )
      | L_TRUE ->
          printf "%s@\n"
            (Z3.model_to_string ctx (Z3.solver_get_model ctx slv)) ;
          Done L_TRUE )

let () =
  printf "@\n=== solver_cube ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let unsat_asserts =
    Z3.parse_smtlib2_string ctx
      {| (declare-sort U 0)
         (declare-fun x0 () U)
         (declare-fun y0 () U)
         (declare-fun z0 () U)
         (declare-fun x1 () U)
         (declare-fun y1 () U)
         (declare-fun z1 () U)
         (declare-fun x2 () U)
         (assert
           (and
             (or (and (= x0 y0) (= y0 x1)) (and (= x0 z0) (= z0 x1)))
             (or (and (= x1 y1) (= y1 x2)) (and (= x1 z1) (= z1 x2)))
             (not (= x0 x2)))) |}
      [||] [||] [||] [||]
  in
  printf "cube_and_conquer:@\n%s@\n"
    (Z3.ast_vector_to_string ctx unsat_asserts) ;
  let slv = Z3.mk_solver_for_logic ctx (Z3.mk_string_symbol ctx "QF_UF") in
  Array.iter
    ~f:(Z3.solver_assert ctx slv)
    (ast_vector_to_array ctx unsat_asserts) ;
  printf "= %a@\n" pp_lbool (cube_and_conquer ctx slv) ;
  let sat_asserts =
    Z3.parse_smtlib2_string ctx
      {| (declare-sort U 0)
         (declare-fun x0 () U)
         (declare-fun y0 () U)
         (declare-fun z0 () U)
         (declare-fun x1 () U)
         (declare-fun y1 () U)
         (declare-fun z1 () U)
         (declare-fun x2 () U)
         (assert
           (and
             (or (and (= x0 y0) (= y0 x1)) (and (= x0 z0) (= z0 x1)))
             (or (and (= x1 y1) (= y1 x2)) (and (= x1 z1) (= z1 x2)))
             (= x0 x2))) |}
      [||] [||] [||] [||]
  in
  printf "cube_and_conquer:@\n%s@\n"
    (Z3.ast_vector_to_string ctx sat_asserts) ;
  let slv = Z3.mk_solver_for_logic ctx (Z3.mk_string_symbol ctx "QF_UF") in
  Array.iter
    ~f:(Z3.solver_assert ctx slv)
    (ast_vector_to_array ctx sat_asserts) ;
  let status = cube_and_conquer ctx slv in
  printf "= %a@\n" pp_lbool status ;
  printf "%s@\n" (Z3.model_to_string ctx (Z3.solver_get_model ctx slv)) ;
  ()

let () =
  printf "@\n=== solver_set_initial_value ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let slv = Z3.mk_simple_solver ctx in
  let p = Z3.mk_fresh_const ctx "p" (Z3.mk_bool_sort ctx) in
  let q = Z3.mk_fresh_const ctx "q" (Z3.mk_bool_sort ctx) in
  Z3.solver_assert ctx slv (Z3.mk_or ctx [|p; q|]) ;
  Z3.solver_set_initial_value ctx slv p (Z3.mk_true ctx) ;
  Z3.solver_set_initial_value ctx slv q (Z3.mk_false ctx) ;
  let sat = Z3.solver_check ctx slv in
  printf "is_sat: %a@\n" pp_lbool sat ;
  let m = Z3.solver_get_model ctx slv in
  printf "p in model: %a@\n" pp_ast
    (Option.get (Z3.model_eval ctx m p true)) ;
  printf "q in model: %a@\n" pp_ast
    (Option.get (Z3.model_eval ctx m q true)) ;
  ()

(* models *)
let () =
  printf "@\n=== models ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let m = Z3.mk_model ctx in
  print_model m ;
  let s = Z3.mk_int_sort ctx in
  let i n = Z3.mk_int ctx n s in
  let k = Z3.mk_fresh_func_decl ctx "k" [||] s in
  Z3.add_const_interp ctx m k (i 4) ;
  print_model m ;
  let f = Z3.mk_fresh_func_decl ctx "f" [|s|] s in
  let fi = Z3.add_func_interp ctx m f (i 1) in
  print_model m ;
  Z3.func_interp_set_else ctx fi (i 0) ;
  print_model m ;
  Z3.func_interp_add_entry ctx fi (ast_vector_of_array ctx [|i 0|]) (i 10) ;
  print_model m ;
  print_ast_opt (Z3.model_eval ctx m (Z3.mk_app ctx f [|i 0|]) false) ;
  print_ast_opt (Z3.model_eval ctx m (Z3.mk_app ctx f [|i 1|]) false) ;
  let ctx' = Z3.mk_context [] in
  let m' = Z3.model_translate ctx m ctx' in
  print_model m' ;
  ()
