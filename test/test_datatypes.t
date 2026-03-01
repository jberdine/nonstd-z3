Test Z3 datatypes (tuples, enums, lists, recursive, parametric)

  $ ./test_datatypes.exe
  
  === tuples ===
  
  pair pair
  pair
    ((declare-fun pair (Int Real) pair): dt_constructor
     (declare-fun pair (Symbol pair) (Int Real) pair)
     ((declare-fun fst (pair) Int): dt_accessor
      (declare-fun fst (Symbol fst Symbol pair) (pair) Int)
      (declare-fun snd (pair) Real): dt_accessor
      (declare-fun snd (Symbol snd Symbol pair) (pair) Real)))
  (pair 4 (/ 2.0 3.0))
    pair pair
    pair
      ((declare-fun pair (Int Real) pair): dt_constructor
       (declare-fun pair (Symbol pair) (Int Real) pair)
       ((declare-fun fst (pair) Int): dt_accessor
        (declare-fun fst (Symbol fst Symbol pair) (pair) Int)
        (declare-fun snd (pair) Real): dt_accessor
        (declare-fun snd (Symbol snd Symbol pair) (pair) Real)))
    true true 2 false false true
    (declare-fun pair (Int Real) pair): dt_constructor
    (declare-fun pair (Symbol pair) (Int Real) pair) (4, (/ 2.0 3.0))
    
  (fst (pair 4 (/ 2.0 3.0)))
    Int Int Int
    true true 3 false false true
    (declare-fun fst (pair) Int): dt_accessor
    (declare-fun fst (Symbol fst Symbol pair) (pair) Int)
    ((pair 4 (/ 2.0 3.0)))
    
  (snd (pair 4 (/ 2.0 3.0)))
    Real Real Real
    true true 3 false false true
    (declare-fun snd (pair) Real): dt_accessor
    (declare-fun snd (Symbol snd Symbol pair) (pair) Real)
    ((pair 4 (/ 2.0 3.0)))
    
  
  === enumerations ===
  
  enum enum
  enum
    ((declare-fun one () enum): dt_constructor
     (declare-fun one (Symbol one) () enum)
     (declare-fun is (enum) Bool): dt_is
     (declare-fun is (Func_decl one) (enum) Bool)
     ())
    ((declare-fun two () enum): dt_constructor
     (declare-fun two (Symbol two) () enum)
     (declare-fun is (enum) Bool): dt_is
     (declare-fun is (Func_decl two) (enum) Bool)
     ())
  one
    enum enum
    enum
      ((declare-fun one () enum): dt_constructor
       (declare-fun one (Symbol one) () enum)
       (declare-fun is (enum) Bool): dt_is
       (declare-fun is (Func_decl one) (enum) Bool)
       ())
      ((declare-fun two () enum): dt_constructor
       (declare-fun two (Symbol two) () enum)
       (declare-fun is (enum) Bool): dt_is
       (declare-fun is (Func_decl two) (enum) Bool)
       ())
    true true 1 false false true
    (declare-fun one () enum): dt_constructor
    (declare-fun one (Symbol one) () enum) ()
    
  ((_ is one) one)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (enum) Bool): dt_is
    (declare-fun is (Func_decl one) (enum) Bool) (one)
    
  two
    enum enum
    enum
      ((declare-fun one () enum): dt_constructor
       (declare-fun one (Symbol one) () enum)
       (declare-fun is (enum) Bool): dt_is
       (declare-fun is (Func_decl one) (enum) Bool)
       ())
      ((declare-fun two () enum): dt_constructor
       (declare-fun two (Symbol two) () enum)
       (declare-fun is (enum) Bool): dt_is
       (declare-fun is (Func_decl two) (enum) Bool)
       ())
    true true 1 false false true
    (declare-fun two () enum): dt_constructor
    (declare-fun two (Symbol two) () enum) ()
    
  ((_ is two) two)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (enum) Bool): dt_is
    (declare-fun is (Func_decl two) (enum) Bool) (two)
    
  
  === lists ===
  
  list list
  list
    ((declare-fun nil () list): dt_constructor
     (declare-fun nil (Symbol nil) () list)
     (declare-fun is (list) Bool): dt_is
     (declare-fun is (Func_decl nil) (list) Bool)
     ())
    ((declare-fun cons (Int list) list): dt_constructor
     (declare-fun cons (Symbol cons) (Int list) list)
     (declare-fun is (list) Bool): dt_is
     (declare-fun is (Func_decl cons) (list) Bool)
     ((declare-fun head (list) Int): dt_accessor
      (declare-fun head (Symbol head Symbol cons) (list) Int)
      (declare-fun tail (list) list): dt_accessor
      (declare-fun tail (Symbol tail Symbol cons) (list) list)))
  nil
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun head (list) Int): dt_accessor
        (declare-fun head (Symbol head Symbol cons) (list) Int)
        (declare-fun tail (list) list): dt_accessor
        (declare-fun tail (Symbol tail Symbol cons) (list) list)))
    true true 1 false false true
    (declare-fun nil () list): dt_constructor
    (declare-fun nil (Symbol nil) () list) ()
    
  ((_ is nil) nil)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl nil) (list) Bool) (nil)
    
  (cons 4 nil)
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun head (list) Int): dt_accessor
        (declare-fun head (Symbol head Symbol cons) (list) Int)
        (declare-fun tail (list) list): dt_accessor
        (declare-fun tail (Symbol tail Symbol cons) (list) list)))
    true true 2 false false true
    (declare-fun cons (Int list) list): dt_constructor
    (declare-fun cons (Symbol cons) (Int list) list) (4, nil)
    
  ((_ is cons) (cons 4 nil))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl cons) (list) Bool) ((cons 4 nil))
    
  (head (cons 4 nil))
    Int Int Int
    true true 3 false false true
    (declare-fun head (list) Int): dt_accessor
    (declare-fun head (Symbol head Symbol cons) (list) Int) ((cons 4 nil))
    
  (tail (cons 4 nil))
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun head (list) Int): dt_accessor
        (declare-fun head (Symbol head Symbol cons) (list) Int)
        (declare-fun tail (list) list): dt_accessor
        (declare-fun tail (Symbol tail Symbol cons) (list) list)))
    true true 3 false false true
    (declare-fun tail (list) list): dt_accessor
    (declare-fun tail (Symbol tail Symbol cons) (list) list) ((cons 4 nil))
    
  
  === datatypes: list ===
  
  list list
  list
    ((declare-fun nil () list): dt_constructor
     (declare-fun nil (Symbol nil) () list)
     (declare-fun is (list) Bool): dt_is
     (declare-fun is (Func_decl nil) (list) Bool)
     ())
    ((declare-fun cons (Int list) list): dt_constructor
     (declare-fun cons (Symbol cons) (Int list) list)
     (declare-fun is (list) Bool): dt_is
     (declare-fun is (Func_decl cons) (list) Bool)
     ((declare-fun data (list) Int): dt_accessor
      (declare-fun data (Symbol data Symbol cons) (list) Int)
      (declare-fun next (list) list): dt_accessor
      (declare-fun next (Symbol next Symbol cons) (list) list)))
  nil
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun data (list) Int): dt_accessor
        (declare-fun data (Symbol data Symbol cons) (list) Int)
        (declare-fun next (list) list): dt_accessor
        (declare-fun next (Symbol next Symbol cons) (list) list)))
    true true 1 false false true
    (declare-fun nil () list): dt_constructor
    (declare-fun nil (Symbol nil) () list) ()
    
  ((_ is nil) nil)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl nil) (list) Bool) (nil)
    
  ((_ is cons) nil)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl cons) (list) Bool) (nil)
    
  (cons 10 nil)
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun data (list) Int): dt_accessor
        (declare-fun data (Symbol data Symbol cons) (list) Int)
        (declare-fun next (list) list): dt_accessor
        (declare-fun next (Symbol next Symbol cons) (list) list)))
    true true 2 false false true
    (declare-fun cons (Int list) list): dt_constructor
    (declare-fun cons (Symbol cons) (Int list) list) (10, nil)
    
  ((_ is nil) nil)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl nil) (list) Bool) (nil)
    
  ((_ is cons) nil)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is (list) Bool): dt_is
    (declare-fun is (Func_decl cons) (list) Bool) (nil)
    
  (data (cons 10 nil))
    Int Int Int
    true true 3 false false true
    (declare-fun data (list) Int): dt_accessor
    (declare-fun data (Symbol data Symbol cons) (list) Int) ((cons 10 nil))
    
  (next (cons 10 nil))
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun data (list) Int): dt_accessor
        (declare-fun data (Symbol data Symbol cons) (list) Int)
        (declare-fun next (list) list): dt_accessor
        (declare-fun next (Symbol next Symbol cons) (list) list)))
    true true 3 false false true
    (declare-fun next (list) list): dt_accessor
    (declare-fun next (Symbol next Symbol cons) (list) list) ((cons 10 nil))
    
  ((_ update-field data) (cons 10 nil) 13)
    list list
    list
      ((declare-fun nil () list): dt_constructor
       (declare-fun nil (Symbol nil) () list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl nil) (list) Bool)
       ())
      ((declare-fun cons (Int list) list): dt_constructor
       (declare-fun cons (Symbol cons) (Int list) list)
       (declare-fun is (list) Bool): dt_is
       (declare-fun is (Func_decl cons) (list) Bool)
       ((declare-fun data (list) Int): dt_accessor
        (declare-fun data (Symbol data Symbol cons) (list) Int)
        (declare-fun next (list) list): dt_accessor
        (declare-fun next (Symbol next Symbol cons) (list) list)))
    true true 3 false false true
    (declare-fun update-field (list Int) list): dt_update_field
    (declare-fun update-field (Func_decl data) (list Int) list)
    ((cons 10 nil), 13)
    
  tree tree
  tree
    ((declare-fun leaf (Int) tree): dt_constructor
     (declare-fun leaf (Symbol leaf) (Int) tree)
     (declare-fun is (tree) Bool): dt_is
     (declare-fun is (Func_decl leaf) (tree) Bool)
     ((declare-fun data (tree) Int): dt_accessor
      (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
    ((declare-fun node (forest) tree): dt_constructor
     (declare-fun node (Symbol node) (forest) tree)
     (declare-fun is (tree) Bool): dt_is
     (declare-fun is (Func_decl node) (tree) Bool)
     ((declare-fun children (tree) forest): dt_accessor
      (declare-fun children (Symbol children Symbol node) (tree) forest)))
  forest forest
  forest
    ((declare-fun nil () forest): dt_constructor
     (declare-fun nil (Symbol nil) () forest)
     (declare-fun is (forest) Bool): dt_is
     (declare-fun is (Func_decl nil) (forest) Bool)
     ())
    ((declare-fun cons (tree forest) forest): dt_constructor
     (declare-fun cons (Symbol cons) (tree forest) forest)
     (declare-fun is (forest) Bool): dt_is
     (declare-fun is (Func_decl cons) (forest) Bool)
     ((declare-fun hd (forest) tree): dt_accessor
      (declare-fun hd (Symbol hd Symbol cons) (forest) tree)
      (declare-fun tl (forest) forest): dt_accessor
      (declare-fun tl (Symbol tl Symbol cons) (forest) forest)))
  (leaf 0)
    tree tree
    tree
      ((declare-fun leaf (Int) tree): dt_constructor
       (declare-fun leaf (Symbol leaf) (Int) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl leaf) (tree) Bool)
       ((declare-fun data (tree) Int): dt_accessor
        (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
      ((declare-fun node (forest) tree): dt_constructor
       (declare-fun node (Symbol node) (forest) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl node) (tree) Bool)
       ((declare-fun children (tree) forest): dt_accessor
        (declare-fun children (Symbol children Symbol node) (tree) forest)))
    true true 2 false false true
    (declare-fun leaf (Int) tree): dt_constructor
    (declare-fun leaf (Symbol leaf) (Int) tree) (0)
    
  (node (cons (leaf 1) (cons (leaf 2) nil)))
    tree tree
    tree
      ((declare-fun leaf (Int) tree): dt_constructor
       (declare-fun leaf (Symbol leaf) (Int) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl leaf) (tree) Bool)
       ((declare-fun data (tree) Int): dt_accessor
        (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
      ((declare-fun node (forest) tree): dt_constructor
       (declare-fun node (Symbol node) (forest) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl node) (tree) Bool)
       ((declare-fun children (tree) forest): dt_accessor
        (declare-fun children (Symbol children Symbol node) (tree) forest)))
    true true 5 false false true
    (declare-fun node (forest) tree): dt_constructor
    (declare-fun node (Symbol node) (forest) tree)
    ((cons (leaf 1) (cons (leaf 2) nil)))
    
  (node (cons (node (cons (leaf 1) (cons (leaf 2) nil))) (cons (leaf 3) nil)))
    tree tree
    tree
      ((declare-fun leaf (Int) tree): dt_constructor
       (declare-fun leaf (Symbol leaf) (Int) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl leaf) (tree) Bool)
       ((declare-fun data (tree) Int): dt_accessor
        (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
      ((declare-fun node (forest) tree): dt_constructor
       (declare-fun node (Symbol node) (forest) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl node) (tree) Bool)
       ((declare-fun children (tree) forest): dt_accessor
        (declare-fun children (Symbol children Symbol node) (tree) forest)))
    true true 7 false false true
    (declare-fun node (forest) tree): dt_constructor
    (declare-fun node (Symbol node) (forest) tree)
    ((cons (node (cons (leaf 1) (cons (leaf 2) nil))) (cons (leaf 3) nil)))
    
  (node (cons (node (cons (leaf 1) (cons (leaf 2) nil)))
              (cons (node (cons (leaf 1) (cons (leaf 2) nil))) nil)))
    tree tree
    tree
      ((declare-fun leaf (Int) tree): dt_constructor
       (declare-fun leaf (Symbol leaf) (Int) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl leaf) (tree) Bool)
       ((declare-fun data (tree) Int): dt_accessor
        (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
      ((declare-fun node (forest) tree): dt_constructor
       (declare-fun node (Symbol node) (forest) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl node) (tree) Bool)
       ((declare-fun children (tree) forest): dt_accessor
        (declare-fun children (Symbol children Symbol node) (tree) forest)))
    true true 8 false false true
    (declare-fun node (forest) tree): dt_constructor
    (declare-fun node (Symbol node) (forest) tree)
    ((cons (node (cons (leaf 1) (cons (leaf 2) nil)))
        (cons (node (cons (leaf 1) (cons (leaf 2) nil))) nil)))
    
  (node (cons (leaf 4) (cons (node (cons (leaf 1) (cons (leaf 2) nil))) nil)))
    tree tree
    tree
      ((declare-fun leaf (Int) tree): dt_constructor
       (declare-fun leaf (Symbol leaf) (Int) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl leaf) (tree) Bool)
       ((declare-fun data (tree) Int): dt_accessor
        (declare-fun data (Symbol data Symbol leaf) (tree) Int)))
      ((declare-fun node (forest) tree): dt_constructor
       (declare-fun node (Symbol node) (forest) tree)
       (declare-fun is (tree) Bool): dt_is
       (declare-fun is (Func_decl node) (tree) Bool)
       ((declare-fun children (tree) forest): dt_accessor
        (declare-fun children (Symbol children Symbol node) (tree) forest)))
    true true 8 false false true
    (declare-fun node (forest) tree): dt_constructor
    (declare-fun node (Symbol node) (forest) tree)
    ((cons (leaf 4) (cons (node (cons (leaf 1) (cons (leaf 2) nil))) nil)))
    
  (cons (leaf 0) nil)
    forest forest
    forest
      ((declare-fun nil () forest): dt_constructor
       (declare-fun nil (Symbol nil) () forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl nil) (forest) Bool)
       ())
      ((declare-fun cons (tree forest) forest): dt_constructor
       (declare-fun cons (Symbol cons) (tree forest) forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl cons) (forest) Bool)
       ((declare-fun hd (forest) tree): dt_accessor
        (declare-fun hd (Symbol hd Symbol cons) (forest) tree)
        (declare-fun tl (forest) forest): dt_accessor
        (declare-fun tl (Symbol tl Symbol cons) (forest) forest)))
    true true 3 false false true
    (declare-fun cons (tree forest) forest): dt_constructor
    (declare-fun cons (Symbol cons) (tree forest) forest) ((leaf 0), nil)
    
  (cons (node (cons (leaf 1) (cons (leaf 2) nil))) nil)
    forest forest
    forest
      ((declare-fun nil () forest): dt_constructor
       (declare-fun nil (Symbol nil) () forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl nil) (forest) Bool)
       ())
      ((declare-fun cons (tree forest) forest): dt_constructor
       (declare-fun cons (Symbol cons) (tree forest) forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl cons) (forest) Bool)
       ((declare-fun hd (forest) tree): dt_accessor
        (declare-fun hd (Symbol hd Symbol cons) (forest) tree)
        (declare-fun tl (forest) forest): dt_accessor
        (declare-fun tl (Symbol tl Symbol cons) (forest) forest)))
    true true 6 false false true
    (declare-fun cons (tree forest) forest): dt_constructor
    (declare-fun cons (Symbol cons) (tree forest) forest)
    ((node (cons (leaf 1) (cons (leaf 2) nil))), nil)
    
  (cons (node (cons (leaf 1) (cons (leaf 2) nil))) (cons (leaf 0) nil))
    forest forest
    forest
      ((declare-fun nil () forest): dt_constructor
       (declare-fun nil (Symbol nil) () forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl nil) (forest) Bool)
       ())
      ((declare-fun cons (tree forest) forest): dt_constructor
       (declare-fun cons (Symbol cons) (tree forest) forest)
       (declare-fun is (forest) Bool): dt_is
       (declare-fun is (Func_decl cons) (forest) Bool)
       ((declare-fun hd (forest) tree): dt_accessor
        (declare-fun hd (Symbol hd Symbol cons) (forest) tree)
        (declare-fun tl (forest) forest): dt_accessor
        (declare-fun tl (Symbol tl Symbol cons) (forest) forest)))
    true true 6 false false true
    (declare-fun cons (tree forest) forest): dt_constructor
    (declare-fun cons (Symbol cons) (tree forest) forest)
    ((node (cons (leaf 1) (cons (leaf 2) nil))), (cons (leaf 0) nil))
    
  
  === parametric datatypes ===
  
  Instantiated triple with Int and Bool
  triple_int_bool: triple
                     ((declare-fun mk-triple (Int Bool Int) (triple Int Bool)):
                      dt_constructor
                      (declare-fun mk-triple (Symbol mk-triple)
                                   (Int Bool Int) triple)
                      ((declare-fun first ((triple Int Bool)) Int): dt_accessor
                       (declare-fun first (Symbol first Symbol mk-triple)
                                    (triple) Int)
                       (declare-fun second ((triple Int Bool)) Bool):
                       dt_accessor
                       (declare-fun second (Symbol second Symbol mk-triple)
                                    (triple) Bool)
                       (declare-fun third ((triple Int Bool)) Int): dt_accessor
                       (declare-fun third (Symbol third Symbol mk-triple)
                                    (triple) Int)))
  Created triple: (mk-triple 1 true 3)
  Recognizer accepts triple: true
  Created term: (= (first (mk-triple 1 true 3)) (third (mk-triple 1 true 3)))
  Sort of (first t): Int
  Sort of (second t): Bool
  Sort of (third t): Int
  triple_bool_int: triple
                     ((declare-fun mk-triple (Bool Int Bool) (triple Bool Int)):
                      dt_constructor
                      (declare-fun mk-triple (Symbol mk-triple)
                                   (Bool Int Bool) triple)
                      ((declare-fun first ((triple Bool Int)) Bool):
                       dt_accessor
                       (declare-fun first (Symbol first Symbol mk-triple)
                                    (triple) Bool)
                       (declare-fun second ((triple Bool Int)) Int):
                       dt_accessor
                       (declare-fun second (Symbol second Symbol mk-triple)
                                    (triple) Int)
                       (declare-fun third ((triple Bool Int)) Bool):
                       dt_accessor
                       (declare-fun third (Symbol third Symbol mk-triple)
                                    (triple) Bool)))
  triple_int_bool and triple_bool_int are distinct sorts
  Created triple_bool_int: (mk-triple false 42 true)
  Second instantiation accessor sorts verified
  Constructor domain sorts: Int, Bool, Int
  Constructor enforces first and third have same type
  parametric datatypes test passed!
  
