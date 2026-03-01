open Util

(* integers *)
let () =
  printf "@\n=== integers ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_int_sort ctx in
  print_sort s ;
  (* constants *)
  let i0 = Z3.mk_numeral ctx "0" s in
  print_ast i0 ;
  let i1 = Z3.mk_int ctx 1 s in
  print_ast i1 ;
  let i2 = Z3.mk_int ctx 2 s in
  print_ast i2 ;
  let i3 = Z3.mk_int ctx 3 s in
  print_ast i3 ;
  print_ast (Z3.mk_numeral ctx "18446744073709551616" s) ;
  let check_int i =
    printf "int %i: %s@\n" i (Z3.ast_to_string ctx (Z3.mk_int ctx i s))
  in
  check_int Int.min_int ;
  check_int (Int.min_int + 1) ;
  check_int (Int32.to_int Int32.min_int - 1) ;
  check_int (Int32.to_int Int32.min_int) ;
  check_int (Int32.to_int Int32.max_int) ;
  check_int (Int32.to_int Int32.max_int + 1) ;
  check_int Int.max_int ;
  check_int (Int.max_int + 1) ;
  let check_uint i =
    printf "uint %i: %s@\n" i
      (Z3.ast_to_string ctx (Z3.mk_unsigned_int ctx i s))
  in
  check_uint Int.min_int ;
  check_uint (Int32.to_int Int32.min_int) ;
  check_uint (Int32.to_int Int32.max_int) ;
  check_uint (Int32.to_int Int32.max_int + 1) ;
  check_uint Int.max_int ;
  check_uint (Int.max_int + 1) ;
  let check_int64 i =
    printf "int64 %Li: %s@\n" i (Z3.ast_to_string ctx (Z3.mk_int64 ctx i s))
  in
  check_int64 Int64.(min_int - 1L) ;
  check_int64 Int64.min_int ;
  check_int64 Int64.(min_int + 1L) ;
  check_int64 Int64.max_int ;
  check_int64 Int64.(max_int + 1L) ;
  let check_uint64 i =
    printf "uint64 %Li: %s@\n" i
      (Z3.ast_to_string ctx (Z3.mk_unsigned_int64 ctx i s))
  in
  check_uint64 Int64.(min_int - 1L) ;
  check_uint64 Int64.min_int ;
  check_uint64 Int64.max_int ;
  check_uint64 Int64.(max_int + 1L) ;
  (* operations *)
  print_ast (Z3.mk_add ctx [|i3; i2; i1|]) ;
  print_ast (Z3.mk_mul ctx [|i3; i2; i1|]) ;
  print_ast (Z3.mk_sub ctx [|i3; i2; i1|]) ;
  print_ast (Z3.mk_unary_minus ctx i3) ;
  print_ast (Z3.mk_div ctx i3 i2) ;
  print_ast (Z3.mk_mod ctx i3 i2) ;
  print_ast (Z3.mk_rem ctx i3 i2) ;
  print_ast (Z3.mk_abs ctx (Z3.mk_int ctx (Int32.to_int Int32.min_int) s)) ;
  print_ast (Z3.mk_power ctx i3 i2) ;
  print_ast (Z3.mk_lt ctx i3 i2) ;
  print_ast (Z3.mk_le ctx i3 i2) ;
  print_ast (Z3.mk_gt ctx i3 i2) ;
  print_ast (Z3.mk_ge ctx i3 i2) ;
  print_ast (Z3.mk_divides ctx i3 i2) ;
  ()

(* finite domains *)
let () =
  printf "@\n=== finite domains ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_finite_domain_sort ctx (Z3.mk_string_symbol ctx "fd") 32L in
  print_sort s ;
  let f0 = Z3.mk_numeral ctx "0" s in
  print_ast f0 ;
  let f1 = Z3.mk_int ctx 1 s in
  print_ast f1 ;
  ()

(* reals *)
let () =
  printf "@\n=== reals ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_real_sort ctx in
  print_sort s ;
  let z = Z3.mk_numeral ctx "0" s in
  print_ast z ;
  let r = Z3.mk_real ctx 2 3 in
  print_ast r ;
  let t = Z3.mk_real ctx 2 1 in
  print_ast t ;
  print_ast (Z3.mk_real_int64 ctx 2L 3L) ;
  print_ast (Z3.mk_int2real ctx (Z3.mk_int ctx 3 i)) ;
  print_ast (Z3.mk_real2int ctx r) ;
  print_ast (Z3.mk_is_int ctx r) ;
  ()

(* polynomials *)
let () =
  printf "@\n=== polynomials ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_real_sort ctx in
  let v = Z3.mk_fresh_const ctx "v" s in
  let a = Z3.mk_fresh_const ctx "a" s in
  let b = Z3.mk_fresh_const ctx "b" s in
  let c = Z3.mk_fresh_const ctx "c" s in
  printf "%s@\n"
    (Z3.ast_vector_to_string ctx
       (Z3.polynomial_subresultants ctx
          (Z3.mk_mul ctx [|Z3.mk_sub ctx [|v; a|]; Z3.mk_sub ctx [|v; b|]|])
          (Z3.mk_sub ctx [|v; c|])
          v ) ) ;
  ()

(* algebraic numbers *)
let () =
  printf "@\n=== algebraic numbers ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_real_sort ctx in
  let sqrt2 = Z3.algebraic_root ctx (Z3.mk_real ctx 2 1) 2 in
  print_ast sqrt2 ;
  let sqrt3 = Z3.algebraic_root ctx (Z3.mk_real ctx 3 1) 2 in
  print_ast sqrt3 ;
  let poly =
    Z3.mk_sub ctx
      [| Z3.mk_power ctx (Z3.mk_bound ctx 0 s) (Z3.mk_real ctx 2 1)
       ; Z3.mk_power ctx (Z3.mk_bound ctx 1 s) (Z3.mk_real ctx 4 1)
       ; Z3.mk_real ctx 1 1 |]
  in
  print_ast poly ;
  let roots = Z3.algebraic_roots ctx poly [|sqrt3|] in
  printf "%s@\n" (Z3.ast_vector_to_string ctx roots) ;
  let r0 = Z3.ast_vector_get ctx roots 0 in
  print_ast r0 ;
  let r1 = Z3.ast_vector_get ctx roots 1 in
  print_ast r1 ;
  printf "%i@\n" (Z3.algebraic_eval ctx poly [|sqrt2; sqrt3|]) ;
  printf "%s@\n"
    (Z3.ast_vector_to_string ctx (Z3.algebraic_get_poly ctx r0)) ;
  print_ast (Z3.algebraic_add ctx r0 sqrt3) ;
  print_ast (Z3.algebraic_sub ctx r0 sqrt3) ;
  print_ast (Z3.algebraic_mul ctx r0 sqrt3) ;
  print_ast (Z3.algebraic_div ctx r0 sqrt3) ;
  print_ast (Z3.algebraic_power ctx r0 2) ;
  printf "%b@\n" (Z3.algebraic_lt ctx r0 sqrt3) ;
  printf "%b@\n" (Z3.algebraic_gt ctx r0 sqrt3) ;
  printf "%b@\n" (Z3.algebraic_le ctx r0 sqrt3) ;
  printf "%b@\n" (Z3.algebraic_ge ctx r0 sqrt3) ;
  printf "%b@\n" (Z3.algebraic_eq ctx r0 sqrt3) ;
  printf "%b@\n" (Z3.algebraic_eq ctx (Z3.algebraic_power ctx r0 2) sqrt2) ;
  printf "%b@\n" (Z3.algebraic_neq ctx r0 sqrt3) ;
  ()

(* real closed fields *)
let () =
  printf "@\n=== real closed fields ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let pi3 = Z3.rcf_mk_rational ctx "3.14" in
  print_rcf_num pi3 ;
  let n, d = Z3.rcf_get_numerator_denominator ctx pi3 in
  print_rcf_num n ;
  print_rcf_num d ;
  print_rcf_num (Z3.rcf_mk_small_int ctx 42) ;
  let pi = Z3.rcf_mk_pi ctx in
  print_rcf_num pi ;
  print_rcf_num (Z3.rcf_mk_e ctx) ;
  let eps = Z3.rcf_mk_infinitesimal ctx in
  let roots =
    Z3.rcf_mk_roots ctx
      [| Z3.rcf_mk_small_int ctx (-2)
       ; Z3.rcf_mk_small_int ctx 0
       ; Z3.rcf_mk_small_int ctx 1 |]
  in
  printf "%a@\n" (Array.pp "@\n" pp_rcf_num) roots ;
  let ( success
      , lower_is_inf
      , lower_is_open
      , lower
      , upper_is_inf
      , upper_is_open
      , upper ) =
    Z3.rcf_interval ctx roots.(0)
  in
  printf "success: %i " success ;
  printf "lower_is_inf: %b " lower_is_inf ;
  printf "lower_is_open: %b " lower_is_open ;
  printf "upper_is_inf: %b " upper_is_inf ;
  printf "upper_is_open: %b@\n" upper_is_open ;
  print_rcf_num_opt lower ;
  print_rcf_num_opt upper ;
  print_rcf_num eps ;
  print_rcf_num (Z3.rcf_add ctx pi eps) ;
  print_rcf_num (Z3.rcf_sub ctx pi eps) ;
  print_rcf_num (Z3.rcf_mul ctx pi eps) ;
  print_rcf_num (Z3.rcf_div ctx pi eps) ;
  print_rcf_num (Z3.rcf_neg ctx pi) ;
  print_rcf_num (Z3.rcf_inv ctx pi) ;
  print_rcf_num (Z3.rcf_power ctx eps 2) ;
  printf "%b@\n" (Z3.rcf_lt ctx pi eps) ;
  printf "%b@\n" (Z3.rcf_gt ctx pi eps) ;
  printf "%b@\n" (Z3.rcf_le ctx pi eps) ;
  printf "%b@\n" (Z3.rcf_ge ctx pi eps) ;
  printf "%b@\n" (Z3.rcf_eq ctx pi eps) ;
  printf "%b@\n" (Z3.rcf_neq ctx pi eps) ;
  (* Trigger sign conditions by creating roots that are infinitesimally close.
   * Use polynomial (x^2 - 2)(x^2 - 2 - eps) which expands to:
   * x^4 - (4+eps)x^2 + 2(2+eps) = x^4 - (4+eps)x^2 + (4+2eps) . This has
   * roots at ±sqrt(2) and ±sqrt(2+eps), which are infinitesimally close. *)
  let two = Z3.rcf_mk_small_int ctx 2 in
  let four = Z3.rcf_mk_small_int ctx 4 in
  let four_plus_eps = Z3.rcf_add ctx four eps in
  let four_plus_2eps = Z3.rcf_add ctx four (Z3.rcf_mul ctx two eps) in
  let roots_close =
    Z3.rcf_mk_roots ctx
      [| four_plus_2eps
       ; Z3.rcf_mk_small_int ctx 0
       ; Z3.rcf_neg ctx four_plus_eps
       ; Z3.rcf_mk_small_int ctx 0
       ; Z3.rcf_mk_small_int ctx 1 |]
  in
  printf "%a@\n" (Array.pp "@\n" pp_rcf_num) roots_close ;
  ()
