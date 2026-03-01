open Util

(* bitvectors *)
let () =
  printf "@\n=== bitvectors ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_bv_sort ctx 4 in
  print_sort s ;
  let b0 = Z3.mk_numeral ctx "0" s in
  print_ast b0 ;
  let b1 = Z3.mk_int ctx 1 s in
  print_ast b1 ;
  let b010 = Z3.mk_bv_numeral ctx [|false; true; false|] in
  print_ast b010 ;
  let b101 = Z3.mk_bv_numeral ctx [|true; false; true|] in
  print_ast b101 ;
  let b1010 = Z3.mk_bv_numeral ctx [|true; false; true; false|] in
  print_ast b1010 ;
  let b11010 = Z3.mk_bv_numeral ctx [|true; true; false; true; false|] in
  print_ast b11010 ;
  print_ast (Z3.mk_bvnot ctx b010) ;
  print_ast (Z3.mk_bvredand ctx b010) ;
  print_ast (Z3.mk_bvredor ctx b010) ;
  print_ast (Z3.mk_bvand ctx b010 b101) ;
  print_ast (Z3.mk_bvor ctx b010 b101) ;
  print_ast (Z3.mk_bvxor ctx b010 b101) ;
  print_ast (Z3.mk_bvnand ctx b010 b101) ;
  print_ast (Z3.mk_bvnor ctx b010 b101) ;
  print_ast (Z3.mk_bvxnor ctx b010 b101) ;
  print_ast (Z3.mk_bvneg ctx b010) ;
  print_ast (Z3.mk_bvadd ctx b010 b101) ;
  print_ast (Z3.mk_bvsub ctx b010 b101) ;
  print_ast (Z3.mk_bvmul ctx b010 b101) ;
  print_ast (Z3.mk_bvudiv ctx b010 b101) ;
  print_ast (Z3.mk_bvsdiv ctx b010 b101) ;
  print_ast (Z3.mk_bvurem ctx b010 b101) ;
  print_ast (Z3.mk_bvsrem ctx b010 b101) ;
  print_ast (Z3.mk_bvsmod ctx b010 b101) ;
  print_ast (Z3.mk_bvult ctx b010 b101) ;
  print_ast (Z3.mk_bvslt ctx b010 b101) ;
  print_ast (Z3.mk_bvule ctx b010 b101) ;
  print_ast (Z3.mk_bvsle ctx b010 b101) ;
  print_ast (Z3.mk_bvuge ctx b010 b101) ;
  print_ast (Z3.mk_bvsge ctx b010 b101) ;
  print_ast (Z3.mk_bvugt ctx b010 b101) ;
  print_ast (Z3.mk_bvsgt ctx b010 b101) ;
  print_ast (Z3.mk_concat ctx b010 b101) ;
  print_ast (Z3.mk_extract ctx 2 1 b010) ;
  print_ast (Z3.mk_sign_ext ctx 4 b101) ;
  print_ast (Z3.mk_zero_ext ctx 4 b101) ;
  print_ast (Z3.mk_repeat ctx 4 b101) ;
  print_ast (Z3.mk_bit2bool ctx 1 b101) ;
  print_ast (Z3.mk_bvshl ctx b010 b101) ;
  print_ast (Z3.mk_bvlshr ctx b010 b101) ;
  print_ast (Z3.mk_bvashr ctx b010 b101) ;
  print_ast (Z3.mk_rotate_left ctx 1 b101) ;
  print_ast (Z3.mk_rotate_right ctx 1 b101) ;
  print_ast (Z3.mk_ext_rotate_left ctx b010 b101) ;
  print_ast (Z3.mk_ext_rotate_right ctx b010 b101) ;
  print_ast (Z3.mk_int2bv ctx 3 (Z3.mk_int ctx 2 i)) ;
  print_ast (Z3.mk_bv2int ctx b101 false) ;
  print_ast (Z3.mk_bv2int ctx b010 true) ;
  print_ast (Z3.mk_bvadd_no_overflow ctx b010 b101 false) ;
  print_ast (Z3.mk_bvadd_no_overflow ctx b010 b101 true) ;
  print_ast (Z3.mk_bvadd_no_underflow ctx b010 b101) ;
  print_ast (Z3.mk_bvsub_no_overflow ctx b010 b101) ;
  print_ast (Z3.mk_bvsub_no_underflow ctx b010 b101 false) ;
  print_ast (Z3.mk_bvsub_no_underflow ctx b010 b101 true) ;
  print_ast (Z3.mk_bvsdiv_no_overflow ctx b010 b101) ;
  print_ast (Z3.mk_bvneg_no_overflow ctx b010) ;
  print_ast (Z3.mk_bvmul_no_overflow ctx b010 b101 false) ;
  print_ast (Z3.mk_bvmul_no_overflow ctx b010 b101 true) ;
  print_ast (Z3.mk_bvmul_no_underflow ctx b010 b101) ;
  (* sort eq *)
  printf "%b %b@\n"
    (Z3.is_eq_sort ctx (Z3.get_sort ctx b010) (Z3.get_sort ctx b101))
    (Z3.is_eq_sort ctx (Z3.get_sort ctx b1010) (Z3.get_sort ctx b11010)) ;
  ()
