open Util

(* finite field sorts *)
let () =
  printf "@\n=== finite field sorts ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let f5 = Z3.mk_finite_field_sort ctx "5" in
  print_sort f5 ;
  printf "%s@\n" (Z3.get_finite_field_sort_size ctx f5) ;
  let mersenne127 = "170141183460469231731687303715884105727" in
  let f = Z3.mk_finite_field_sort ctx mersenne127 in
  print_sort f ;
  printf "%s@\n" (Z3.get_finite_field_sort_size ctx f) ;
  ( try
      print_sort (Z3.mk_finite_field_sort ctx "6") ;
      printf "failed to get expected exception@\n"
    with Z3.Fatal msg -> printf "not a prime: %s@\n" msg ) ;
  ()

(* finite field operations *)
let () =
  printf "@\n=== finite field operations ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let f5 = Z3.mk_finite_field_sort ctx "5" in
  let x = Z3.mk_const ctx (Z3.mk_string_symbol ctx "x") f5 in
  let y = Z3.mk_const ctx (Z3.mk_string_symbol ctx "y") f5 in
  let three = Z3.mk_numeral ctx "3" f5 in
  print_ast three ;
  print_ast (Z3.mk_ff_add ctx [|x; y; three|]) ;
  print_ast (Z3.mk_ff_mul ctx [|x; y|]) ;
  print_ast (Z3.mk_ff_neg ctx x) ;
  print_ast (Z3.mk_ff_bitsum ctx [|x; y; three|]) ;
  print_ast (Z3.simplify ctx (Z3.mk_ff_add ctx [|three; three|])) ;
  ()

(* finite field solving *)
let () =
  printf "@\n=== finite field solving ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let f5 = Z3.mk_finite_field_sort ctx "5" in
  let x = Z3.mk_const ctx (Z3.mk_string_symbol ctx "x") f5 in
  let x2 = Z3.mk_ff_mul ctx [|x; x|] in
  (* the squares in the field are 0, 1 and 4 *)
  let is_square n =
    let slv = Z3.mk_solver ctx in
    Z3.solver_assert ctx slv (Z3.mk_eq ctx x2 (Z3.mk_numeral ctx n f5)) ;
    let result = Z3.solver_check ctx slv in
    printf "%s: %a@\n" n pp_lbool result ;
    if result = L_TRUE then
      let m = Z3.solver_get_model ctx slv in
      print_ast_opt (Z3.model_eval ctx m x2 true)
  in
  is_square "4" ;
  is_square "2" ;
  ()
