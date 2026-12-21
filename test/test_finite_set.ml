open Util

(* finite set sorts *)
let () =
  printf "@\n=== finite set sorts ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_finite_set_sort ctx i in
  print_sort s ;
  printf "%b@\n" (Z3.is_finite_set_sort ctx s) ;
  printf "%b@\n" (Z3.is_finite_set_sort ctx i) ;
  print_sort (Z3.get_finite_set_sort_basis ctx s) ;
  ()

(* finite set operations *)
let () =
  printf "@\n=== finite set operations ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_finite_set_sort ctx i in
  let empty = Z3.mk_finite_set_empty ctx s in
  print_ast empty ;
  let five = Z3.mk_int ctx 5 i in
  let seven = Z3.mk_int ctx 7 i in
  let s5 = Z3.mk_finite_set_singleton ctx five in
  print_ast s5 ;
  let s7 = Z3.mk_finite_set_singleton ctx seven in
  print_ast s7 ;
  print_ast (Z3.mk_finite_set_union ctx s5 s7) ;
  print_ast (Z3.mk_finite_set_intersect ctx s5 s7) ;
  print_ast (Z3.mk_finite_set_difference ctx s5 s7) ;
  let zero = Z3.mk_int ctx 0 i in
  let ten = Z3.mk_int ctx 10 i in
  print_ast (Z3.mk_finite_set_range ctx zero ten) ;
  ()

(* finite set predicates *)
let () =
  printf "@\n=== finite set predicates ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let s = Z3.mk_finite_set_sort ctx i in
  let empty = Z3.mk_finite_set_empty ctx s in
  let five = Z3.mk_int ctx 5 i in
  let s5 = Z3.mk_finite_set_singleton ctx five in
  print_ast (Z3.mk_finite_set_member ctx five s5) ;
  print_ast (Z3.mk_finite_set_member ctx five empty) ;
  print_ast (Z3.mk_finite_set_size ctx s5) ;
  print_ast (Z3.mk_finite_set_size ctx empty) ;
  print_ast (Z3.mk_finite_set_subset ctx empty s5) ;
  print_ast (Z3.mk_finite_set_subset ctx s5 empty) ;
  ()

(* finite set map and filter *)
let () =
  printf "@\n=== finite set map and filter ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let zero = Z3.mk_int ctx 0 i in
  let ten = Z3.mk_int ctx 10 i in
  let range = Z3.mk_finite_set_range ctx zero ten in
  (* map: apply a constant function (Array Int Int) *)
  let f = Z3.mk_const_array ctx i (Z3.mk_int ctx 42 i) in
  print_ast (Z3.mk_finite_set_map ctx f range) ;
  (* filter: apply a constant predicate (Array Int Bool) *)
  let p = Z3.mk_const_array ctx i (Z3.mk_true ctx) in
  print_ast (Z3.mk_finite_set_filter ctx p range) ;
  ()
