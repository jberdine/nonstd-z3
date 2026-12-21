Test Z3 logic APIs (relations, pseudo-boolean, quantifiers, simplifier, modifiers)

  $ ./test_logic.exe
  
  === symbols ===
  
  42
  42
  
  === uninterpreted constants and applications ===
  
  free free free
  free
    false
    sort: free
  (declare-fun k () free): uninterpreted (declare-fun k () () free)
  (declare-fun k () free)
    false
    (declare-fun k () free): uninterpreted (declare-fun k () () free)
    
  k
    free free free
    true true 1 false false true
    (declare-fun k () free): uninterpreted (declare-fun k () () free) ()
    
  k
    free free free
    true true 1 false false true
    (declare-fun k () free): uninterpreted (declare-fun k () () free) ()
    
  !0
    free free free
    true true 1 false false true
    (declare-fun !0 () free): uninterpreted (declare-fun !0 () () free) ()
    
  (declare-fun f (free) free): uninterpreted (declare-fun f () (free) free)
  (declare-fun f!1 (free) free): uninterpreted (declare-fun f!1 () (free) free)
  (f k)
    free free free
    true true 2 false false true
    (declare-fun f (free) free): uninterpreted (declare-fun f () (free) free)
    (k)
    
  (declare-fun g (free free) free): uninterpreted
  (declare-fun g () (free free) free)
  (declare-fun f!2 (free free) free): uninterpreted
  (declare-fun f!2 () (free free) free)
  (g k (f k))
    free free free
    true true 3 false false true
    (declare-fun g (free free) free): uninterpreted
    (declare-fun g () (free free) free) (k, (f k))
    
  (declare-fun h (free) free): recursive (declare-fun h (Int 0) (free) free)
  (declare-fun h (free) free): recursive (declare-fun h (Int 0) (free) free)
  2147483790
  true
  5 5
  3047315166 3047315166
  false
  2147483793 2147483794
  #7 := (f k)
  #8 := (g k #7)
  #13 := (g #8 #8)
  #14 := (g #13 #13)
  (g #14 #14)
  
  (let ((a!1 (g (g (g k (f k)) (g k (f k))) (g (g k (f k)) (g k (f k))))))
    (g a!1 a!1))
  (g (g (g (g k (f k)) (g k (f k))) (g (g k (f k)) (g k (f k))))
     (g (g (g k (f k)) (g k (f k))) (g (g k (f k)) (g k (f k)))))
  
  === parametric sorts ===
  
  s s Type_var
  
  === booleans ===
  
  Bool Bool Bool
  true
    Bool Bool Bool
    true true 1 false false true
    (declare-fun true () Bool): true (declare-fun true () () Bool) ()
    
  false
    Bool Bool Bool
    true true 1 false false true
    (declare-fun false () Bool): false (declare-fun false () () Bool) ()
    
  (= true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun = (Bool Bool) Bool): eq (declare-fun = () (Bool Bool) Bool)
    (true, false)
    
  (distinct true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun distinct (Bool Bool) Bool): distinct
    (declare-fun distinct () (Bool Bool) Bool) (true, false)
    
  (not true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun not (Bool) Bool): not (declare-fun not () (Bool) Bool) (true)
    
  (ite true true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun ite (Bool Bool Bool) Bool): ite
    (declare-fun if () (Bool Bool Bool) Bool) (true, true, false)
    
  (= true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun = (Bool Bool) Bool): eq (declare-fun = () (Bool Bool) Bool)
    (true, false)
    
  (=> true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun => (Bool Bool) Bool): implies
    (declare-fun => () (Bool Bool) Bool) (true, false)
    
  (xor true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun xor (Bool Bool) Bool): xor
    (declare-fun xor () (Bool Bool) Bool) (true, false)
    
  (and true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun and (Bool Bool) Bool): and
    (declare-fun and () (Bool Bool) Bool) (true, false)
    
  (or true false)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun or (Bool Bool) Bool): or (declare-fun or () (Bool Bool) Bool)
    (true, false)
    
  
  === pseudo-boolean relations ===
  
  ((_ at-most 1) false true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun at-most (Bool Bool) Bool): pb_at_most
    (declare-fun at-most (Int 1) (Bool Bool) Bool) (false, true)
    
  ((_ at-least 1) false true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun at-least (Bool Bool) Bool): pb_at_least
    (declare-fun at-least (Int 1) (Bool Bool) Bool) (false, true)
    
  ((_ pble 1 1 0) false true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun pble (Bool Bool) Bool): pb_le
    (declare-fun pble (Int 1 Int 1 Int 0) (Bool Bool) Bool) (false, true)
    
  ((_ pbge 1 1 0) false true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun pbge (Bool Bool) Bool): pb_ge
    (declare-fun pbge (Int 1 Int 1 Int 0) (Bool Bool) Bool) (false, true)
    
  ((_ pbeq 1 1 0) false true)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun pbeq (Bool Bool) Bool): pb_eq
    (declare-fun pbeq (Int 1 Int 1 Int 0) (Bool Bool) Bool) (false, true)
    
  
  === special relations ===
  
  (declare-fun linear-order (Int Int) Bool): special_relation_lo
  (declare-fun linear-order (Int 0) (Int Int) Bool)
  (declare-fun partial-order (Int Int) Bool): special_relation_po
  (declare-fun partial-order (Int 1) (Int Int) Bool)
  (declare-fun piecewise-linear-order (Int Int) Bool): special_relation_plo
  (declare-fun piecewise-linear-order (Int 2) (Int Int) Bool)
  (declare-fun tree-order (Int Int) Bool): special_relation_to
  (declare-fun tree-order (Int 3) (Int Int) Bool)
  (declare-fun transitive-closure (Int Int) Bool): special_relation_tc
  (declare-fun transitive-closure (Func_decl linear-order) (Int Int) Bool)
  
  === quantifiers ===
  
  (:var 0)
    Int Int Int
    true false 1 false false false
    var 0
    
  ((f!0 (:var 0)))
  (forall ((x!1 Int)) (! (> x!1 0) :pattern ((f!0 x!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    0 Int (> (:var 0) 0)
    
  (exists ((x!1 Int)) (! (> x!1 0) :pattern ((f!0 x!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    true false false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    0 Int (> (:var 0) 0)
    
  (forall ((x!1 Int)) (! (> x!1 0) :pattern ((f!0 x!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    0 Int (> (:var 0) 0)
    
  (exists ((x!1 Int)) (! (> x!1 0) :pattern ((f!0 x!1)) :weight 0 :skolemid k!2))
    Bool Bool Bool
    true false 3 false false false
    true false false 0 2 1
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    0 Int (> (:var 0) 0)
    
  (forall ((x!1 Int)) (! (> x!1 0) :no-pattern (f!0 x!1) :weight 0 :skolemid k!2))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 2 1
    
    (f!0 (:var 0))
    0 Int (> (:var 0) 0)
    
  (lambda ((x!1 Int)) (> x!1 0))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true false 3 false false false
    false false true 1 <null> <null>
    
    
    0 Int (> (:var 0) 0)
    
  v!1
  (forall ((v!1 Int)) (! (> v!1 0) :pattern ((f!0 v!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    v!1 Int (> (:var 0) 0)
    
  (exists ((v!1 Int)) (! (> v!1 0) :pattern ((f!0 v!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    true false false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    v!1 Int (> (:var 0) 0)
    
  (forall ((v!1 Int)) (! (> v!1 0) :pattern ((f!0 v!1)) :weight 0))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 <null> <null>
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    v!1 Int (> (:var 0) 0)
    
  (exists ((v!1 Int)) (! (> v!1 0) :pattern ((f!0 v!1)) :weight 0 :skolemid k!2))
    Bool Bool Bool
    true false 3 false false false
    true false false 0 2 1
    ((f!0 (:var 0))) ((f!0 (:var 0))) (f!0 (:var 0))
    
    
    v!1 Int (> (:var 0) 0)
    
  (forall ((v!1 Int)) (! (> v!1 0) :no-pattern (f!0 v!1) :weight 0 :skolemid k!2))
    Bool Bool Bool
    true false 3 false false false
    false true false 0 2 1
    
    (f!0 (:var 0))
    v!1 Int (> (:var 0) 0)
    
  (lambda ((v!1 Int)) (> v!1 0))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true false 3 false false false
    false false true 1 <null> <null>
    
    
    v!1 Int (> (:var 0) 0)
    
  
  === quantifier elimination ===
  
  (exists ((v!0 Int)) (! (and (= u!1 v!0) (= v!0 10)) :weight 0))
    Bool Bool Bool
    true false 4 false false false
    true false false 0 <null> <null>
    
    
    v!0 Int (and (= u!1 (:var 0)) (= (:var 0) 10))
    
  (and (= u!1 v!0) (= v!0 10))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun and (Bool Bool) Bool): and
    (declare-fun and () (Bool Bool) Bool) ((= u!1 v!0), (= v!0 10))
    
  (= u!1 10)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun = (Int Int) Bool): eq (declare-fun = () (Int Int) Bool)
    (u!1, 10)
    
  true
  (= u!1 10)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun = (Int Int) Bool): eq (declare-fun = () (Int Int) Bool)
    (u!1, 10)
    
  (= u!1 10)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun = (Int Int) Bool): eq (declare-fun = () (Int Int) Bool)
    (u!1, 10)
    
  (and (exists ((v!0 Int)) (! (and (= u!1 v!0) (= v!0 10)) :weight 0)))
    Bool Bool Bool
    true false 5 false false true
    (declare-fun and (Bool Bool) Bool): and
    (declare-fun and () (Bool Bool) Bool)
    ((exists ((v!0 Int)) (! (and (= u!1 v!0) (= v!0 10)) :weight 0)))
    
  true
    Bool Bool Bool
    true true 1 false false true
    (declare-fun true () Bool): true (declare-fun true () () Bool) ()
    
  
