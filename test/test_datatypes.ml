open Util

(* tuples *)
let () =
  printf "@\n=== tuples ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let r = Z3.mk_real_sort ctx in
  let pair, mk_pair, [|fst; snd|] =
    Z3.mk_tuple_sort ctx
      (Z3.mk_string_symbol ctx "pair")
      [|Z3.mk_string_symbol ctx "fst"; Z3.mk_string_symbol ctx "snd"|]
      [|i; r|]
  in
  print_sort pair ;
  let p = Z3.mk_app ctx mk_pair [|Z3.mk_int ctx 4 i; Z3.mk_real ctx 2 3|] in
  print_ast p ;
  print_ast (Z3.mk_app ctx fst [|p|]) ;
  print_ast (Z3.mk_app ctx snd [|p|]) ;
  ()

(* enumerations *)
let () =
  printf "@\n=== enumerations ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let enum, [|mk_one; mk_two|], [|is_one; is_two|] =
    Z3.mk_enumeration_sort ctx
      (Z3.mk_string_symbol ctx "enum")
      [|Z3.mk_string_symbol ctx "one"; Z3.mk_string_symbol ctx "two"|]
  in
  print_sort enum ;
  let e1 = Z3.mk_app ctx mk_one [||] in
  print_ast e1 ;
  print_ast (Z3.mk_app ctx is_one [|e1|]) ;
  let e2 = Z3.mk_app ctx mk_two [||] in
  print_ast e2 ;
  print_ast (Z3.mk_app ctx is_two [|e2|]) ;
  ()

(* lists *)
let () =
  printf "@\n=== lists ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let i = Z3.mk_int_sort ctx in
  let list, nil, is_nil, cons, is_cons, head, tail =
    Z3.mk_list_sort ctx (Z3.mk_string_symbol ctx "list") i
  in
  print_sort list ;
  let l1 = Z3.mk_app ctx nil [||] in
  print_ast l1 ;
  print_ast (Z3.mk_app ctx is_nil [|l1|]) ;
  let l2 = Z3.mk_app ctx cons [|Z3.mk_int ctx 4 i; l1|] in
  print_ast l2 ;
  print_ast (Z3.mk_app ctx is_cons [|l2|]) ;
  print_ast (Z3.mk_app ctx head [|l2|]) ;
  print_ast (Z3.mk_app ctx tail [|l2|]) ;
  ()

(* datatypes *)

(* Analogous to:
 * type list = Nil | Cons of {data: int; next: list} *)
let () =
  printf "@\n=== datatypes: list ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let int_sort = Z3.mk_int_sort ctx in
  let sym name = Z3.mk_string_symbol ctx name in
  let list_sort =
    Z3.mk_datatype ctx (fun list_sort ->
        ( sym "list"
        , [| { constructor_desc= sym "nil"
             ; recognizer_desc= sym "is_nil"
             ; accessor_descs= [||] }
           ; { constructor_desc= sym "cons"
             ; recognizer_desc= sym "is_cons"
             ; accessor_descs=
                 [|(sym "data", int_sort); (sym "next", list_sort)|] } |] ) )
  in
  let [| {constructor= mk_nil; recognizer= is_nil; accessors= [||]}
       ; { constructor= mk_cons
         ; recognizer= is_cons
         ; accessors= [|get_data; get_next|] } |] =
    datatype_constructors list_sort
  in
  print_sort list_sort ;
  let l0 = Z3.mk_app ctx mk_nil [||] in
  print_ast l0 ;
  print_ast (Z3.mk_app ctx is_nil [|l0|]) ;
  print_ast (Z3.mk_app ctx is_cons [|l0|]) ;
  let l1 = Z3.mk_app ctx mk_cons [|Z3.mk_int ctx 10 int_sort; l0|] in
  print_ast l1 ;
  print_ast (Z3.mk_app ctx is_nil [|l0|]) ;
  print_ast (Z3.mk_app ctx is_cons [|l0|]) ;
  print_ast (Z3.mk_app ctx get_data [|l1|]) ;
  print_ast (Z3.mk_app ctx get_next [|l1|]) ;
  print_ast
    (Z3.datatype_update_field ctx get_data l1 (Z3.mk_int ctx 13 int_sort)) ;
  ()

(* Analogous to:
 * type tree = Leaf of {data: int} | Node of {children: forest}
 * and forest = Nil | Cons of {hd: tree; tl: forest} *)
let () =
  let ctx = Z3.mk_context [] in
  let int_sort = Z3.mk_int_sort ctx in
  let sym name = Z3.mk_string_symbol ctx name in
  let [|tree_sort; forest_sort|] =
    Z3.mk_datatypes ctx
      [| (fun [|_tree_sort; forest_sort|] ->
           ( sym "tree"
           , [| { constructor_desc= sym "leaf"
                ; recognizer_desc= sym "is_leaf"
                ; accessor_descs= [|(sym "data", int_sort)|] }
              ; { constructor_desc= sym "node"
                ; recognizer_desc= sym "is_node"
                ; accessor_descs= [|(sym "children", forest_sort)|] } |] )
           )
       ; (fun [|tree_sort; forest_sort|] ->
           ( sym "forest"
           , [| { constructor_desc= sym "nil"
                ; recognizer_desc= sym "is_nil"
                ; accessor_descs= [||] }
              ; { constructor_desc= sym "cons"
                ; recognizer_desc= sym "is_cons"
                ; accessor_descs=
                    [|(sym "hd", tree_sort); (sym "tl", forest_sort)|] }
             |] ) ) |]
  in
  let [| {constructor= leaf; recognizer= is_leaf; accessors= [|data|]}
       ; {constructor= node; recognizer= is_node; accessors= [|children|]}
      |] =
    datatype_constructors tree_sort
  in
  let [| {constructor= nil; recognizer= is_nil; accessors= [||]}
       ; {constructor= cons; recognizer= is_cons; accessors= [|hd; tl|]}
      |] =
    datatype_constructors forest_sort
  in
  let leaf data =
    Z3.mk_app ctx leaf [|Z3.mk_int ctx data (Z3.mk_int_sort ctx)|]
  in
  let is_leaf t = Z3.mk_app ctx is_leaf [|t|] in
  let data t = Z3.mk_app ctx data [|t|] in
  let node children = Z3.mk_app ctx node [|children|] in
  let is_node t = Z3.mk_app ctx is_node [|t|] in
  let children t = Z3.mk_app ctx children [|t|] in
  let nil = Z3.mk_app ctx nil [||] in
  let is_nil f = Z3.mk_app ctx is_nil [|f|] in
  let cons hd tl = Z3.mk_app ctx cons [|hd; tl|] in
  let is_cons f = Z3.mk_app ctx is_cons [|f|] in
  let hd f = Z3.mk_app ctx hd [|f|] in
  let tl f = Z3.mk_app ctx tl [|f|] in
  print_sort tree_sort ;
  print_sort forest_sort ;
  let print_tree t =
    print_ast t ;
    if is_true ctx (is_leaf t) then print_ast (data t) ;
    if is_true ctx (is_node t) then print_ast (children t)
  in
  let print_forest f =
    print_ast f ;
    if is_true ctx (is_nil f) then print_ast nil ;
    if is_true ctx (is_cons f) then (
      print_ast (hd f) ;
      print_ast (tl f) )
  in
  let t0 = leaf 0 in
  print_tree t0 ;
  let t12 = node (cons (leaf 1) (cons (leaf 2) nil)) in
  print_tree t12 ;
  let t123 = node (cons t12 (cons (leaf 3) nil)) in
  print_tree t123 ;
  let t1212 = node (cons t12 (cons t12 nil)) in
  print_tree t1212 ;
  let t412 = node (cons (leaf 4) (cons t12 nil)) in
  print_tree t412 ;
  let f1 = cons t0 nil in
  print_forest f1 ;
  let f2 = cons t12 nil in
  print_forest f2 ;
  let f3 = cons t12 f1 in
  print_forest f3 ;
  ()

(* parametric datatypes *)

(* Adapted from Z3 parametric_datatype.cpp test.
 * Tests polymorphic datatypes with type variables. *)

let () =
  printf "@\n=== parametric datatypes ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let sym name = Z3.mk_string_symbol ctx name in
  (* Define parametric triple datatype with constructor
   * mk-triple(first: alpha, second: beta, third: alpha) *)
  let triple =
    Z3.mk_polymorphic_datatype ctx
      [|sym "alpha"; sym "beta"|]
      (fun [|alpha; beta|] _triple ->
        ( sym "triple"
        , [| { constructor_desc= sym "mk-triple"
             ; recognizer_desc= sym "is-triple"
             ; accessor_descs=
                 [| (sym "first", alpha)
                  ; (sym "second", beta)
                  ; (sym "third", alpha) |] } |] ) )
  in
  (* Now instantiate the datatype with concrete sorts *)
  let int_sort = Z3.mk_int_sort ctx in
  let bool_sort = Z3.mk_bool_sort ctx in
  (* Create (triple Int Bool) *)
  let triple_int_bool = triple [|int_sort; bool_sort|] in
  let [| { constructor= mk_triple_int_bool
         ; recognizer= is_triple_int_bool
         ; accessors= [|first_int_bool; second_int_bool; third_int_bool|] }
      |] =
    datatype_constructors triple_int_bool
  in
  printf "Instantiated triple with Int and Bool@\n" ;
  printf "triple_int_bool: %a@\n" pp_sort triple_int_bool ;
  (* Create a triple value using the constructor *)
  let t =
    Z3.mk_app ctx mk_triple_int_bool
      [|Z3.mk_int ctx 1 int_sort; Z3.mk_true ctx; Z3.mk_int ctx 3 int_sort|]
  in
  printf "Created triple: %a@\n" pp_ast t ;
  (* Check that recognizer accepts triple *)
  printf "Recognizer accepts triple: %a@\n" pp_ast
    (Z3.simplify ctx (Z3.mk_app ctx is_triple_int_bool [|t|])) ;
  (* Create (first t) - should be Int *)
  let first_t = Z3.mk_app ctx first_int_bool [|t|] in
  (* Create (third t) - should also be Int *)
  let third_t = Z3.mk_app ctx third_int_bool [|t|] in
  (* Create the equality (= (first t) (third t)) *)
  let eq = Z3.mk_eq ctx first_t third_t in
  printf "Created term: %a@\n" pp_ast eq ;
  (* Create (second t) - should be Bool *)
  let second_t = Z3.mk_app ctx second_int_bool [|t|] in
  (* Check that first_t and third_t have the same sort (Int) *)
  let first_t_sort = Z3.get_sort ctx first_t in
  let second_t_sort = Z3.get_sort ctx second_t in
  let third_t_sort = Z3.get_sort ctx third_t in
  printf "Sort of (first t): %a@\n" pp_sort first_t_sort ;
  printf "Sort of (second t): %a@\n" pp_sort second_t_sort ;
  printf "Sort of (third t): %a@\n" pp_sort third_t_sort ;
  (* first and third should be Int, second should be Bool *)
  assert (Z3.is_eq_sort ctx first_t_sort int_sort) ;
  assert (Z3.is_eq_sort ctx second_t_sort bool_sort) ;
  assert (Z3.is_eq_sort ctx third_t_sort int_sort) ;
  (* Test second instantiation (triple Bool Int) to verify independence *)
  let triple_bool_int = triple [|bool_sort; int_sort|] in
  let [| { constructor= mk_triple_bool_int
         ; accessors= [|first_bool_int; second_bool_int; third_bool_int|]
         ; _ } |] =
    datatype_constructors triple_bool_int
  in
  printf "triple_bool_int: %a@\n" pp_sort triple_bool_int ;
  (* Verify the two instantiations are distinct sorts *)
  assert (not (Z3.is_eq_sort ctx triple_int_bool triple_bool_int)) ;
  printf "triple_int_bool and triple_bool_int are distinct sorts@\n" ;
  (* Create a value of the second instantiation *)
  let t2 =
    Z3.mk_app ctx mk_triple_bool_int
      [|Z3.mk_false ctx; Z3.mk_int ctx 42 int_sort; Z3.mk_true ctx|]
  in
  printf "Created triple_bool_int: %a@\n" pp_ast t2 ;
  (* Verify sorts of accessors for second instantiation *)
  assert (
    Z3.is_eq_sort ctx
      (Z3.get_sort ctx (Z3.mk_app ctx first_bool_int [|t2|]))
      bool_sort ) ;
  assert (
    Z3.is_eq_sort ctx
      (Z3.get_sort ctx (Z3.mk_app ctx second_bool_int [|t2|]))
      int_sort ) ;
  assert (
    Z3.is_eq_sort ctx
      (Z3.get_sort ctx (Z3.mk_app ctx third_bool_int [|t2|]))
      bool_sort ) ;
  printf "Second instantiation accessor sorts verified@\n" ;
  (* Verify that first and third share the same type parameter by checking
     that the constructor enforces matching sorts. The domain sorts of the
     constructor show what types are expected for each argument. *)
  let domain_sorts =
    Array.init
      (Z3.get_domain_size ctx mk_triple_int_bool)
      ~f:(Z3.get_domain ctx mk_triple_int_bool)
  in
  printf "Constructor domain sorts: %a@\n" (Array.pp ", " pp_sort)
    domain_sorts ;
  (* first and third must both be Int (alpha=Int), second must be Bool
     (beta=Bool) *)
  assert (Z3.is_eq_sort ctx domain_sorts.(0) int_sort) ;
  assert (Z3.is_eq_sort ctx domain_sorts.(1) bool_sort) ;
  assert (Z3.is_eq_sort ctx domain_sorts.(2) int_sort) ;
  assert (Z3.is_eq_sort ctx domain_sorts.(0) domain_sorts.(2)) ;
  printf "Constructor enforces first and third have same type@\n" ;
  printf "parametric datatypes test passed!@\n" ;
  ()
