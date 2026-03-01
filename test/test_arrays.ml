open Util

(* arrays *)
let () =
  printf "@\n=== arrays ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_array_sort ctx i i in
  print_sort s ;
  let a0 = Z3.mk_const_array ctx i (Z3.mk_int ctx 10 i) in
  print_ast a0 ;
  print_ast (Z3.mk_select ctx a0 (Z3.mk_int ctx 2 i)) ;
  print_ast (Z3.mk_select_n ctx a0 [|Z3.mk_int ctx 2 i|]) ;
  print_ast (Z3.mk_store ctx a0 (Z3.mk_int ctx 2 i) (Z3.mk_int ctx 5 i)) ;
  print_ast (Z3.mk_map ctx (Z3.mk_fresh_func_decl ctx "f" [|i|] i) [|a0|]) ;
  print_ast (Z3.mk_array_default ctx a0) ;
  print_ast (Z3.mk_as_array ctx (Z3.mk_fresh_func_decl ctx "g" [|i|] i)) ;
  print_ast (Z3.mk_array_ext ctx a0 (Z3.mk_fresh_const ctx "a" s)) ;
  ()

(* multi-dimensional arrays *)
let () =
  printf "@\n=== multi-dimensional arrays ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_array_sort_n ctx [|i; i|] i in
  print_sort s ;
  let a0 = Z3.mk_fresh_const ctx "a" s in
  print_ast a0 ;
  print_ast (Z3.mk_select_n ctx a0 [|Z3.mk_int ctx 2 i; Z3.mk_int ctx 1 i|]) ;
  print_ast
    (Z3.mk_store_n ctx a0
       [|Z3.mk_int ctx 2 i; Z3.mk_int ctx 1 i|]
       (Z3.mk_int ctx 5 i) ) ;
  ()
