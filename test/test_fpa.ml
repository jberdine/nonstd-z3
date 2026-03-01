open Util

(* floating-point arithmetic *)
let () =
  printf "@\n=== floating-point arithmetic ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  print_sort (Z3.mk_fpa_rounding_mode_sort ctx) ;
  let rm = Z3.mk_fpa_round_nearest_ties_to_even ctx in
  print_ast rm ;
  print_ast (Z3.mk_fpa_rne ctx) ;
  print_ast (Z3.mk_fpa_round_nearest_ties_to_away ctx) ;
  print_ast (Z3.mk_fpa_rna ctx) ;
  print_ast (Z3.mk_fpa_round_toward_positive ctx) ;
  print_ast (Z3.mk_fpa_rtp ctx) ;
  print_ast (Z3.mk_fpa_round_toward_negative ctx) ;
  print_ast (Z3.mk_fpa_rtn ctx) ;
  print_ast (Z3.mk_fpa_round_toward_zero ctx) ;
  print_ast (Z3.mk_fpa_rtz ctx) ;
  print_ast (Z3.mk_fpa_rna ctx) ;
  let s = Z3.mk_fpa_sort ctx 3 5 in
  print_sort s ;
  print_sort (Z3.mk_fpa_sort_half ctx) ;
  print_sort (Z3.mk_fpa_sort_16 ctx) ;
  print_sort (Z3.mk_fpa_sort_single ctx) ;
  print_sort (Z3.mk_fpa_sort_32 ctx) ;
  print_sort (Z3.mk_fpa_sort_double ctx) ;
  print_sort (Z3.mk_fpa_sort_64 ctx) ;
  print_sort (Z3.mk_fpa_sort_quadruple ctx) ;
  print_sort (Z3.mk_fpa_sort_128 ctx) ;
  print_ast (Z3.mk_fpa_nan ctx s) ;
  print_ast (Z3.mk_fpa_inf ctx s true) ;
  print_ast (Z3.mk_fpa_inf ctx s false) ;
  print_ast (Z3.mk_fpa_zero ctx s true) ;
  print_ast (Z3.mk_fpa_zero ctx s false) ;
  let b0 = Z3.mk_bv_numeral ctx [|false|] in
  let b010 = Z3.mk_bv_numeral ctx [|false; true; false|] in
  print_sort (Z3.get_sort ctx b010) ;
  let b11010 = Z3.mk_bv_numeral ctx [|true; true; false; true; false|] in
  print_sort (Z3.get_sort ctx b11010) ;
  let fp_bv = Z3.mk_fpa_fp ctx b0 b010 b11010 in
  print_ast fp_bv ;
  print_sort (Z3.get_sort ctx fp_bv) ;
  let pi = Z3.mk_fpa_numeral_float ctx 3.14 s in
  print_ast pi ;
  let npi = Z3.mk_fpa_numeral_float ctx (-3.14) s in
  print_ast npi ;
  print_ast (Z3.mk_fpa_numeral_double ctx 3.14 s) ;
  let fp2 = Z3.mk_fpa_numeral_int ctx 2 s in
  print_ast fp2 ;
  print_ast (Z3.mk_fpa_numeral_int_uint ctx true 2 3 s) ;
  print_ast (Z3.mk_fpa_numeral_int64_uint64 ctx false (-1L) 4L s) ;
  print_ast (Z3.mk_fpa_abs ctx pi) ;
  print_ast (Z3.mk_fpa_neg ctx fp2) ;
  print_ast (Z3.mk_fpa_add ctx rm pi fp2) ;
  print_ast (Z3.mk_fpa_sub ctx rm pi fp2) ;
  print_ast (Z3.mk_fpa_mul ctx rm pi fp2) ;
  print_ast (Z3.mk_fpa_div ctx rm pi fp2) ;
  print_ast (Z3.mk_fpa_fma ctx rm pi fp2 npi) ;
  print_ast (Z3.mk_fpa_sqrt ctx rm fp2) ;
  print_ast (Z3.mk_fpa_rem ctx pi fp2) ;
  print_ast (Z3.mk_fpa_round_to_integral ctx rm pi) ;
  print_ast (Z3.mk_fpa_min ctx pi fp2) ;
  print_ast (Z3.mk_fpa_max ctx pi fp2) ;
  print_ast (Z3.mk_fpa_leq ctx pi fp2) ;
  print_ast (Z3.mk_fpa_lt ctx pi fp2) ;
  print_ast (Z3.mk_fpa_geq ctx pi fp2) ;
  print_ast (Z3.mk_fpa_gt ctx pi fp2) ;
  print_ast (Z3.mk_fpa_eq ctx pi fp2) ;
  print_ast (Z3.mk_fpa_is_normal ctx pi) ;
  print_ast (Z3.mk_fpa_is_subnormal ctx pi) ;
  print_ast (Z3.mk_fpa_is_zero ctx pi) ;
  print_ast (Z3.mk_fpa_is_infinite ctx pi) ;
  print_ast (Z3.mk_fpa_is_nan ctx pi) ;
  print_ast (Z3.mk_fpa_is_negative ctx pi) ;
  print_ast (Z3.mk_fpa_is_positive ctx pi) ;
  let bv = Z3.mk_fpa_to_ieee_bv ctx pi in
  print_ast bv ;
  print_ast (Z3.mk_fpa_to_fp_bv ctx bv s) ;
  print_ast (Z3.mk_fpa_to_fp_float ctx rm fp_bv s) ;
  print_ast (Z3.mk_fpa_to_fp_real ctx rm (Z3.mk_real ctx 2 3) s) ;
  print_ast
    (Z3.mk_fpa_to_fp_int_real ctx rm
       (Z3.mk_int ctx 2 (Z3.mk_int_sort ctx))
       (Z3.mk_real ctx 2 3) s ) ;
  print_ast (Z3.mk_fpa_to_fp_signed ctx rm b11010 s) ;
  print_ast (Z3.mk_fpa_to_fp_unsigned ctx rm b11010 s) ;
  print_ast (Z3.mk_fpa_to_ubv ctx rm pi 8) ;
  print_ast (Z3.mk_fpa_to_sbv ctx rm pi 8) ;
  print_ast (Z3.mk_fpa_to_real ctx pi) ;
  ()
