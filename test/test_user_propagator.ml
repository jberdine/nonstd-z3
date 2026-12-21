(* user propagator *)

open Util

(* Simple test of solver_propagate_register with Boolean variables. This
   test doesn't use quantifiers, so fresh is not called and
   solver_propagate_register works in the main solver context. *)
let () =
  printf "@\n=== user_propagator (simple) ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let slv = Z3.mk_solver ctx in
  let push _ctx _slv () = printf "push@." in
  let pop _ctx _slv () n = printf "pop: %d@." n in
  let fresh _ctx () ~new_context:_ = printf "fresh@." in
  let fixed _ctx _slv () ~expr ~value =
    printf "fixed: %a := %a@." pp_ast expr pp_ast value
  in
  let final _ctx _slv () = printf "final@." in
  Z3.solver_propagate_init ~push ~pop ~fresh ~fixed ~final ctx slv () ;
  (* Create Boolean variables and assert a simple constraint *)
  let p = Z3.mk_fresh_const ctx "p" (Z3.mk_bool_sort ctx) in
  let q = Z3.mk_fresh_const ctx "q" (Z3.mk_bool_sort ctx) in
  Z3.solver_assert ctx slv (Z3.mk_or ctx [|p; q|]) ;
  Z3.solver_assert ctx slv (Z3.mk_not ctx p) ;
  (* Register after assertions so expressions are internalized. *)
  printf "registering p and q@." ;
  Z3.solver_propagate_register ctx slv p ;
  Z3.solver_propagate_register ctx slv q ;
  let result = Z3.solver_check ctx slv in
  printf "result: %a@." pp_lbool result

(* Adapted from
   https://microsoft.github.io/z3guide/programming/Example%20Programs/User%20Propagator/ *)

(* Union-Find data structure *)
module UF : sig
  type t

  val empty : t
  val union : t -> Z3.ast -> Z3.ast -> t
  val find : t -> Z3.ast -> Z3.ast option
end = struct
  (* Simple implementation with inefficient map-based representation and
     without path compression or other optimizations *)

  module M = Map.Make (struct
    type t = Z3.ast

    let compare = compare
  end)

  type t = {parent: Z3.ast M.t; rank: int M.t}

  let empty = {parent= M.empty; rank= M.empty}
  let add uf x = {parent= M.add x x uf.parent; rank= M.add x 0 uf.rank}

  let rec find uf x =
    match M.find_opt x uf.parent with
    | Some y when x <> y -> find uf y
    | r -> r

  let find_or_add uf x =
    match find uf x with None -> (x, add uf x) | Some x' -> (x', uf)

  let union uf x y =
    let x', uf = find_or_add uf x in
    let y', uf = find_or_add uf y in
    if x' = y' then uf
    else
      let rx = M.find x' uf.rank in
      let ry = M.find y' uf.rank in
      if rx > ry then {uf with parent= M.add y' x' uf.parent}
      else if rx < ry then {uf with parent= M.add x' y' uf.parent}
      else {rank= M.add x' (rx + 1) uf.rank; parent= M.add y' x' uf.parent}
end

(* Reflexive and Transitive (Closed) relation *)
module RTC : sig
  type 'a t

  val create : 'a array -> ('a * 'a) array -> 'a t
  val mem : 'a t -> 'a -> 'a -> bool

  val pp :
    (Format.formatter -> 'a -> unit) -> Format.formatter -> 'a t -> unit
end = struct
  (* Simple implementation with inefficient explicit representation *)

  type 'a t = ('a, 'a list) Hashtbl.t

  let create elts rel =
    let step = Hashtbl.create (Array.length elts) in
    Array.iter rel ~f:(fun (k, v) -> Hashtbl.add step k v) ;
    let tbl = Hashtbl.create (Array.length elts) in
    Array.iter elts ~f:(fun k -> Hashtbl.add tbl k [k]) ;
    let change = ref true in
    while !change do
      change := false ;
      Hashtbl.map_inplace tbl ~f:(fun vs ->
          List.fold vs vs ~f:(fun v vs ->
              List.fold (Hashtbl.find_all step v) vs ~f:(fun w vs ->
                  if List.mem w vs then vs
                  else (
                    change := true ;
                    w :: vs ) ) ) )
    done ;
    tbl

  let mem rtc x y =
    match Hashtbl.find_opt rtc x with
    | Some cls -> List.mem y cls
    | None -> false

  let pp pp_elt ppf rtc =
    Format.fprintf ppf "@[%a@]"
      (List.pp ";@\n" (fun ppf (k, vs) ->
           Format.fprintf ppf "@[%a: [@[%a@]]@]" pp_elt k
             (List.pp ",@ " pp_elt) vs ) )
      (Hashtbl.to_list rtc)
end

let test () =
  printf "@\n=== user propagator ===@\n@\n" ;
  let example =
    {|
(declare-datatypes () ((Sort
(|SortExp| )
(|SortInt| )
(|SortKItem| )
(|SortKLabel| )
(|SortK| )
)))

;(declare-fun <=Sort (Sort Sort) Bool)
;(declare-fun <=SortSyntax (Sort Sort) Bool)

(declare-const |FreshVarSort_6_8_6_36_#KRewrite| Sort)
(declare-const |VarA| Sort)
(declare-const |VarB| Sort)
(declare-const |VarC| Sort)

(declare-datatypes() ((SolutionVariables (SolVars (|Sol_VarA| Sort) (|Sol_VarB| Sort) (|Sol_VarC| Sort) ))))
(declare-datatypes() ((Solution (Sol (vars SolutionVariables) (|Sol_FreshVarSort_6_8_6_36_#KRewrite| Sort) ))))

(define-fun theSolution () Solution (Sol (SolVars |VarA| |VarB| |VarC| ) |FreshVarSort_6_8_6_36_#KRewrite| ))
(define-fun lt ((s1 Solution) (s2 Solution)) Bool (and true (<=SortSyntax (|Sol_VarA| (vars s1)) (|Sol_VarA| (vars s2))) (<=SortSyntax (|Sol_VarB| (vars s1)) (|Sol_VarB| (vars s2))) (<=SortSyntax (|Sol_VarC| (vars s1)) (|Sol_VarC| (vars s2)))  (distinct (vars s1) (vars s2))))
(assert (and true (distinct (|Sol_FreshVarSort_6_8_6_36_#KRewrite| theSolution) |SortKLabel|) ))
(define-fun |constraint4_SortExp| ((s Solution)) Bool (and true (<=Sort (|Sol_VarA| (vars s)) |SortExp|) ))
(define-fun |constraint6_SortExp| ((s Solution)) Bool (and true (<=Sort (|Sol_VarB| (vars s)) |SortExp|) ))
(define-fun |constraint3_SortExp| ((s Solution)) Bool (and true (<=Sort |SortExp| |SortExp|) (|constraint4_SortExp| s) (|constraint6_SortExp| s) ))
(define-fun |constraint8_SortExp| ((s Solution)) Bool (and true (<=Sort (|Sol_VarC| (vars s)) |SortExp|) ))
(define-fun |constraint2_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| ((s Solution)) Bool (and true (<=Sort |SortExp| (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s)) (|constraint3_SortExp| s) (|constraint8_SortExp| s) ))
(define-fun |constraint12_SortInt| ((s Solution)) Bool (and true (<=Sort (|Sol_VarA| (vars s)) |SortInt|) ))
(define-fun |constraint14_SortInt| ((s Solution)) Bool (and true (<=Sort (|Sol_VarB| (vars s)) |SortInt|) ))
(define-fun |constraint11_SortInt| ((s Solution)) Bool (and true (<=Sort |SortInt| |SortInt|) (|constraint12_SortInt| s) (|constraint14_SortInt| s) ))
(define-fun |constraint16_SortInt| ((s Solution)) Bool (and true (<=Sort (|Sol_VarC| (vars s)) |SortInt|) ))
(define-fun |constraint10_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| ((s Solution)) Bool (and true (<=Sort |SortInt| (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s)) (|constraint11_SortInt| s) (|constraint16_SortInt| s) ))
(define-fun |constraint1_Sort#RuleBody| ((s Solution)) Bool (and true (= (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s) |SortK|) (|constraint2_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| s) (|constraint10_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| s) ))
(define-fun |constraint0_Sort#RuleContent| ((s Solution)) Bool (and true (|constraint1_Sort#RuleBody| s) ))
(define-fun |constraint21_SortExp| ((s Solution)) Bool (and true (<=Sort |SortExp| |SortExp|) (|constraint6_SortExp| s) (|constraint8_SortExp| s) ))
(define-fun |constraint20_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| ((s Solution)) Bool (and true (<=Sort |SortExp| (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s)) (|constraint4_SortExp| s) (|constraint21_SortExp| s) ))
(define-fun |constraint19_Sort#RuleBody| ((s Solution)) Bool (and true (= (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s) |SortK|) (|constraint20_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| s) (|constraint10_(Sol_FreshVarSort_6_8_6_36_#KRewrite s)| s) ))
(define-fun |constraint18_Sort#RuleContent| ((s Solution)) Bool (and true (|constraint19_Sort#RuleBody| s) ))
(define-fun amb0 ((s Solution)) Bool (or (|constraint0_Sort#RuleContent| s) (|constraint18_Sort#RuleContent| s) ))

(assert (amb0 theSolution))
;(assert (not (exists ((s Solution)) (and (lt theSolution s) (amb0 s) (distinct (|Sol_FreshVarSort_6_8_6_36_#KRewrite| s) |SortKLabel|) ))))
(assert (not (exists ((var SolutionVariables) (s Sort)) (and (lt theSolution (Sol var s)) (amb0 (Sol var s)) (distinct s |SortKLabel|) ))))
;(check-sat)
;(get-model)
;(assert (or false (distinct |VarA| |SortInt|) (distinct |VarB| |SortInt|) (distinct |VarC| |SortInt|) ))
;(check-sat)
|}
  in
  let ctx = Z3.mk_context [] in
  let bool = Z3.mk_bool_sort ctx in
  let sort =
    Z3.mk_datatype_sort ctx (Z3.mk_string_symbol ctx "Sort") [||]
  in
  let leSort_name = Z3.mk_string_symbol ctx "<=Sort" in
  let leSort =
    Z3.solver_propagate_declare ctx leSort_name [|sort; sort|] bool
  in
  let leSortSyntax_name = Z3.mk_string_symbol ctx "<=SortSyntax" in
  let leSortSyntax =
    Z3.solver_propagate_declare ctx leSortSyntax_name [|sort; sort|] bool
  in
  let names, decls =
    Array.split [|(leSort_name, leSort); (leSortSyntax_name, leSortSyntax)|]
  in
  let fmls = Z3.parse_smtlib2_string ctx example [||] [||] names decls in
  let constructors =
    Array.init (Z3.get_datatype_sort_num_constructors ctx sort) ~f:(fun i ->
        Z3.mk_app ctx (Z3.get_datatype_sort_constructor ctx sort i) [||] )
  in
  let [|sortExp; sortInt; sortKItem; _sortKLabel; sortK|] = constructors in
  let leSortTable =
    [|(sortKItem, sortK); (sortExp, sortKItem); (sortInt, sortExp)|]
  in
  let rtc_leSort = RTC.create constructors leSortTable in
  printf "@[%a@]@\n@\n" (RTC.pp pp_ast) rtc_leSort ;
  let rtc_leSortSyntax = RTC.create constructors leSortTable in
  printf "@[%a@]@\n@\n" (RTC.pp pp_ast) rtc_leSortSyntax ;
  let open struct
    type assignment = Z3.ast * Z3.ast

    type t =
      { mutable uf: UF.t
      ; mutable fixed_le: assignment list
      ; mutable fixed_le_syntax: assignment list
      ; mutable trail: (UF.t * assignment list * assignment list) list
      ; mutable first: bool }

    let create () =
      { uf= UF.empty
      ; fixed_le= []
      ; fixed_le_syntax= []
      ; trail= []
      ; first= true }

    let state = create ()

    let push _ctx _slv t =
      printf "push:@." ;
      t.trail <- (t.uf, t.fixed_le, t.fixed_le_syntax) :: t.trail

    let pop _ctx _slv t n =
      printf "pop: %i@." n ;
      let (uf, fixed_le, fixed_le_syntax), trail =
        List.hd_tl (List.drop (n - 1) t.trail)
      in
      t.uf <- uf ;
      t.fixed_le <- fixed_le ;
      t.fixed_le_syntax <- fixed_le_syntax ;
      t.trail <- trail

    let fresh _ctx _t ~new_context:_ =
      printf "fresh:@." ;
      create ()

    let args ctx fab =
      (* The created callback is called (only) when the solver creates an
         application of a registered function declaration, and we only
         register leSort and leSortSyntax, so exp must be a binary
         application. *)
      assert (Z3.is_app ctx fab) ;
      let app = Z3.to_app ctx fab in
      assert (Z3.get_app_num_args ctx app = 2) ;
      let a = Z3.get_app_arg ctx app 0 in
      let b = Z3.get_app_arg ctx app 1 in
      (a, b)

    let created ctx slv t fab =
      (* The fresh callback creates new solving contexts that don't inherit
         registrations from the main solver. So we must register here using
         solver_propagate_register_cb, which operates on the freshly created
         context. *)
      if t.first then (
        t.first <- false ;
        Array.iter constructors ~f:(fun k ->
            printf "register ctor: %s@." (Z3.ast_to_string ctx k) ;
            Z3.solver_propagate_register_cb ctx slv k ) ) ;
      printf "created: %s@." (Z3.ast_to_string ctx fab) ;
      let a, b = args ctx fab in
      (* Register the expression and its arguments so that the fixed and eq
         callbacks will get called if the solver infers assignments or
         equalities involving them. *)
      Z3.solver_propagate_register_cb ctx slv fab ;
      Z3.solver_propagate_register_cb ctx slv a ;
      Z3.solver_propagate_register_cb ctx slv b

    let eq ctx _slv t x y =
      printf "eq: %s = %s@." (Z3.ast_to_string ctx x)
        (Z3.ast_to_string ctx y) ;
      t.uf <- UF.union t.uf x y

    (* Check if assigning f(a,b) = v introduces a conflict with respect to
       the rtc relation. *)
    let check_conflict ctx slv t fab v rtc =
      let no_conflict = false in
      let a, b = args ctx fab in
      (* the value of a term is the constructor in its class, if any, which
         need not be the representative *)
      let root x = Option.value (UF.find t.uf x) ~default:x in
      let value x =
        List.find_opt
          (fun k -> root k = root x)
          (Array.to_list constructors)
      in
      match (value a, value b) with
      | Some va, Some vb ->
          let conflict msg =
            printf "Conflict: %s: %s %s %s %s %s %s@\n" msg
              (Z3.ast_to_string ctx fab)
              (Z3.ast_to_string ctx v) (Z3.ast_to_string ctx a)
              (Z3.ast_to_string ctx va) (Z3.ast_to_string ctx b)
              (Z3.ast_to_string ctx vb) ;
            Z3.solver_propagate_consequence ctx slv [|fab|] [|a; b|]
              [|va; vb|] (Z3.mk_false ctx)
          in
          if is_true ctx v then
            if RTC.mem rtc va vb then no_conflict
            else conflict "asserted relation should be included in TC"
          else if is_false ctx v then
            if RTC.mem rtc va vb then
              conflict
                "asserted negated relation should not be included in TC"
            else no_conflict
          else
            failwith
              (asprintf "Unrecognized value %s" (Z3.ast_to_string ctx v))
      | _ -> no_conflict

    let fixed ctx slv t ~expr:x ~value:v =
      printf "fixed: %s := %s@." (Z3.ast_to_string ctx x)
        (Z3.ast_to_string ctx v) ;
      let x_decl = Z3.get_app_decl ctx (Z3.to_app ctx x) in
      if
        Z3.is_eq_func_decl ctx x_decl leSort
        && not (check_conflict ctx slv t x v rtc_leSort)
      then t.fixed_le <- (x, v) :: t.fixed_le
      else if
        Z3.is_eq_func_decl ctx x_decl leSortSyntax
        && not (check_conflict ctx slv t x v rtc_leSortSyntax)
      then t.fixed_le_syntax <- (x, v) :: t.fixed_le_syntax

    let final ctx slv t =
      printf "final:@." ;
      let check_rtc ctx slv t asserted rtc =
        List.exists asserted ~f:(fun (f, v) ->
            check_conflict ctx slv t f v rtc )
      in
      ( check_rtc ctx slv t t.fixed_le rtc_leSort
      || check_rtc ctx slv t t.fixed_le_syntax rtc_leSortSyntax )
      |> ignore

    let diseq ctx _slv _t x y =
      printf "diseq: %s != %s@." (Z3.ast_to_string ctx x)
        (Z3.ast_to_string ctx y)

    let decide ctx _slv _t x i b =
      printf "decide: t = %s, idx = %i, phase = %b@."
        (Z3.ast_to_string ctx x) i b

    let on_binding ctx _slv _t q inst =
      printf "on_binding:@\nq = %s@\ninst = %s@." (Z3.ast_to_string ctx q)
        (Z3.ast_to_string ctx inst) ;
      true
  end in
  let slv = Z3.mk_solver ctx in
  Z3.solver_propagate_init ~push ~pop ~fresh ~fixed ~final ~eq ~diseq
    ~created ~decide ~on_binding ctx slv state ;
  Array.iter leSortTable ~f:(fun (a, b) ->
      printf "assert: %s <=Sort %s@\n" (Z3.ast_to_string ctx a)
        (Z3.ast_to_string ctx b) ;
      Z3.solver_assert ctx slv (Z3.mk_app ctx leSort [|a; b|]) ;
      printf "assert: %s <=SortSyntax %s@\n" (Z3.ast_to_string ctx a)
        (Z3.ast_to_string ctx b) ;
      Z3.solver_assert ctx slv (Z3.mk_app ctx leSortSyntax [|a; b|]) ) ;
  Array.iter ~f:(Z3.solver_assert ctx slv) (ast_vector_to_array ctx fmls) ;
  let is_sat = Z3.solver_check ctx slv in
  printf "%a@." pp_lbool is_sat

(* [TODO] Add another user propagator example that causes on_binding
   callback to be called. Also call Z3.solver_next_split in the decide
   callback. *)

let () = test ()
