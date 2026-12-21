Test finite_set

  $ ./test_finite_set.exe
  
  === finite set sorts ===
  
  (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
  true
  false
  Int Int Int
  
  === finite set operations ===
  
  (as set.empty (FiniteSet Int))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 1 false false true
    (declare-fun set.empty () (FiniteSet Int)): finite_set_empty
    (declare-fun set.empty (Sort FiniteSet) () FiniteSet) ()
    
  (set.singleton 5)
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 2 false false true
    (declare-fun set.singleton (Int) (FiniteSet Int)): finite_set_singleton
    (declare-fun set.singleton () (Int) FiniteSet) (5)
    
  (set.singleton 7)
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 2 false false true
    (declare-fun set.singleton (Int) (FiniteSet Int)): finite_set_singleton
    (declare-fun set.singleton () (Int) FiniteSet) (7)
    
  (set.union (set.singleton 5) (set.singleton 7))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 3 false false true
    (declare-fun set.union ((FiniteSet Int) (FiniteSet Int)) (FiniteSet Int)):
    finite_set_union (declare-fun set.union () (FiniteSet FiniteSet) FiniteSet)
    ((set.singleton 5), (set.singleton 7))
    
  (set.intersect (set.singleton 5) (set.singleton 7))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 3 false false true
    (declare-fun set.intersect ((FiniteSet Int) (FiniteSet Int)) (FiniteSet Int)):
    finite_set_intersect
    (declare-fun set.intersect () (FiniteSet FiniteSet) FiniteSet)
    ((set.singleton 5), (set.singleton 7))
    
  (set.difference (set.singleton 5) (set.singleton 7))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 3 false false true
    (declare-fun set.difference ((FiniteSet Int) (FiniteSet Int)) (FiniteSet Int)):
    finite_set_difference
    (declare-fun set.difference () (FiniteSet FiniteSet) FiniteSet)
    ((set.singleton 5), (set.singleton 7))
    
  (set.range 0 10)
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 2 false false true
    (declare-fun set.range (Int Int) (FiniteSet Int)): finite_set_range
    (declare-fun set.range () (Int Int) FiniteSet) (0, 10)
    
  
  === finite set predicates ===
  
  (set.in 5 (set.singleton 5))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun set.in (Int (FiniteSet Int)) Bool): finite_set_in
    (declare-fun set.in () (Int FiniteSet) Bool) (5, (set.singleton 5))
    
  (set.in 5 (as set.empty (FiniteSet Int)))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun set.in (Int (FiniteSet Int)) Bool): finite_set_in
    (declare-fun set.in () (Int FiniteSet) Bool)
    (5, (as set.empty (FiniteSet Int)))
    
  (set.size (set.singleton 5))
    Int Int Int
    true true 3 false false true
    (declare-fun set.size ((FiniteSet Int)) Int): finite_set_size
    (declare-fun set.size () (FiniteSet) Int) ((set.singleton 5))
    
  (set.size (as set.empty (FiniteSet Int)))
    Int Int Int
    true true 2 false false true
    (declare-fun set.size ((FiniteSet Int)) Int): finite_set_size
    (declare-fun set.size () (FiniteSet) Int) ((as set.empty (FiniteSet Int)))
    
  (set.subset (as set.empty (FiniteSet Int)) (set.singleton 5))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun set.subset ((FiniteSet Int) (FiniteSet Int)) Bool):
    finite_set_subset (declare-fun set.subset () (FiniteSet FiniteSet) Bool)
    ((as set.empty (FiniteSet Int)), (set.singleton 5))
    
  (set.subset (set.singleton 5) (as set.empty (FiniteSet Int)))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun set.subset ((FiniteSet Int) (FiniteSet Int)) Bool):
    finite_set_subset (declare-fun set.subset () (FiniteSet FiniteSet) Bool)
    ((set.singleton 5), (as set.empty (FiniteSet Int)))
    
  
  === finite set map and filter ===
  
  (set.map ((as const (Array Int Int)) 42) (set.range 0 10))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 3 false false true
    (declare-fun set.map ((Array Int Int) (FiniteSet Int)) (FiniteSet Int)):
    finite_set_map (declare-fun set.map () (Array FiniteSet) FiniteSet)
    (((as const (Array Int Int)) 42), (set.range 0 10))
    
  (set.filter ((as const (Array Int Bool)) true) (set.range 0 10))
    (FiniteSet Int) (FiniteSet Int) Unknown: (FiniteSet Int)
    true true 3 false false true
    (declare-fun set.filter ((Array Int Bool) (FiniteSet Int)) (FiniteSet Int)):
    finite_set_filter (declare-fun set.filter () (Array FiniteSet) FiniteSet)
    (((as const (Array Int Bool)) true), (set.range 0 10))
    
  
