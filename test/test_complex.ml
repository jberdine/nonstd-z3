open Util

(* complex numbers *)
let () =
  printf "@\n=== complex numbers ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let c = Z3.mk_complex_sort ctx in
  print_sort c ;
  let re = Z3.mk_real ctx 1 2 in
  let im = Z3.mk_real ctx 3 1 in
  let z = Z3.mk_complex ctx re im in
  print_ast z ;
  print_ast (Z3.mk_real_part ctx z) ;
  print_ast (Z3.mk_imag_part ctx z) ;
  print_ast (Z3.simplify ctx (Z3.mk_real_part ctx z)) ;
  print_ast (Z3.simplify ctx (Z3.mk_imag_part ctx z)) ;
  ()

(* complex solving *)
let () =
  printf "@\n=== complex solving ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let c = Z3.mk_complex_sort ctx in
  let z = Z3.mk_const ctx (Z3.mk_string_symbol ctx "z") c in
  let one = Z3.mk_real ctx 1 1 in
  let two = Z3.mk_real ctx 2 1 in
  let slv = Z3.mk_solver ctx in
  Z3.solver_assert ctx slv (Z3.mk_eq ctx z (Z3.mk_complex ctx one two)) ;
  printf "%a@\n" pp_lbool (Z3.solver_check ctx slv) ;
  Z3.solver_assert ctx slv (Z3.mk_eq ctx (Z3.mk_imag_part ctx z) one) ;
  printf "%a@\n" pp_lbool (Z3.solver_check ctx slv) ;
  ()
