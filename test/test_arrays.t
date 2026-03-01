Test Z3 array APIs

  $ ./test_arrays.exe
  
  === arrays ===
  
  (Array Int Int) (Array Int Int) (Array Int Int)
  ((as const (Array Int Int)) 10)
    (Array Int Int) (Array Int Int) (Array Int Int)
    true true 2 false false true
    (declare-fun const (Int) (Array Int Int)): const_array
    (declare-fun const (Sort Array) (Int) Array) (10)
    
  (select ((as const (Array Int Int)) 10) 2)
    Int Int Int
    true true 3 false false true
    (declare-fun select ((Array Int Int) Int) Int): select
    (declare-fun select () (Array Int) Int)
    (((as const (Array Int Int)) 10), 2)
    
  (select ((as const (Array Int Int)) 10) 2)
    Int Int Int
    true true 3 false false true
    (declare-fun select ((Array Int Int) Int) Int): select
    (declare-fun select () (Array Int) Int)
    (((as const (Array Int Int)) 10), 2)
    
  (store ((as const (Array Int Int)) 10) 2 5)
    (Array Int Int) (Array Int Int) (Array Int Int)
    true true 3 false false true
    (declare-fun store ((Array Int Int) Int Int) (Array Int Int)): store
    (declare-fun store () (Array Int Int) Array)
    (((as const (Array Int Int)) 10), 2, 5)
    
  ((_ map f!0) ((as const (Array Int Int)) 10))
    (Array Int Int) (Array Int Int) (Array Int Int)
    true true 3 false false true
    (declare-fun map ((Array Int Int)) (Array Int Int)): array_map
    (declare-fun map (Func_decl f!0) (Array) Array)
    (((as const (Array Int Int)) 10))
    
  (default ((as const (Array Int Int)) 10))
    Int Int Int
    true true 3 false false true
    (declare-fun default ((Array Int Int)) Int): array_default
    (declare-fun default () (Array) Int) (((as const (Array Int Int)) 10))
    
  (_ as-array g!1)
    (Array Int Int) (Array Int Int) (Array Int Int)
    true true 1 false false true
    (declare-fun as-array () (Array Int Int)): as_array
    (declare-fun as-array (Func_decl g!1) () Array) ()
    as-array: (declare-fun g!1 (Int) Int)
    
  ((_ array-ext 0) ((as const (Array Int Int)) 10) a!2)
    Int Int Int
    true true 3 false false true
    (declare-fun array-ext ((Array Int Int) (Array Int Int)) Int): array_ext
    (declare-fun array-ext (Int 0) (Array Array) Int)
    (((as const (Array Int Int)) 10), a!2)
    
  
  === multi-dimensional arrays ===
  
  (Array Int Int Int) (Array Int Int Int) (Array Int Int Int)
  a!0
    (Array Int Int Int) (Array Int Int Int) (Array Int Int Int)
    true true 1 false false true
    (declare-fun a!0 () (Array Int Int Int)): uninterpreted
    (declare-fun a!0 () () Array) ()
    
  (select a!0 2 1)
    Int Int Int
    true true 2 false false true
    (declare-fun select ((Array Int Int Int) Int Int) Int): select
    (declare-fun select () (Array Int Int) Int) (a!0, 2, 1)
    
  (store a!0 2 1 5)
    (Array Int Int Int) (Array Int Int Int) (Array Int Int Int)
    true true 2 false false true
    (declare-fun store ((Array Int Int Int) Int Int Int) (Array Int Int Int)):
    store (declare-fun store () (Array Int Int Int) Array) (a!0, 2, 1, 5)
    
  
