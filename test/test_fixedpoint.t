Test Z3 fixedpoint (Horn clause solving)

  $ ./test_fixedpoint.exe
  
  === fixedpoint ===
  
  
  (:max-memory 16.36
   :memory     16.36
   :num-allocs 1855)
  0 num allocs: 1855
  1 max memory: 16.360000
  2 memory: 16.360000
  bmc.linear_unrolling_depth (unsigned int) Maximal level to explore (default: 4294967295)
  ctrl_c (bool) enable interrupts from ctrl-c (default: true)
  datalog.all_or_nothing_deltas (bool) compile rules so that it is enough for the delta relation in union and widening operations to determine only whether the updated relation was modified or not (default: false)
  datalog.check_relation (symbol) name of default relation to check. operations on the default relation will be verified using SMT solving (default: null)
  datalog.compile_with_widening (bool) widening will be used to compile recursive rules (default: false)
  datalog.dbg_fpr_nonempty_relation_signature (bool) if true, finite_product_relation will attempt to avoid creating inner relation with empty signature by putting in half of the table columns, if it would have been empty otherwise (default: false)
  datalog.default_relation (symbol) default relation implementation: external_relation, pentagon (default: pentagon)
  datalog.default_table (symbol) default table implementation: sparse, hashtable, bitvector, interval (default: sparse)
  datalog.default_table_checked (bool) if true, the default table will be default_table inside a wrapper that checks that its results are the same as of default_table_checker table (default: false)
  datalog.default_table_checker (symbol) see default_table_checked (default: null)
  datalog.explanations_on_relation_level (bool) if true, explanations are generated as history of each relation, rather than per fact (generate_explanations must be set to true for this option to have any effect) (default: false)
  datalog.generate_explanations (bool) produce explanations for produced facts when using the datalog engine (default: false)
  datalog.initial_restart_timeout (unsigned int) length of saturation run before the first restart (in ms), zero means no restarts (default: 0)
  datalog.magic_sets_for_queries (bool) magic set transformation will be used for queries (default: false)
  datalog.output_profile (bool) determines whether profile information should be output when outputting Datalog rules or instructions (default: false)
  datalog.print.tuples (bool) determines whether tuples for output predicates should be output (default: true)
  datalog.profile_timeout_milliseconds (unsigned int) instructions and rules that took less than the threshold will not be printed when printed the instruction/rule list (default: 0)
  datalog.similarity_compressor (bool) rules that differ only in values of constants will be merged into a single rule (default: true)
  datalog.similarity_compressor_threshold (unsigned int) if similarity_compressor is on, this value determines how many similar rules there must be in order for them to be merged (default: 11)
  datalog.subsumption (bool) if true, removes/filters predicates with total transitions (default: true)
  datalog.timeout (unsigned int) Time limit used for saturation (default: 0)
  datalog.unbound_compressor (bool) auxiliary relations will be introduced to avoid unbound variables in rule heads (default: true)
  datalog.use_map_names (bool) use names from map files when displaying tuples (default: true)
  engine (symbol) Select: auto-config, datalog, bmc, spacer (default: auto-config)
  generate_proof_trace (bool) trace for 'sat' answer as proof object (default: false)
  print_aig (symbol) Dump clauses in AIG text format (AAG) to the given file name
  print_answer (bool) print answer instance(s) to query (default: false)
  print_boogie_certificate (bool) print certificate for reachability or non-reachability using a format understood by Boogie (default: false)
  print_certificate (bool) print certificate for reachability or non-reachability (default: false)
  print_fixedpoint_extensions (bool) use SMT-LIB2 fixedpoint extensions, instead of pure SMT2, when printing rules (default: true)
  print_low_level_smt2 (bool) use (faster) low-level SMT2 printer (the printer is scalable but the result may not be as readable) (default: false)
  print_statistics (bool) print statistics (default: false)
  print_with_variable_declarations (bool) use variable declarations when displaying rules (instead of attempting to use original names) (default: true)
  rlimit (unsigned int) deterministic resource limit (0 means no limit) (default: 0)
  spacer.arith.solver (unsigned int) arithmetic solver: 0 - no solver, 1 - bellman-ford based solver (diff. logic only), 2 - simplex based solver, 3 - floyd-warshall based solver (diff. logic only) and no theory combination 4 - utvpi, 5 - infinitary lra, 6 - lra solver (default: 2)
  spacer.blast_term_ite_inflation (unsigned int) Maximum inflation for non-Boolean ite-terms expansion: 0 (none), k (multiplicative) (default: 3)
  spacer.ctp (bool) Enable counterexample-to-pushing (default: true)
  spacer.dump_benchmarks (bool) Dump SMT queries as benchmarks (default: false)
  spacer.dump_threshold (double) Threshold in seconds on dumping benchmarks (default: 5.0)
  spacer.elim_aux (bool) Eliminate auxiliary variables in reachability facts (default: true)
  spacer.eq_prop (bool) Enable equality and bound propagation in arithmetic (default: true)
  spacer.expand_bnd (bool) Enable expand-bound lemma generalization (default: false)
  spacer.gg.concretize (bool) Enable global guidance concretize (default: true)
  spacer.gg.conjecture (bool) Enable global guidance conjecture (default: true)
  spacer.gg.subsume (bool) Enable global guidance subsume (default: true)
  spacer.global (bool) Enable global guidance (default: false)
  spacer.gpdr (bool) Use GPDR solving strategy for non-linear CHC (default: false)
  spacer.gpdr.bfs (bool) Use BFS exploration strategy for expanding model search (default: true)
  spacer.ground_pobs (bool) Ground pobs by using values from a model (default: true)
  spacer.iuc (unsigned int) 0 = use old implementation of unsat-core-generation, 1 = use new implementation of IUC generation, 2 = use new implementation of IUC + min-cut optimization (default: 1)
  spacer.iuc.arith (unsigned int) 0 = use simple Farkas plugin, 1 = use simple Farkas plugin with constant from other partition (like old unsat-core-generation),2 = use Gaussian elimination optimization (broken), 3 = use additive IUC plugin (default: 1)
  spacer.iuc.debug_proof (bool) prints proof used by unsat-core-learner for debugging purposes (debugging) (default: false)
  spacer.iuc.old_hyp_reducer (bool) use old hyp reducer instead of new implementation, for debugging only (default: false)
  spacer.iuc.print_farkas_stats (bool) prints for each proof how many Farkas lemmas it contains and how many of these participate in the cut (for debugging) (default: false)
  spacer.iuc.split_farkas_literals (bool) Split Farkas literals (default: false)
  spacer.keep_proxy (bool) keep proxy variables (internal parameter) (default: true)
  spacer.logic (symbol) SMT-LIB logic to configure internal SMT solvers
  spacer.max_level (unsigned int) Maximum level to explore (default: 4294967295)
  spacer.max_num_contexts (unsigned int) maximal number of contexts to create (default: 500)
  spacer.mbqi (bool) Enable mbqi (default: true)
  spacer.min_level (unsigned int) Minimal level to explore (default: 0)
  spacer.native_mbp (bool) Use native mbp of Z3 (default: true)
  spacer.order_children (unsigned int) SPACER: order of enqueuing children in non-linear rules : 0 (original), 1 (reverse), 2 (random) (default: 0)
  spacer.p3.share_invariants (bool) Share invariants lemmas (default: false)
  spacer.p3.share_lemmas (bool) Share frame lemmas (default: false)
  spacer.propagate (bool) Enable propagate/pushing phase (default: true)
  spacer.push_pob (bool) push blocked pobs to higher level (default: false)
  spacer.push_pob_max_depth (unsigned int) Maximum depth at which push_pob is enabled (default: 4294967295)
  spacer.q3 (bool) Allow quantified lemmas in frames (default: true)
  spacer.q3.instantiate (bool) Instantiate quantified lemmas (default: true)
  spacer.q3.qgen.normalize (bool) normalize cube before quantified generalization (default: true)
  spacer.q3.use_qgen (bool) use quantified lemma generalizer (default: false)
  spacer.random_seed (unsigned int) Random seed to be used by SMT solver (default: 0)
  spacer.reach_dnf (bool) Restrict reachability facts to DNF (default: true)
  spacer.reset_pob_queue (bool) SPACER: reset pob obligation queue when entering a new level (default: true)
  spacer.restart_initial_threshold (unsigned int) Initial threshold for restarts (default: 10)
  spacer.restarts (bool) Enable resetting obligation queue (default: false)
  spacer.simplify_lemmas_post (bool) simplify derived lemmas after inductive propagation (default: false)
  spacer.simplify_lemmas_pre (bool) simplify derived lemmas before inductive propagation (default: false)
  spacer.simplify_pob (bool) simplify pobs by removing redundant constraints (default: false)
  spacer.trace_file (symbol) Log file for progress events
  spacer.use_array_eq_generalizer (bool) SPACER: attempt to generalize lemmas with array equalities (default: true)
  spacer.use_bg_invs (bool) Enable external background invariants (default: false)
  spacer.use_derivations (bool) SPACER: using derivation mechanism to cache intermediate results for non-linear rules (default: true)
  spacer.use_euf_gen (bool) Generalize lemmas and pobs using implied equalities (default: false)
  spacer.use_inc_clause (bool) Use incremental clause to represent trans (default: true)
  spacer.use_inductive_generalizer (bool) generalize lemmas using induction strengthening (default: true)
  spacer.use_iuc (bool) Enable Interpolating Unsat Core(IUC) for lemma generalization (default: true)
  spacer.use_lemma_as_cti (bool) SPACER: use a lemma instead of a CTI in flexible_trace (default: false)
  spacer.use_lim_num_gen (bool) Enable limit numbers generalizer to get smaller numbers (default: false)
  spacer.validate_lemmas (bool) Validate each lemma after generalization (default: false)
  spacer.weak_abs (bool) Weak abstraction (default: true)
  tab.selection (symbol) selection method for tabular strategy: weight (default), first, var-use (default: weight)
  timeout (unsigned int) (default: infty) timeout in milliseconds. (default: 4294967295)
  validate (bool) validate result (by proof checking or model checking) (default: false)
  xform.array_blast (bool) try to eliminate local array terms using Ackermannization -- some array terms may remain (default: false)
  xform.array_blast_full (bool) eliminate all local array variables by QE (default: false)
  xform.bit_blast (bool) bit-blast bit-vectors (default: false)
  xform.coalesce_rules (bool) coalesce rules (default: false)
  xform.coi (bool) use cone of influence simplification (default: true)
  xform.compress_unbound (bool) compress tails with unbound variables (default: true)
  xform.elim_term_ite (bool) Eliminate term-ite expressions (default: false)
  xform.elim_term_ite.inflation (unsigned int) Maximum inflation for non-Boolean ite-terms blasting: 0 (none), k (multiplicative) (default: 3)
  xform.fix_unbound_vars (bool) fix unbound variables in tail (default: false)
  xform.inline_eager (bool) try eager inlining of rules (default: true)
  xform.inline_linear (bool) try linear inlining method (default: true)
  xform.inline_linear_branch (bool) try linear inlining method with potential expansion (default: false)
  xform.instantiate_arrays (bool) Transforms P(a) into P(i, a[i] a) (default: false)
  xform.instantiate_arrays.enforce (bool) Transforms P(a) into P(i, a[i]), discards a from predicate (default: false)
  xform.instantiate_arrays.nb_quantifier (unsigned int) Gives the number of quantifiers per array (default: 1)
  xform.instantiate_arrays.slice_technique (symbol) <no-slicing>=> GetId(i) = i, <smash> => GetId(i) = true (default: no-slicing)
  xform.instantiate_quantifiers (bool) instantiate quantified Horn clauses using E-matching heuristic (default: false)
  xform.magic (bool) perform symbolic magic set transformation (default: false)
  xform.quantify_arrays (bool) create quantified Horn clauses from clauses with arrays (default: false)
  xform.scale (bool) add scaling variable to linear real arithmetic clauses (default: false)
  xform.slice (bool) simplify clause set using slicing (default: true)
  xform.subsumption_checker (bool) Enable subsumption checker (no support for model conversion) (default: true)
  xform.tail_simplifier_pve (bool) propagate_variable_equivalences (default: true)
  xform.transform_arrays (bool) Rewrites arrays equalities and applies select over store (default: false)
  xform.unfold_rules (unsigned int) unfold rules statically using iterative squaring (default: 0)
  
  (engine, rlimit, datalog.default_table, datalog.default_relation, datalog.generate_explanations, datalog.use_map_names, datalog.magic_sets_for_queries, datalog.explanations_on_relation_level, datalog.unbound_compressor, datalog.similarity_compressor, datalog.similarity_compressor_threshold, datalog.all_or_nothing_deltas, datalog.compile_with_widening, datalog.default_table_checked, datalog.default_table_checker, datalog.check_relation, datalog.initial_restart_timeout, datalog.timeout, datalog.output_profile, datalog.print.tuples, datalog.profile_timeout_milliseconds, datalog.dbg_fpr_nonempty_relation_signature, datalog.subsumption, generate_proof_trace, spacer.push_pob, spacer.push_pob_max_depth, validate, spacer.simplify_lemmas_pre, spacer.simplify_lemmas_post, spacer.use_inductive_generalizer, spacer.max_num_contexts, print_fixedpoint_extensions, print_low_level_smt2, print_with_variable_declarations, print_answer, print_certificate, print_boogie_certificate, print_aig, print_statistics, tab.selection, xform.bit_blast, xform.magic, xform.scale, xform.inline_linear, xform.inline_eager, xform.inline_linear_branch, xform.compress_unbound, xform.fix_unbound_vars, xform.unfold_rules, xform.slice, spacer.use_euf_gen, xform.transform_arrays, xform.instantiate_arrays, xform.instantiate_arrays.enforce, xform.instantiate_arrays.nb_quantifier, xform.instantiate_arrays.slice_technique, xform.quantify_arrays, xform.instantiate_quantifiers, xform.coalesce_rules, xform.tail_simplifier_pve, xform.subsumption_checker, xform.coi, spacer.order_children, spacer.use_lemma_as_cti, spacer.reset_pob_queue, spacer.use_array_eq_generalizer, spacer.use_derivations, xform.array_blast, xform.array_blast_full, xform.elim_term_ite, xform.elim_term_ite.inflation, spacer.propagate, spacer.max_level, spacer.elim_aux, spacer.blast_term_ite_inflation, spacer.reach_dnf, bmc.linear_unrolling_depth, spacer.iuc.split_farkas_literals, spacer.native_mbp, spacer.eq_prop, spacer.weak_abs, spacer.restarts, spacer.restart_initial_threshold, spacer.random_seed, spacer.mbqi, spacer.keep_proxy, spacer.q3, spacer.q3.instantiate, spacer.q3.use_qgen, spacer.q3.qgen.normalize, spacer.iuc, spacer.iuc.arith, spacer.iuc.old_hyp_reducer, spacer.validate_lemmas, spacer.ground_pobs, spacer.iuc.print_farkas_stats, spacer.iuc.debug_proof, spacer.simplify_pob, spacer.p3.share_lemmas, spacer.p3.share_invariants, spacer.min_level, spacer.trace_file, spacer.ctp, spacer.use_inc_clause, spacer.dump_benchmarks, spacer.dump_threshold, spacer.gpdr, spacer.gpdr.bfs, spacer.use_bg_invs, spacer.use_lim_num_gen, spacer.logic, spacer.arith.solver, spacer.global, spacer.gg.concretize, spacer.gg.conjecture, spacer.gg.subsume, spacer.use_iuc, spacer.expand_bnd, timeout, ctrl_c)
  rules: (ast-vector
    (=> b!1 c!2)
    (=> c!2 d!3))
  rules: (ast-vector
    (=> b!1 c!2)
    (=> c!2 d!3)
    b!1)
  SAT
  0
  true
  (mp ((_ hyper-res 0 0) (asserted query!6) query!6)
      (asserted (=> query!6 false))
      false)
  false
  <null>
  (ast-vector
    query!6)
  false
  (declare-rel c!2 ())
  (declare-rel b!1 ())
  (declare-rel d!3 ())
  (rule (! (=> b!1 c!2) :named !4))
  (rule (! (=> c!2 d!3) :named !5))
  (rule b!1)
  (query d!3)
  
  false
  false
  UNKNOWN: ok
  (ast-vector
    d!3)
  asserts: (ast-vector
    a!0)
  true
  (ast-vector
    d!3)
  true
  
