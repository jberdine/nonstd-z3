open Util

(* sets *)
let () =
  printf "@\n=== sets ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_set_sort ctx i in
  print_sort s ;
  let a0 = Z3.mk_empty_set ctx i in
  print_ast a0 ;
  let a1 = Z3.mk_full_set ctx i in
  print_ast a1 ;
  print_ast (Z3.mk_set_add ctx a0 (Z3.mk_int ctx 2 i)) ;
  print_ast (Z3.mk_set_del ctx a1 (Z3.mk_int ctx 2 i)) ;
  print_ast (Z3.mk_set_union ctx [|a0; a1|]) ;
  print_ast (Z3.mk_set_intersect ctx [|a0; a1|]) ;
  print_ast (Z3.mk_set_difference ctx a0 a1) ;
  print_ast (Z3.mk_set_complement ctx a0) ;
  print_ast (Z3.mk_set_member ctx (Z3.mk_int ctx 2 i) a0) ;
  print_ast (Z3.mk_set_subset ctx a0 a1) ;
  ()

(* sequences *)
let () =
  printf "@\n=== sequences ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_seq_sort ctx i in
  print_sort s ;
  printf "%b@\n" (Z3.is_seq_sort ctx s) ;
  print_sort (Z3.get_seq_sort_basis ctx s) ;
  let s0 = Z3.mk_seq_empty ctx s in
  print_ast s0 ;
  let s1 = Z3.mk_seq_unit ctx (Z3.mk_int ctx 10 i) in
  print_ast s1 ;
  let s2 = Z3.mk_seq_unit ctx (Z3.mk_int ctx 20 i) in
  print_ast s2 ;
  print_ast (Z3.mk_seq_concat ctx [|s0; s1; s2|]) ;
  print_ast (Z3.mk_seq_prefix ctx s0 s2) ;
  print_ast (Z3.mk_seq_suffix ctx s0 s2) ;
  print_ast (Z3.mk_seq_contains ctx s2 s1) ;
  print_ast
    (Z3.mk_seq_extract ctx s2 (Z3.mk_int ctx 0 i) (Z3.mk_int ctx 1 i)) ;
  print_ast (Z3.mk_seq_replace ctx s2 s1 s2) ;
  print_ast (Z3.mk_seq_replace_all ctx s2 s1 s2) ;
  print_ast (Z3.mk_seq_replace_re ctx s2 (Z3.mk_seq_to_re ctx s1) s2) ;
  print_ast (Z3.mk_seq_replace_re_all ctx s2 (Z3.mk_seq_to_re ctx s1) s2) ;
  print_ast (Z3.mk_seq_at ctx s2 (Z3.mk_int ctx 1 i)) ;
  print_ast (Z3.mk_seq_nth ctx s2 (Z3.mk_int ctx 1 i)) ;
  print_ast (Z3.mk_seq_length ctx s2) ;
  print_ast (Z3.mk_seq_index ctx s2 s1 (Z3.mk_int ctx 1 i)) ;
  print_ast (Z3.mk_seq_last_index ctx s2 s1) ;
  let s1_pow_3 = Z3.mk_seq_power ctx s1 (Z3.mk_int ctx 3 i) in
  print_ast s1_pow_3 ;
  print_ast (Z3.simplify ctx (Z3.mk_seq_length ctx s1_pow_3)) ;
  let i2 = Z3.mk_int ctx 2 i in
  let v = Z3.mk_fresh_const ctx "v" i in
  let v' = Z3.to_app ctx v in
  let o = Z3.mk_fresh_const ctx "o" i in
  let o' = Z3.to_app ctx o in
  let a = Z3.mk_fresh_const ctx "a" i in
  let a' = Z3.to_app ctx a in
  let f = Z3.mk_lambda_const ctx [|v'|] (Z3.mk_mul ctx [|i2; v|]) in
  print_ast (Z3.mk_seq_map ctx f s1) ;
  let f = Z3.mk_lambda_const ctx [|v'; o'|] (Z3.mk_mul ctx [|v; o|]) in
  print_ast (Z3.mk_seq_mapi ctx f (Z3.mk_int ctx 0 i) s1) ;
  let f = Z3.mk_lambda_const ctx [|a'; v'|] (Z3.mk_add ctx [|a; v|]) in
  print_ast (Z3.mk_seq_foldl ctx f (Z3.mk_int ctx 1 i) s1) ;
  let f =
    Z3.mk_lambda_const ctx [|o'; a'; v'|] (Z3.mk_add ctx [|o; a; v|])
  in
  print_ast
    (Z3.mk_seq_foldli ctx f (Z3.mk_int ctx 0 i) (Z3.mk_int ctx 1 i) s1) ;
  ()

(* regular expressions *)
let () =
  printf "@\n=== regular expressions ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_seq_sort ctx i in
  let r = Z3.mk_re_sort ctx s in
  print_sort r ;
  printf "%b@\n" (Z3.is_re_sort ctx r) ;
  print_sort (Z3.get_re_sort_basis ctx r) ;
  let s1 = Z3.mk_seq_unit ctx (Z3.mk_int ctx 10 i) in
  let s2 = Z3.mk_seq_unit ctx (Z3.mk_int ctx 20 i) in
  let r1 = Z3.mk_seq_to_re ctx s1 in
  print_ast r1 ;
  let r2 = Z3.mk_seq_to_re ctx s2 in
  print_ast r2 ;
  print_ast (Z3.mk_seq_in_re ctx s2 r1) ;
  print_ast (Z3.mk_re_plus ctx r1) ;
  print_ast (Z3.mk_re_star ctx r1) ;
  print_ast (Z3.mk_re_option ctx r1) ;
  print_ast (Z3.mk_re_union ctx [|r1; r2|]) ;
  print_ast (Z3.mk_re_concat ctx [|r1; r2|]) ;
  print_ast (Z3.mk_re_range ctx s1 s2) ;
  print_ast (Z3.mk_re_allchar ctx r) ;
  print_ast (Z3.mk_re_loop ctx r1 1 3) ;
  print_ast (Z3.mk_re_power ctx r1 2) ;
  print_ast (Z3.mk_re_intersect ctx [|r1; r2|]) ;
  print_ast (Z3.mk_re_complement ctx r1) ;
  print_ast (Z3.mk_re_diff ctx r1 r2) ;
  print_ast (Z3.mk_re_empty ctx r) ;
  print_ast (Z3.mk_re_full ctx r) ;
  ()

(* characters *)
let () =
  printf "@\n=== characters ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let c = Z3.mk_char_sort ctx in
  print_sort c ;
  printf "%b@\n" (Z3.is_char_sort ctx c) ;
  let i = Z3.mk_char ctx 105 in
  print_ast i ;
  let i_bv18 = Z3.mk_int ctx 105 (Z3.mk_bv_sort ctx 18) in
  let j = Z3.mk_char ctx 106 in
  print_ast j ;
  print_ast (Z3.mk_char_le ctx i j) ;
  print_ast (Z3.mk_char_to_int ctx i) ;
  print_ast (Z3.mk_char_to_bv ctx i) ;
  print_ast (Z3.mk_char_from_bv ctx i_bv18) ;
  print_ast (Z3.mk_char_is_digit ctx i) ;
  ()

(* strings *)
let () =
  printf "@\n=== strings ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_string_sort ctx in
  print_sort s ;
  printf "%b@\n" (Z3.is_string_sort ctx s) ;
  let foo = Z3.mk_string ctx "foo" in
  print_ast foo ;
  let horns = "🤘" in
  let a1 = Z3.mk_string ctx horns in
  print_ast a1 ;
  let a2 = Z3.mk_string ctx "\\u{f0}\\u{9f}\\u{a4}\\u{98}" in
  print_ast a2 ;
  print_ast (Z3.mk_lstring ctx horns) ;
  print_ast (Z3.mk_lstring ctx "") ;
  print_ast
    (Z3.mk_u32string ctx
       [| int_of_string "0xf0"
        ; int_of_string "0x9f"
        ; int_of_string "0xa4"
        ; int_of_string "0x98" |] ) ;
  print_ast (Z3.mk_str_lt ctx a1 a2) ;
  print_ast (Z3.mk_str_le ctx a1 a2) ;
  print_ast (Z3.mk_str_to_int ctx a1) ;
  print_ast (Z3.mk_int_to_str ctx (Z3.mk_int ctx 2 i)) ;
  print_ast (Z3.mk_string_to_code ctx a1) ;
  print_ast (Z3.mk_string_from_code ctx (Z3.mk_int ctx 4 i)) ;
  print_ast (Z3.mk_ubv_to_str ctx (Z3.mk_bv_numeral ctx [|true; false|])) ;
  print_ast (Z3.mk_sbv_to_str ctx (Z3.mk_bv_numeral ctx [|true; false|])) ;
  ()
