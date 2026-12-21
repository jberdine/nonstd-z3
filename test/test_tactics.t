Test Z3 tactics, goals, probes, simplifier

  $ ./test_tactics.exe
  
  === simplifier ===
  
  Real Real Real
  0.0
    Real Real Real
    true true 1 true false true
    ast: 0.0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 double: 0.000000 numerator: 0 denominator: 1 binary: 0 string: 0 decimal: 0
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 0 Int 0) () Real)
    
  0.0
    Real Real Real
    true true 1 true false true
    ast: 0.0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 double: 0.000000 numerator: 0 denominator: 1 binary: 0 string: 0 decimal: 0
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 0 Int 0) () Real)
    
  (/ 2.0 3.0)
    Real Real Real
    true true 1 true false true
    ast: (/ 2.0 3.0) int: - uint: - int64: - uint64: - rational int64: 2/3 double: 0.666667 numerator: 2 denominator: 3 string: 2/3 decimal: 0.6666666666?
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 2/3 Int 0) () Real)
    
  (/ 2.0 3.0)
    Real Real Real
    true true 1 true false true
    ast: (/ 2.0 3.0) int: - uint: - int64: - uint64: - rational int64: 2/3 double: 0.666667 numerator: 2 denominator: 3 string: 2/3 decimal: 0.6666666666?
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 2/3 Int 0) () Real)
    
  2.0
    Real Real Real
    true true 1 true false true
    ast: 2.0 int: 2 uint: 2 int64: 2 uint64: 2 rational int64: 2/1 double: 2.000000 numerator: 2 denominator: 1 binary: 10 string: 2 decimal: 2
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 2 Int 0) () Real)
    
  true
    Bool Bool Bool
    true true 1 false false true
    (declare-fun true () Bool): true (declare-fun true () () Bool) ()
    
  algebraic_number_evaluator (bool) simplify/evaluate expressions containing (algebraic) irrational numbers. (default: true)
  arith_ineq_lhs (bool) rewrite inequalities so that right-hand-side is a constant. (default: false)
  arith_lhs (bool) all monomials are moved to the left-hand-side, and the right-hand-side is just a constant. (default: false)
  bit2bool (bool) try to convert bit-vector terms of size 1 into Boolean terms (default: true)
  blast_distinct (bool) expand a distinct predicate into a quadratic number of disequalities (default: false)
  blast_distinct_threshold (unsigned int) when blast_distinct is true, only distinct expressions with less than this number of arguments are blasted (default: 4294967295)
  blast_eq_value (bool) blast (some) Bit-vector equalities into bits (default: false)
  blast_select_store (bool) eagerly replace all (select (store ..) ..) term by an if-then-else term (default: false)
  bv_extract_prop (bool) attempt to partially propagate extraction inwards (default: false)
  bv_ineq_consistency_test_max (unsigned int) max size of conjunctions on which to perform consistency test based on inequalities on bitvectors. (default: 0)
  bv_ite2id (bool) rewrite ite that can be simplified to identity (default: false)
  bv_le2extract (bool) disassemble bvule to extract (default: true)
  bv_le_extra (bool) additional bu_(u/s)le simplifications (default: false)
  bv_not_simpl (bool) apply simplifications for bvnot (default: false)
  bv_sort_ac (bool) sort the arguments of all AC operators (default: true)
  cache_all (bool) cache all intermediate results. (default: false)
  elim_and (bool) conjunctions are rewritten using negation and disjunctions (default: false)
  elim_ite (bool) eliminate ite in favor of and/or (default: true)
  elim_rem (bool) replace (rem x y) with (ite (>= y 0) (mod x y) (- (mod x y))). (default: false)
  elim_sign_ext (bool) expand sign-ext operator using concat and extract (default: true)
  elim_to_real (bool) eliminate to_real from arithmetic predicates that contain only integers. (default: false)
  enable_der (bool) enable destructive equality resolution to quantifiers. (default: true)
  eq2ineq (bool) expand equalities into two inequalities (default: false)
  expand_nested_stores (bool) replace nested stores by a lambda expression (default: false)
  expand_power (bool) expand (^ t k) into (* t ... t) if  1 < k <= max_degree. (default: false)
  expand_select_ite (bool) expand select over ite expressions (default: false)
  expand_select_store (bool) conservatively replace a (select (store ...) ...) term by an if-then-else term (default: false)
  expand_store_eq (bool) reduce (store ...) = (store ...) with a common base into selects (default: false)
  expand_tan (bool) replace (tan x) with (/ (sin x) (cos x)). (default: false)
  flat (bool) create nary applications for +,*,bvadd,bvmul,bvand,bvor,bvxor (default: true)
  flat_and_or (bool) create nary applications for and,or (default: true)
  gcd_rounding (bool) use gcd rounding on integer arithmetic atoms. (default: false)
  hi_div0 (bool) use the 'hardware interpretation' for division by zero (for bit-vector terms) (default: true)
  hoist_ite (bool) hoist shared summands under ite expressions (default: false)
  hoist_mul (bool) hoist multiplication over summation to minimize number of multiplications (default: false)
  ignore_patterns_on_ground_qbody (bool) ignores patterns on quantifiers that don't mention their bound variables. (default: true)
  ite_extra_rules (bool) extra ite simplifications, these additional simplifications may reduce size locally but increase globally (default: true)
  local_ctx (bool) perform local (i.e., cheap) context simplifications (default: false)
  local_ctx_limit (unsigned int) limit for applying local context simplifier (default: 4294967295)
  max_degree (unsigned int) max degree of algebraic numbers (and power operators) processed by simplifier. (default: 64)
  max_memory (unsigned int) maximum amount of memory in megabytes (default: 4294967295)
  max_recfun_unfoldings (unsigned int) maximum number of recursive function unfoldings when simplifying a term. Applications beyond the limit are not unfolded by the simplifier. (default: 100000)
  max_steps (unsigned int) maximum number of steps (default: 4294967295)
  mul2concat (bool) replace multiplication by a power of two into a concatenation (default: false)
  mul_to_power (bool) collpase (* t ... t) into (^ t k), it is ignored if expand_power is true. (default: false)
  pull_cheap_ite (bool) pull if-then-else terms when cheap. (default: false)
  push_ite_arith (bool) push if-then-else over arithmetic terms. (default: false)
  push_ite_bv (bool) push if-then-else over bit-vector terms. (default: false)
  push_to_real (bool) distribute to_real over * and +. (default: true)
  rewrite_patterns (bool) rewrite patterns. (default: false)
  som (bool) put polynomials in sum-of-monomials form (default: false)
  som_blowup (unsigned int) maximum increase of monomials generated when putting a polynomial in sum-of-monomials normal form (default: 10)
  sort_disjunctions (bool) sort subterms in disjunctions (default: true)
  sort_store (bool) sort nested stores when the indices are known to be different (default: false)
  sort_sums (bool) sort the arguments of + application. (default: false)
  split_concat_eq (bool) split equalities of the form (= (concat t1 t2) t3) (default: false)
  unfold_recursive_functions (bool) apply simplification recursively on recursive functions. (default: false)
  
  (ite_extra_rules, flat, flat_and_or, sort_disjunctions, elim_and, elim_ite, local_ctx, local_ctx_limit, blast_distinct, blast_distinct_threshold, som, som_blowup, hoist_mul, hoist_ite, algebraic_number_evaluator, mul_to_power, expand_power, expand_tan, max_degree, sort_sums, gcd_rounding, arith_lhs, arith_ineq_lhs, elim_to_real, push_to_real, eq2ineq, elim_rem, split_concat_eq, bit2bool, blast_eq_value, elim_sign_ext, hi_div0, mul2concat, bv_sort_ac, bv_extract_prop, bv_not_simpl, bv_ite2id, bv_le_extra, bv_le2extract, expand_select_store, blast_select_store, expand_nested_stores, expand_select_ite, expand_store_eq, sort_store, max_memory, max_steps, push_ite_arith, push_ite_bv, pull_cheap_ite, bv_ineq_consistency_test_max, unfold_recursive_functions, max_recfun_unfoldings, cache_all, enable_der, rewrite_patterns, ignore_patterns_on_ground_qbody)
  
  (distinct x!2 y!1 z!0)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun distinct (Int Int Int) Bool): distinct
    (declare-fun distinct () (Int Int Int) Bool) (x!2, y!1, z!0)
    
  (distinct x!2 y!1 z!0)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun distinct (Int Int Int) Bool): distinct
    (declare-fun distinct () (Int Int Int) Bool) (x!2, y!1, z!0)
    
  (and (not (= x!2 y!1)) (not (= x!2 z!0)) (not (= y!1 z!0)))
    Bool Bool Bool
    true true 4 false false true
    (declare-fun and (Bool Bool) Bool): and
    (declare-fun and () (Bool Bool) Bool)
    ((not (= x!2 y!1)), (not (= x!2 z!0)), (not (= y!1 z!0)))
    
  
  === modifiers ===
  
  (f!0 h k)
    free free free
    true true 2 false false true
    (declare-fun f!0 (free free) free): uninterpreted
    (declare-fun f!0 () (free free) free) (h, k)
    
  (f!0 i j)
    free free free
    true true 2 false false true
    (declare-fun f!0 (free free) free): uninterpreted
    (declare-fun f!0 () (free free) free) (i, j)
    
  (f!0 i j)
    free free free
    true true 2 false false true
    (declare-fun f!0 (free free) free): uninterpreted
    (declare-fun f!0 () (free free) free) (i, j)
    
  (:var 0)
    free free free
    true false 1 false false false
    var 0
    
  h
    free free free
    true true 1 false false true
    (declare-fun h () free): uninterpreted (declare-fun h () () free) ()
    
  h
    free free free
    true true 1 false false true
    (declare-fun h () free): uninterpreted (declare-fun h () () free) ()
    
  (f!0 h k)
  
  === goals ===
  
  
  (goal)
  (goal
    (= k k)
    (f!0 k))
  precise false false false 0 3
  [(= k k); (f!0 k)]
  ufbv bv ufbv-rewriter quasi-macros macro-finder smt lira lia lra aufnira auflira auflia uflra ufnia qfufbv_ackr qfufbv qfuf qfnra qfnia qflra qflia qfidl qfbv qfauflia qfaufbv nra sls-smt qfbv-sls solver-subsumption euf-completion default qffplra qffpbv qffp fpa2bv ff-unique ff-simplify ff-solve ff-sat ff2bv smtfd pqffd qffd tseitin-cnf-core tseitin-cnf symmetry-reduce split-clause special-relations solve-eqs elim-and simplify reduce-args2 reduce-args propagate-values propagate-values2 pb-preprocess occf nnf snf injectivity fold-unfold elim-predicates elim-uncnstr elim-uncnstr2 elim-term-ite dom-simplify distribute-forall der demodulator ctx-simplify collect-statistics cofactor-term-ite blast-term-ite max-bv-sharing elim-small-bv dt2bv bvarray2uf bv-slice reduce-bv-size bv-divrem-bounds bv-canonical-sums propagate-bv-bounds2 propagate-bv-bounds bv_bound_chk bv1-blast bit-blast recover-01 purify-arith propagate-ineqs pb2bv normalize-bounds nla2bv lia2pb lia2card fm fix-dl-var factor eq2bv diff-neq degree-shift card2bv add-bounds aig unit-subsume-simplify psmt ctx-solver-simplify sat-preprocess sat psat qe_rec qe2 qsat qe nlqsat qfnra-nlsat nlsat horn-simplify horn subpaving qe-light ackermannize_bv fail-if-undecided fail skip
  put goal in negation normal form.
  (max_memory, sk_hack, mode, ignore_labels)
  ignore_labels (bool) remove/ignore labels in the input formula, this option is ignored if proofs are enabled (default: false)
  max_memory (unsigned int) maximum amount of memory in megabytes (default: 4294967295)
  mode (symbol) NNF translation mode: skolem (skolem normal form), quantifiers (skolem normal form + quantifiers in NNF), full (default: skolem)
  sk_hack (bool) hack for VCC (default: false)
  
  euf-completion special-relations solve-eqs reduce-args propagate-values injectivity fold-unfold elim-predicates elim-unconstrained dom-simplify distribute-forall der demodulator cofactor-term-ite blast-term-ite bvarray2uf bv-slice bv-divrem-bounds bv-canonical-sums propagate-bv-bounds propagate-ineqs factor card2bv refine-injectivity ng-push-app-ite ng-push-app-ite-conservative push-app-ite push-app-ite-conservative pull-nested-quantifiers max-bv-sharing elim-term-ite cheap-fourier-motzkin bit2int seq-regular recfun-finder randomizer leibniz-instantiation lambda-macros bv1-blast bit-blast ff-simplify ff-wires ff-zero-test ff-disjunctive simplify qe-light
  solve for variables.
  (solve_eqs_max_occs, theory_solver, ite_solver, context_solve, eliminate_mod, solve_eqs.max_occs, solve_eqs.context_solve, solve_eqs.theory_solver, solve_eqs.ite_solver)
  context_solve (bool) solve equalities under disjunctions. (default: false)
  eliminate_mod (bool) eliminate modulus from equations (default: true)
  ite_solver (bool) use if-then-else solver. (default: true)
  solve_eqs.context_solve (bool) solve equalities within disjunctions. (default: true)
  solve_eqs.ite_solver (bool) use if-then-else solvers. (default: true)
  solve_eqs.max_occs (unsigned int) maximum number of occurrences for considering a variable for gaussian eliminations. (default: 4294967295)
  solve_eqs.theory_solver (bool) use theory solvers. (default: true)
  solve_eqs_max_occs (unsigned int) (default: infty) maximum number of occurrences for considering a variable for gaussian eliminations. (default: 4294967295)
  theory_solver (bool) theory solvers. (default: true)
  
  is-quasi-pb is-qffplra is-qffpbv is-qffp is-qfbv-eq is-qfufnra is-lira is-lra is-lia is-nira is-nra is-nia is-qfnra is-qfnia is-ilp is-qflira is-qflra is-qfauflia is-qflia arith-avg-bw arith-max-bw arith-avg-deg arith-max-deg is-pb is-unbounded ackr-bound-probe is-qfaufbv is-qfbv is-propositional has-patterns has-quantifiers produce-unsat-cores produce-model produce-proofs num-bv-consts num-arith-consts num-bool-consts num-consts num-exprs size depth memory
  true if the goal is in propositional logic.
  1.000000
  (max_memory, ite_extra, learned, phase, phase.sticky, search.unsat.conflicts, search.sat.conflicts, rephase.base, reorder.base, reorder.itau, reorder.activity_scale, propagate.prefetch, restart, restart.initial, restart.max, restart.fast, restart.factor, restart.margin, restart.emafastglue, restart.emaslowglue, variable_decay, inprocess.max, inprocess.out, branching.heuristic, branching.stale_lowest, branching.anti_exploration, random_freq, random_seed, burst_search, enable_pre_simplify, max_conflicts, gc, gc.initial, gc.increment, gc.small_lbd, gc.k, gc.burst, gc.defrag, simplify.delay, force_cleanup, minimize_lemmas, dyn_sub_res, core.minimize, core.minimize_partial, backtrack.scopes, backtrack.conflicts, threads, dimacs.core, drat.disable, smt, smt.proof.check, drat.file, drat.binary, drat.check_unsat, drat.check_sat, drat.activity, cardinality.solver, pb.solver, pb.min_arity, cardinality.encoding, pb.resolve, pb.lemma_format, euf, ddfw_search, ddfw.init_clause_weight, ddfw.use_reward_pct, ddfw.restart_base, ddfw.reinit_base, ddfw.threads, prob_search, local_search, local_search_threads, local_search_mode, local_search_dbg_flips, anf, anf.delay, anf.exlin, lookahead.cube.cutoff, lookahead.cube.fraction, lookahead.cube.depth, lookahead.cube.freevars, lookahead.cube.psat.var_exp, lookahead.cube.psat.clause_base, lookahead.cube.psat.trigger, lookahead.preselect, lookahead_simplify, lookahead_scores, lookahead.double, lookahead.use_learned, lookahead_simplify.bca, lookahead.global_autarky, lookahead.delta_fraction, lookahead.reward, bce, abce, cce, ate, acce, bce_at, bca, bce_delay, retain_blocked_clauses, blocked_clause_limit, override_incremental, resolution.limit, resolution.occ_cutoff, resolution.occ_cutoff_range1, resolution.occ_cutoff_range2, resolution.occ_cutoff_range3, resolution.lit_cutoff_range1, resolution.lit_cutoff_range2, resolution.lit_cutoff_range3, resolution.cls_cutoff1, resolution.cls_cutoff2, elim_vars, probing, probing_limit, probing_cache, probing_cache_limit, probing_binary, subsumption, subsumption.limit, asymm_branch, asymm_branch.rounds, asymm_branch.delay, asymm_branch.sampled, asymm_branch.limit, asymm_branch.all, scc, scc.tr, fail_if_inconclusive, preprocess, finite_set.reuse_witness, ff.unique, ff.unique_work, ff.unique_nodes, ff.unique_depth, ff.unique_equalities, ff.root_split, ff.bit_propagation, ff.boolean_split, ff.factor_split, ff.max_factor_splits, ff.batch, ff.sparse_witness, ff.disjunctive_bits, ff.linear_split, ff.basis_bits, ff.compact_matrix, ff.model_search, ff.root_completion, ff.quotient_field, ff.bit_bounds, ff.adaptive_reduction, ff.lazy_matrix, ff.sparse_matrix_reducers, ff.fused_reduction, ff.adaptive_matrix, ff.adaptive_basis, ff.basis_max_bytes, ff.bounded_elimination, ff.sugar_pairs, ff.gm_pairs, ff.div_masks, ff.geobucket, ff.small_coefficients, ff.compact_retry, ff.compact_encoding, ff.basis_cache, ff.max_steps, ff.f4, ff.f4_max_quotient, ff.f4_budget, ff.f4_slice, ff.f4_value_split, ff.f4_short_budget, ff.tiny, ff.tiny_budget, ff.bv_fallback_limit, ff.max_terms, auto_config, logic, relevancy, macro_finder, distribute_forall, recfun_finder, quasi_macros, restricted_quasi_macros, ematching, ho_matching, ho_qmatcher, ho_matching_bound, term_enumeration, phase_selection, phase_caching_on, phase_caching_off, restart_strategy, restart_factor, case_split, case_split_relevant_first, delay_units, delay_units_threshold, elim_unconstrained, solve_eqs, solve_eqs.non_ground, solve_eqs.linear, propagate_values, bound_simplifier, pull_nested_quantifiers, refine_inj_axioms, candidate_models, cube_depth, threads.max_conflicts, threads.cube_frequency, mbqi, mbqi.max_cexs, mbqi.max_cexs_incr, mbqi.max_iterations, mbqi.trace, mbqi.force_template, mbqi.id, q.lift_ite, q.lite, qi.profile, qi.profile_freq, qi.max_instances, qi.persist_instances, qi.max_persistent_instances, qi.eager_threshold, qi.lazy_threshold, qi.cost, qi.max_multi_patterns, qi.update_generation, qi.quick_checker, induction, bv.reflect, bv.enable_int2bv, bv.watch_diseq, bv.delay, bv.size_reduce, bv.solver, arith.random_initial_value, arith.solver, arith.nl, arith.nl.nra, arith.nl.nra_check_assignment, arith.nl.nra_check_assignment_max_fail, arith.nl.transcendental, arith.nl.transcendental_tolerance, arith.nl.branching, arith.nl.expensive_patching, arith.nl.rounds, arith.nl.order, arith.nl.order.binomial_sign, arith.nl.expp, arith.nl.tangents, arith.nl.tangents.box_corners, arith.nl.horner, arith.nl.horner_subs_fixed, arith.nl.horner_frequency, arith.nl.horner_row_length_limit, arith.nl.grobner_row_length_limit, arith.nl.grobner_frequency, arith.nl.grobner, arith.nl.grobner_eqs_growth, arith.nl.grobner_expr_size_growth, arith.nl.grobner_expr_degree_growth, arith.nl.grobner_max_simplified, arith.nl.grobner_cnfl_to_report, arith.nl.grobner_propagate_quotients, arith.nl.grobner_gcd_test, arith.nl.grobner_exp_delay, arith.nl.grobner_adaptive, arith.nl.gr_q, arith.nl.grobner_subs_fixed, arith.nl.grobner_expand_terms, arith.nl.grobner_perfect_squares, arith.nl.monomial_sandwich, arith.nl.monomial_sandwich.max_fanout, arith.nl.monomial_binomial_sign, arith.nl.reduce_pseudo_linear, arith.nl.delay, arith.nl.propagate_linear_monomials, arith.nl.linearize_violated_monomials, arith.nl.optimize_bounds, arith.nl.optimize_bounds_lp_max_vars, arith.nl.cross_nested, arith.nl.log, arith.propagate_eqs, arith.epsilon, arith.propagation_mode, arith.branch_cut_ratio, arith.int_eq_branch, arith.ignore_int, arith.dump_lemmas, arith.dump_bound_lemmas, arith.greatest_error_pivot, arith.eager_eq_axioms, arith.auto_config_simplex, arith.rep_freq, arith.min, arith.print_stats, arith.validate, arith.simplex_strategy, arith.enable_hnf, arith.bprop_on_pivoted_rows, arith.print_ext_var_names, pb.conflict_frequency, pb.learn_complements, up.persist_clauses, array.weak, array.extensional, clause_proof, dack, dack.eq, dack.factor, dack.gc, dack.gc_inv_decay, dack.threshold, theory_case_split, string_solver, seq.regular, seq.regular_max_steps, core.validate, seq.eq_approx, seq.power_trichotomy, seq.mem_parikh, seq.monadic_leaf, seq.monadic_leaf_budget, seq.monadic_leaf_root, seq.monadic_leaf_root_period, seq.monadic_leaf_budget_root, seq.regex_precheck, seq.mem_monadic_endgame, seq.block_compression, seq.regex_budget, seq.regex_transition_mode, seq.regex_orientation, seq.regex_split, theory_aware_branching, sls.enable, sls.parallel, core.extend_patterns, core.extend_patterns.max_distance, core.extend_nonlocal_patterns, lemma_gc_strategy, dt_lazy_splits, qsat_use_qel, sk_hack, mode, ignore_labels)
  (goals
  (goal
    (f!0 k))
  )
  (goal
    (f!0 k))
  (goals
  (goal
    (f!0 k))
  )
  (goal
    (f!0 k))
  (goal
    (= k k)
    (f!0 k))
  precise false false false 0 3
  [(= k k); (f!0 k)]
  (goal)
  precise false false true 0 0
  []
  (goal
    (= k k)
    (f!0 k))
  precise false false false 0 3
  [(= k k); (f!0 k)]
  
  p cnf 2 2
  1 0
  2 0
  c 1 =
  c 2 f!0
  
  === tactics ===
  
  apply_result: (goals
  (goal
    (not (<= b!1 13))
    (not (<= c!2 b!1)))
  )
  is_sat: true
  goal is_sat: false  is_unsat: false
  subgoal is_sat: false  is_unsat: false
  subgoal model:
  b!1 -> 14
  c!2 -> 15
  goal model:
  b!1 -> 0
  a!0 -> (- 3)
  goal model:
  b!1 -> 14
  c!2 -> 15
  a!0 -> 11
  
