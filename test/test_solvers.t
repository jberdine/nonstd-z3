Test Z3 solver APIs

  $ ./test_solvers.exe
  
  === solvers 1 ===
  
  1
  false
  (mp (asserted (not (= (f!0 x!1) (f!0 y!2))))
      (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                 y!2))
                                                                    (= y!2 x!1))
                                                              (= (f!0 y!2)
                                                                 (f!0 x!1)))
                                                (= (= (f!0 x!1) (f!0 y!2))
                                                   (= (f!0 x!1) (f!0 x!1))))
                                  (rewrite (= (= (f!0 x!1) (f!0 x!1)) true))
                                  (= (= (f!0 x!1) (f!0 y!2)) true))
                           (= (not (= (f!0 x!1) (f!0 y!2))) (not true)))
             (rewrite (= (not true) false))
             (= (not (= (f!0 x!1) (f!0 y!2))) false))
      false)
  1
  true
  y!2 -> u!val!0
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  false
  (ast-vector
    p!3)
  (unit-resolution (mp (asserted (=> p!3 (not (= (f!0 x!1) (f!0 y!2)))))
                       (trans (monotonicity (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                                                       y!2))
                                                                                                          (= y!2
                                                                                                             x!1))
                                                                                                    (= (f!0 y!2)
                                                                                                       (f!0 x!1)))
                                                                                      (= (= (f!0 x!1)
                                                                                            (f!0 y!2))
                                                                                         (= (f!0 x!1)
                                                                                            (f!0 x!1))))
                                                                        (rewrite (= (= (f!0 x!1)
                                                                                       (f!0 x!1))
                                                                                    true))
                                                                        (= (= (f!0 x!1)
                                                                              (f!0 y!2))
                                                                           true))
                                                                 (= (not (= (f!0 x!1)
                                                                            (f!0 y!2)))
                                                                    (not true)))
                                                   (rewrite (= (not true) false))
                                                   (= (not (= (f!0 x!1) (f!0 y!2)))
                                                      false))
                                            (= (=> p!3
                                                   (not (= (f!0 x!1) (f!0 y!2))))
                                               (=> p!3 false)))
                              (rewrite (= (=> p!3 false) (not p!3)))
                              (= (=> p!3 (not (= (f!0 x!1) (f!0 y!2)))) (not p!3)))
                       (not p!3))
                   (asserted p!3)
                   false)
  true
  2
  y!2 -> u!val!0
  p!4 -> true
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  unsat (ast-vector
    (not (= (f!0 x!1) (f!0 y!2))))
  (unit-resolution (mp (asserted (=> k!6 (not (= (f!0 x!1) (f!0 y!2)))))
                       (trans (monotonicity (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                                                       y!2))
                                                                                                          (= y!2
                                                                                                             x!1))
                                                                                                    (= (f!0 y!2)
                                                                                                       (f!0 x!1)))
                                                                                      (= (= (f!0 x!1)
                                                                                            (f!0 y!2))
                                                                                         (= (f!0 x!1)
                                                                                            (f!0 x!1))))
                                                                        (rewrite (= (= (f!0 x!1)
                                                                                       (f!0 x!1))
                                                                                    true))
                                                                        (= (= (f!0 x!1)
                                                                              (f!0 y!2))
                                                                           true))
                                                                 (= (not (= (f!0 x!1)
                                                                            (f!0 y!2)))
                                                                    (not true)))
                                                   (rewrite (= (not true) false))
                                                   (= (not (= (f!0 x!1) (f!0 y!2)))
                                                      false))
                                            (= (=> k!6
                                                   (not (= (f!0 x!1) (f!0 y!2))))
                                               (=> k!6 false)))
                              (rewrite (= (=> k!6 false) (not k!6)))
                              (= (=> k!6 (not (= (f!0 x!1) (f!0 y!2)))) (not k!6)))
                       (not k!6))
                   (asserted k!6)
                   false)
  sat y!2 -> u!val!0
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  unsat (ast-vector
    (not (= (f!0 x!1) (f!0 y!2))))
  (unit-resolution (mp (asserted (=> k!9 (not (= (f!0 x!1) (f!0 y!2)))))
                       (trans (monotonicity (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                                                       y!2))
                                                                                                          (= y!2
                                                                                                             x!1))
                                                                                                    (= (f!0 y!2)
                                                                                                       (f!0 x!1)))
                                                                                      (= (= (f!0 x!1)
                                                                                            (f!0 y!2))
                                                                                         (= (f!0 x!1)
                                                                                            (f!0 x!1))))
                                                                        (rewrite (= (= (f!0 x!1)
                                                                                       (f!0 x!1))
                                                                                    true))
                                                                        (= (= (f!0 x!1)
                                                                              (f!0 y!2))
                                                                           true))
                                                                 (= (not (= (f!0 x!1)
                                                                            (f!0 y!2)))
                                                                    (not true)))
                                                   (rewrite (= (not true) false))
                                                   (= (not (= (f!0 x!1) (f!0 y!2)))
                                                      false))
                                            (= (=> k!9
                                                   (not (= (f!0 x!1) (f!0 y!2))))
                                               (=> k!9 false)))
                              (rewrite (= (=> k!9 false) (not k!9)))
                              (= (=> k!9 (not (= (f!0 x!1) (f!0 y!2)))) (not k!9)))
                       (not k!9))
                   (asserted k!9)
                   false)
  sat y!2 -> u!val!0
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  unsat (ast-vector
    (not (= (f!0 x!1) (f!0 y!2))))
  (unit-resolution (mp (asserted (=> k!12 (not (= (f!0 x!1) (f!0 y!2)))))
                       (trans (monotonicity (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                                                       y!2))
                                                                                                          (= y!2
                                                                                                             x!1))
                                                                                                    (= (f!0 y!2)
                                                                                                       (f!0 x!1)))
                                                                                      (= (= (f!0 x!1)
                                                                                            (f!0 y!2))
                                                                                         (= (f!0 x!1)
                                                                                            (f!0 x!1))))
                                                                        (rewrite (= (= (f!0 x!1)
                                                                                       (f!0 x!1))
                                                                                    true))
                                                                        (= (= (f!0 x!1)
                                                                              (f!0 y!2))
                                                                           true))
                                                                 (= (not (= (f!0 x!1)
                                                                            (f!0 y!2)))
                                                                    (not true)))
                                                   (rewrite (= (not true) false))
                                                   (= (not (= (f!0 x!1) (f!0 y!2)))
                                                      false))
                                            (= (=> k!12
                                                   (not (= (f!0 x!1) (f!0 y!2))))
                                               (=> k!12 false)))
                              (rewrite (= (=> k!12 false) (not k!12)))
                              (= (=> k!12 (not (= (f!0 x!1) (f!0 y!2))))
                                 (not k!12)))
                       (not k!12))
                   (asserted k!12)
                   false)
  sat x!1 -> u!val!0
  y!2 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  unsat (ast-vector
    (not (= (f!0 x!1) (f!0 y!2))))
  (unit-resolution (mp (asserted (=> k!14 (not (= (f!0 x!1) (f!0 y!2)))))
                       (trans (monotonicity (trans (monotonicity (trans (monotonicity (monotonicity (symm (asserted (= x!1
                                                                                                                       y!2))
                                                                                                          (= y!2
                                                                                                             x!1))
                                                                                                    (= (f!0 y!2)
                                                                                                       (f!0 x!1)))
                                                                                      (= (= (f!0 x!1)
                                                                                            (f!0 y!2))
                                                                                         (= (f!0 x!1)
                                                                                            (f!0 x!1))))
                                                                        (rewrite (= (= (f!0 x!1)
                                                                                       (f!0 x!1))
                                                                                    true))
                                                                        (= (= (f!0 x!1)
                                                                              (f!0 y!2))
                                                                           true))
                                                                 (= (not (= (f!0 x!1)
                                                                            (f!0 y!2)))
                                                                    (not true)))
                                                   (rewrite (= (not true) false))
                                                   (= (not (= (f!0 x!1) (f!0 y!2)))
                                                      false))
                                            (= (=> k!14
                                                   (not (= (f!0 x!1) (f!0 y!2))))
                                               (=> k!14 false)))
                              (rewrite (= (=> k!14 false) (not k!14)))
                              (= (=> k!14 (not (= (f!0 x!1) (f!0 y!2))))
                                 (not k!14)))
                       (not k!14))
                   (asserted k!14)
                   false)
  sat y!2 -> u!val!0
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  assertions: (ast-vector
    (= x!1 y!2))
  units: (ast-vector
    (= x!1 y!2))
  non-units: (ast-vector)
  trail: (ast-vector
    (= x!1 y!2)
    k!15
    (not (= (f!0 (f!0 x!1)) (f!0 x!1))))
  unsat (ast-vector)
  (mp (asserted (not (= (f!0 x!1) (f!0 y!2))))
      (trans (monotonicity (monotonicity (monotonicity (asserted (= x!1 y!2))
                                                       (= (f!0 x!1) (f!0 y!2)))
                                         (= (= (f!0 x!1) (f!0 y!2))
                                            (= (f!0 y!2) (f!0 y!2))))
                           (= (not (= (f!0 x!1) (f!0 y!2)))
                              (not (= (f!0 y!2) (f!0 y!2)))))
             (trans (monotonicity (rewrite (= (= (f!0 y!2) (f!0 y!2)) true))
                                  (= (not (= (f!0 y!2) (f!0 y!2))) (not true)))
                    (rewrite (= (not true) false))
                    (= (not (= (f!0 y!2) (f!0 y!2))) false))
             (= (not (= (f!0 x!1) (f!0 y!2))) false))
      false)
  sat y!2 -> u!val!0
  x!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  axioms2files (bool) print negated theory axioms to separate files during search (default: false)
  cancel_backup_file (symbol) file to save partial search state if search is canceled
  compact (bool) try to compact function graph (i.e., function interpretations that are lookup tables) (default: true)
  completion (bool) enable/disable model completion (default: false)
  ctrl_c (bool) enable interrupts from ctrl-c (default: true)
  inline_def (bool) inline local function definitions ignoring possible expansion (default: false)
  instantiations2console (bool) print quantifier instantiations to the console (default: false)
  lemmas2console (bool) print lemmas during search (default: false)
  max_memory (unsigned int) (default: infty) maximum amount of memory in megabytes. (default: 4294967295)
  model (bool) model generation for solvers, this parameter can be overwritten when creating a solver (default: true)
  partial (bool) enable/disable partial function interpretations (default: false)
  proof (bool) proof generation, it must be enabled when the Z3 context is created (default: false)
  proof.check (bool) check proof logs (default: true)
  proof.check_rup (bool) check proof RUP inference in proof logs (default: true)
  proof.log (symbol) log clause proof trail into a file
  proof.save (bool) save proof log into a proof object that can be extracted using (get-proof) (default: false)
  proof.trim (bool) trim and save proof into a proof object that an be extracted using (get-proof) (default: false)
  rlimit (unsigned int) default resource limit used for solvers. Unrestricted when set to 0. (default: 0)
  slice (bool) use slice solver that filters assertions to use symbols occuring in @query formulas (default: false)
  smtlib2_log (symbol) file to save solver interaction
  timeout (unsigned int) timeout on the solver object; overwrites a global timeout (default: 4294967295)
  unsat_core (bool) unsat-core generation for solvers, this parameter can be overwritten when creating a solver, not every solver in Z3 supports unsat core generation (default: false)
  user_functions (bool) include user defined functions in model (default: true)
  v1 (bool) use Z3 version 1.x pretty printer (default: false)
  v2 (bool) use Z3 version 2.x (x <= 16) pretty printer (default: false)
  
  (smtlib2_log, cancel_backup_file, timeout, lemmas2console, instantiations2console, axioms2files, slice, proof.log, proof.check, proof.check_rup, proof.save, proof.trim, partial, v1, v2, compact, inline_def, user_functions, completion, rlimit, max_memory, ctrl_c, proof, model, unsat_core)
  
  === solvers 2 ===
  
  
  p cnf 2 2
  1 0
  2 0
  c 2 =
  
  unsat (ast-vector
    (not (= x!5 z!7)))
  (let ((a!1 (forall ((x!2 Int) (y!3 Int))
               (! (= (i!1 (f!0 x!2 y!3)) y!3) :pattern ((f!0 x!2 y!3)) :weight 0)))
        (a!2 (forall ((x!2 Int) (y!3 Int))
               (! (= (i!1 (f!0 x!2 y!3)) y!3) :weight 0))))
    (unit-resolution (unit-resolution (mp (asserted (=> k!8 (not (= x!5 z!7))))
                                          (rewrite (= (=> k!8 (not (= x!5 z!7)))
                                                      (or (not k!8)
                                                          (not (= x!5 z!7)))))
                                          (or (not k!8) (not (= x!5 z!7))))
                                      (trans* (symm (unit-resolution (quant-inst (or (not a!1)
                                                                                     (= (i!1 (f!0 w!4
                                                                                                  x!5))
                                                                                        x!5)))
                                                                     (mp (mp~ (asserted a!2)
                                                                              (nnf-pos (proof-bind (lambda ((x!2 Int)
                                                                                                            (y!3 Int))
                                                                                                     (refl (~ (= (i!1 (f!0 x!2
                                                                                                                           y!3))
                                                                                                                 y!3)
                                                                                                              (= (i!1 (f!0 x!2
                                                                                                                           y!3))
                                                                                                                 y!3)))))
                                                                                       (~ a!2
                                                                                          a!2))
                                                                              a!2)
                                                                         (quant-intro (proof-bind (lambda ((x!2 Int)
                                                                                                           (y!3 Int))
                                                                                                    (refl (= (= (i!1 (f!0 x!2
                                                                                                                          y!3))
                                                                                                                y!3)
                                                                                                             (= (i!1 (f!0 x!2
                                                                                                                          y!3))
                                                                                                                y!3)))))
                                                                                      (= a!2
                                                                                         a!1))
                                                                         a!1)
                                                                     (= (i!1 (f!0 w!4
                                                                                  x!5))
                                                                        x!5))
                                                    (= x!5 (i!1 (f!0 w!4 x!5))))
                                              (symm (monotonicity (symm (asserted (= (f!0 w!4
                                                                                          x!5)
                                                                                     (f!0 y!6
                                                                                          z!7)))
                                                                        (= (f!0 y!6
                                                                                z!7)
                                                                           (f!0 w!4
                                                                                x!5)))
                                                                  (= (i!1 (f!0 y!6
                                                                               z!7))
                                                                     (i!1 (f!0 w!4
                                                                               x!5))))
                                                    (= (i!1 (f!0 w!4 x!5))
                                                       (i!1 (f!0 y!6 z!7))))
                                              (unit-resolution (quant-inst (or (not a!1)
                                                                               (= (i!1 (f!0 y!6
                                                                                            z!7))
                                                                                  z!7)))
                                                               (mp (mp~ (asserted a!2)
                                                                        (nnf-pos (proof-bind (lambda ((x!2 Int)
                                                                                                      (y!3 Int))
                                                                                               (refl (~ (= (i!1 (f!0 x!2
                                                                                                                     y!3))
                                                                                                           y!3)
                                                                                                        (= (i!1 (f!0 x!2
                                                                                                                     y!3))
                                                                                                           y!3)))))
                                                                                 (~ a!2
                                                                                    a!2))
                                                                        a!2)
                                                                   (quant-intro (proof-bind (lambda ((x!2 Int)
                                                                                                     (y!3 Int))
                                                                                              (refl (= (= (i!1 (f!0 x!2
                                                                                                                    y!3))
                                                                                                          y!3)
                                                                                                       (= (i!1 (f!0 x!2
                                                                                                                    y!3))
                                                                                                          y!3)))))
                                                                                (= a!2
                                                                                   a!1))
                                                                   a!1)
                                                               (= (i!1 (f!0 y!6
                                                                            z!7))
                                                                  z!7))
                                              (= x!5 z!7))
                                      (not k!8))
                     (asserted k!8)
                     false))
  unknown (incomplete quantifiers)
  w!4 -> 2
  y!6 -> 4
  z!7 -> 3
  x!5 -> 3
  f!0 -> {
    0 3 -> 9
    else -> (let ((a!1 (or (and (not (= (:var 0) 0)) (= (:var 0) 4) (= (:var 1) 3))
                           (and (not (= (:var 0) 0))
                                (not (= (:var 0) 4))
                                (= (:var 1) 3)))))
            (let ((a!2 (ite (and (= (:var 0) 0) (not (= (:var 1) 3)))
                            6
                            (ite a!1 5 10))))
            (let ((a!3 (ite (and (not (= (:var 0) 0))
                                 (= (:var 0) 4)
                                 (not (= (:var 1) 3)))
                            7
                            a!2)))
              (ite (and (not (= (:var 0) 0))
                        (not (= (:var 0) 4))
                        (not (= (:var 1) 3)))
                   8
                   a!3))))
  }
  i!1 -> {
    5 -> 3
    9 -> 3
    else -> 2
  }
  
  
  === solvers 3 ===
  
  false [0 0 0 0]
  true [1 1 3 3]
  b!2
  a!1
  (= a!1 b!2)
  b!2
  
  === solvers 4 ===
  
  true
  (ast-vector
    (=> c!2 c!2)
    (=> a!0 b!1)
    (=> c!2 d!3))
  
  === solvers 5 ===
  
  (declare-fun d!28 () Bool)
  (declare-fun c!27 () Bool)
  (declare-fun b!26 () Bool)
  (declare-fun a!25 () Bool)
  (assert (not (=> (not (ite a!25 b!26 c!27)) d!28)))
  
  (declare-fun d!28 () Bool)
  (declare-fun c!27 () Bool)
  (declare-fun b!26 () Bool)
  (declare-fun a!25 () Bool)
  (assert (not (=> (not (ite a!25 b!26 c!27)) d!28)))
  
  
  === solvers 6 ===
  
  true [1 1 3 3 3 3]
  y!2
  x!1
  (= x!1 y!2)
  y!2
  
  === solver_cube ===
  
  cube_and_conquer:
  (ast-vector
    (and (or (and (= x0 y0) (= y0 x1)) (and (= x0 z0) (= z0 x1)))
         (or (and (= x1 y1) (= y1 x2)) (and (= x1 z1) (= z1 x2)))
         (not (= x0 x2))))
  cube: (= y1 x2)
  cube: (not (= y1 x2))
  = false
  cube_and_conquer:
  (ast-vector
    (and (or (and (= x0 y0) (= y0 x1)) (and (= x0 z0) (= z0 x1)))
         (or (and (= x1 y1) (= y1 x2)) (and (= x1 z1) (= z1 x2)))
         (= x0 x2)))
  cube: (= y1 x0)
  z0 -> U!val!0
  x0 -> U!val!1
  y1 -> U!val!1
  x2 -> U!val!1
  z1 -> U!val!1
  y0 -> U!val!1
  x1 -> U!val!1
  
  = true
  z0 -> U!val!0
  x0 -> U!val!1
  y1 -> U!val!1
  x2 -> U!val!1
  z1 -> U!val!1
  y0 -> U!val!1
  x1 -> U!val!1
  
  
  === solver_set_initial_value ===
  
  is_sat: true
  p in model: true
  q in model: false
  
  === models ===
  
  
  
  
  
  k!0 -> 4
  
  
  (k!0, 4)
  
  k!0 -> 4
  f!1 -> {
    1
  }
  
  
  (k!0, 4)
  (f!1, 1 
        else -> 1)
  k!0 -> 4
  f!1 -> {
    0
  }
  
  
  (k!0, 4)
  (f!1, 1 
        else -> 0)
  k!0 -> 4
  f!1 -> {
    0 -> 10
    else -> 0
  }
  
  
  (k!0, 4)
  (f!1, 1 (0) -> 10
        else -> 0)
  10
    Int Int Int
    true true 1 true false true
    ast: 10 int: 10 uint: 10 int64: 10 uint64: 10 rational int64: 10/1 double: 10.000000 numerator: 10 denominator: 1 binary: 1010 string: 10 decimal: 10
    (declare-fun Int () Int): anum (declare-fun Int (Rational 10 Int 1) () Int)
    
  0
    Int Int Int
    true true 1 true false true
    ast: 0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 double: 0.000000 numerator: 0 denominator: 1 binary: 0 string: 0 decimal: 0
    (declare-fun Int () Int): anum (declare-fun Int (Rational 0 Int 1) () Int)
    
  k!0 -> 4
  f!1 -> {
    0 -> 10
    else -> 0
  }
  
  
  (k!0, 4)
  (f!1, 1 (0) -> 10
        else -> 0)
  
