Test Z3 optimization APIs (optimize, fixedpoint, quantifier elimination)

  $ ./test_optimization.exe
  
  === optimize 1 ===
  
  
  (:max-memory 16.26
   :memory     16.26
   :num-allocs 278)
  0 num allocs: 278
  1 max memory: 16.260000
  2 memory: 16.260000
  ctrl_c (bool) enable interrupts from ctrl-c (default: true)
  dump_benchmarks (bool) dump benchmarks for profiling (default: false)
  dump_models (bool) display intermediary models to stdout (default: false)
  elim_01 (bool) eliminate 01 variables (default: true)
  enable_core_rotate (bool) enable core rotation to both sample cores and correction sets (default: false)
  enable_lns (bool) enable LNS during weighted maxsat (default: false)
  enable_sat (bool) enable the new SAT core for propositional constraints (default: true)
  enable_sls (bool) enable SLS tuning during weighted maxsat (default: false)
  incremental (bool) set incremental mode. It disables pre-processing and enables adding constraints in model event handler (default: false)
  lns_conflicts (unsigned int) initial conflict count for LNS search (default: 1000)
  maxlex.enable (bool) enable maxlex heuristic for lexicographic MaxSAT problems (default: true)
  maxres.add_upper_bound_block (bool) restrict upper bound with constraint (default: false)
  maxres.hill_climb (bool) give preference for large weight cores (default: true)
  maxres.max_core_size (unsigned int) break batch of generated cores if size reaches this number (default: 3)
  maxres.max_correction_set_size (unsigned int) allow generating correction set constraints up to maximal size (default: 3)
  maxres.max_num_cores (unsigned int) maximal number of cores per round (default: 200)
  maxres.maximize_assignment (bool) find an MSS/MCS to improve current assignment (default: false)
  maxres.pivot_on_correction_set (bool) reduce soft constraints if the current correction set is smaller than current core (default: true)
  maxres.wmax (bool) use weighted theory solver to constrain upper bounds (default: false)
  maxsat_engine (symbol) select engine for maxsat: 'core_maxsat', 'wmax', 'maxres', 'maxresw', 'pd-maxres', 'maxres-bin', 'rc2' (default: maxres)
  optsmt_engine (symbol) select optimization engine: 'basic', 'symba' (default: basic)
  pb.compile_equality (bool) compile arithmetical equalities into pseudo-Boolean equality (instead of two inequalites) (default: false)
  pp.neat (bool) use neat (as opposed to less readable, but faster) pretty printer when displaying context (default: true)
  pp.wcnf (bool) print maxsat benchmark into wcnf format (default: false)
  priority (symbol) select how to prioritize objectives: 'lex' (lexicographic), 'pareto', 'box' (default: lex)
  rc2.totalizer (bool) use totalizer for rc2 encoding (default: true)
  rlimit (unsigned int) resource limit (0 means no limit) (default: 0)
  solution_prefix (symbol) path prefix to dump intermediary, but non-optimal, solutions
  timeout (unsigned int) timeout (in milliseconds) (UINT_MAX and 0 mean no timeout) (default: 4294967295)
  
  (optsmt_engine, maxsat_engine, priority, dump_benchmarks, dump_models, solution_prefix, timeout, rlimit, enable_sls, enable_lns, lns_conflicts, enable_core_rotate, enable_sat, elim_01, incremental, pp.neat, pb.compile_equality, pp.wcnf, maxlex.enable, rc2.totalizer, maxres.hill_climb, maxres.add_upper_bound_block, maxres.max_num_cores, maxres.max_core_size, maxres.maximize_assignment, maxres.max_correction_set_size, maxres.wmax, maxres.pivot_on_correction_set, ctrl_c)
  (set-option :opt.maxres.max_core_size 3)
  ; break batch of generated cores if size reaches this number
  (check-sat)
  
  false
  (ast-vector)
  true
  b!2 -> u!val!0
  a!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  false
  (ast-vector
    p!3)
  true
  p!4 -> true
  b!2 -> u!val!0
  a!1 -> u!val!0
  f!0 -> {
    u!val!1 -> u!val!2
    else -> u!val!1
  }
  
  unsat (ast-vector
    (not (= (f!0 a!1) (f!0 b!2))))
  sat b!2 -> u!val!3
  a!1 -> u!val!3
  f!0 -> {
    u!val!1 -> u!val!2
    u!val!3 -> u!val!4
    u!val!4 -> u!val!5
    else -> u!val!1
  }
  
  (set-option :opt.maxres.max_core_size 3)
  ; break batch of generated cores if size reaches this number
  (declare-sort u 0)
  (declare-fun b!2 () u)
  (declare-fun a!1 () u)
  (assert (= a!1 b!2))
  (assert (= a!1 b!2))
  (assert (= a!1 b!2))
  (check-sat)
  
  
  === optimize 2 ===
  
  objectives: (ast-vector
    (- (+ a!0 (* 2 b!1)))
    (- a!0 b!1)
    (ite (> a!0 4) 0.0 1.0))
  sat b!1 -> 0
  a!0 -> 4
  
  objective 1: oo oo
  objective 2: (* (- 1) oo) oo
  objective 3: 0 1
  objective 1: (ast-vector
    1
    0
    0) (ast-vector
    1
    0
    0)
  objective 2: (ast-vector
    (- 1)
    0
    0) (ast-vector
    1
    0
    0)
  objective 3: (ast-vector
    0
    0
    0) (ast-vector
    0
    1
    0)
  
  === optimize 3 ===
  
  (declare-fun d!28 () Bool)
  (declare-fun c!27 () Bool)
  (declare-fun b!26 () Bool)
  (declare-fun a!25 () Bool)
  (assert (not (=> (not (ite a!25 b!26 c!27)) d!28)))
  (check-sat)
  
  assertions: (ast-vector
    (not (=> (not (ite a!25 b!26 c!27)) d!28)))
  (declare-fun d!28 () Bool)
  (declare-fun c!27 () Bool)
  (declare-fun b!26 () Bool)
  (declare-fun a!25 () Bool)
  (assert (not (=> (not (ite a!25 b!26 c!27)) d!28)))
  (check-sat)
  
  
