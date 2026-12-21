Test Z3 infrastructure APIs (version, params, stats, errors, symbols)

  $ ./test_infrastructure.exe 2>&1 | sed \
  >   -e 's/Z3 [0-9][0-9.]*$/Z3 <version>/' \
  >   -e 's/^[0-9]*\.[0-9]*\.[0-9]*\.[0-9]* .*/<version> <commit> <tag>/' \
  >   -e 's/:max-memory   [0-9.]*/:max-memory   <mem>/' \
  >   -e 's/:memory       [0-9.]*/:memory       <mem>/' \
  >   -e 's/:num-allocs   [0-9]*/:num-allocs   <n>/' \
  >   -e 's/0 num allocs: [0-9]*/0 num allocs: <n>/' \
  >   -e 's/2 max memory: [0-9.]*/2 max memory: <mem>/' \
  >   -e 's/3 memory: [0-9.]*/3 memory: <mem>/' \
  >   -e 's/alloc size: [0-9]*/alloc size: <n>/' \
  >   -e 's/V "[0-9][0-9.]*"/V "<version>"/' \
  >   -e 's/P 0x[0-9a-f]*/P <ptr>/'
  WARNING: unknown parameter 'nonexistent'
  Legal parameters are:
    auto_config (bool) (default: true)
    ctrl_c (bool) (default: true)
    debug_ref_count (bool) (default: false)
    dot_proof_file (string) (default: proof.dot)
    dump_models (bool) (default: false)
    encoding (string) (default: unicode)
    memory_high_watermark (unsigned int) (default: 0)
    memory_high_watermark_mb (unsigned int) (default: 0)
    memory_max_alloc_count (unsigned int) (default: 0)
    memory_max_size (unsigned int) (default: 0)
    model (bool) (default: true)
    model_validate (bool) (default: false)
    proof (bool) (default: false)
    rlimit (unsigned int) (default: 0)
    smtlib2_compliant (bool) (default: false)
    stats (bool) (default: false)
    suppress_platform_verbose (bool) (default: false)
    timeout (unsigned int) (default: 4294967295)
    trace (bool) (default: false)
    trace_file_name (string) (default: z3.log)
    type_check (bool) (default: true)
    unsat_core (bool) (default: false)
    verbose (unsigned int) (default: 0)
    warning (bool) (default: true)
    well_sorted_check (bool) (default: false)
  
  
  === version ===
  
  Z3 <version>
  <version> <commit> <tag>
  
  === global params ===
  
  None
  Some("")
  Some("z3.log")
  
  === context params ===
  
  
  === stats ===
  
  stats:
  (:max-memory   <mem>
   :memory       <mem>
   :num-allocs   <n>
   :rlimit-count 1)
  0 num allocs: <n>
  1 rlimit count: 1
  2 max memory: <mem>
  3 memory: <mem>
  alloc size: <n>
  
  === error signaling ===
  
  successfully got expected exception
  V "<version>"
  M "before error"
  R
  P <ptr>
  U 3
  C 436
  M "caught error"
  
  
  === ast_vectors ===
  
  [1]
   (ast-vector
    1)
  [2]
   (ast-vector
    2)
  [2; 3]
   (ast-vector
    2
    3)
  [2]
   (ast-vector
    2)
  [1; 2; 3]
   (ast-vector
    1
    2
    3)
  [2]
   (ast-vector
    2)
  
  === ast_maps ===
  
  3 [(4, 5); (0, 1); (2, 3)]
   (ast-map
    (4
     5)
    (0
     1)
    (2
     3))
  true
  2 [(4, 5); (0, 1)]
   (ast-map
    (4
     5)
    (0
     1))
  false
  0
  []
   (ast-map)
  
  === params and param_descrs ===
  
  (proof, smtlib2_compliant, memory_high_watermark_mb, stats, timeout, dump_models, model_validate, model, debug_ref_count, verbose, warning, memory_max_size, memory_high_watermark, encoding, suppress_platform_verbose, trace, ctrl_c, trace_file_name, well_sorted_check, rlimit, unsat_core, dot_proof_file, type_check, auto_config, memory_max_alloc_count)
  bool
  uint
  25 (params proof true memory_high_watermark_mb 4294967295 memory_max_alloc_count 4294967295 memory_max_size 0 double_param 3.14 symbol_param symbol_value)
  proof proof generation, it must be enabled when the Z3 context is created
  
  === smtlib parser ===
  
  
  ; name
  (set-info :status sat)
  (set-logic QF_UF)
  ; attributes
  (declare-sort free 0)
  (declare-fun k () free)
  (declare-fun f (free) Bool)
  (assert
   (= k k))
  (assert
   (f k))
  (check-sat)
  
  
  [(= k k); (f k)]
   (ast-vector
    (= k k)
    (f k))
  [(= k k); (f k)]
   (ast-vector
    (= k k)
    (f k))
  sat
  
  [(= k k); (f k)]
   (ast-vector
    (= k k)
    (f k))
  [(= k k); (f k)]
   (ast-vector
    (= k k)
    (f k))
  















