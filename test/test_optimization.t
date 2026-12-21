Test Z3 optimization APIs (optimize, fixedpoint, quantifier elimination)

  $ ./test_optimization.exe
  
  === optimize 1 ===
  
  
  (:max-memory 16.26
   :memory     16.26
   :num-allocs 277)
  0 num allocs: 277
  1 max memory: 16.260000
  2 memory: 16.260000
  arith.auto_config_simplex (bool) force simplex solver in auto_config (default: false)
  arith.bprop_on_pivoted_rows (bool) propagate bounds on rows changed by the pivot operation (default: true)
  arith.branch_cut_ratio (unsigned int) branch/cut ratio for linear integer arithmetic (default: 2)
  arith.dump_bound_lemmas (bool) dump linear solver bounds to files in smt2 format (default: false)
  arith.dump_lemmas (bool) dump arithmetic theory lemmas to files (default: false)
  arith.eager_eq_axioms (bool) eager equality axioms (default: true)
  arith.enable_hnf (bool) enable hnf (Hermite Normal Form) cuts (default: true)
  arith.epsilon (double) initial value of epsilon used for model generation of infinitesimals (default: 1.0)
  arith.greatest_error_pivot (bool) Pivoting strategy (default: false)
  arith.ignore_int (bool) treat integer variables as real (default: false)
  arith.int_eq_branch (bool) branching using derived integer equations (default: false)
  arith.min (bool) minimize cost (default: false)
  arith.nl (bool) (incomplete) nonlinear arithmetic support based on Groebner basis and interval propagation, relevant only if smt.arith.solver=2 (default: true)
  arith.nl.branching (bool) branching on integer variables in non linear clusters (default: true)
  arith.nl.cross_nested (bool) enable cross-nested consistency checking (default: true)
  arith.nl.delay (unsigned int) number of calls to final check before invoking bounded nlsat check (default: 10)
  arith.nl.expensive_patching (bool) use the expensive of monomials (default: false)
  arith.nl.expp (bool) expensive patching (default: false)
  arith.nl.gr_q (unsigned int) grobner's quota (default: 10)
  arith.nl.grobner (bool) run grobner's basis heuristic (default: true)
  arith.nl.grobner_adaptive (bool) scale grobner growth knobs (eqs/size/degree/max_simplified) up on productive runs and down on misses (default: false)
  arith.nl.grobner_cnfl_to_report (unsigned int) grobner's maximum number of conflicts to report (default: 1)
  arith.nl.grobner_eqs_growth (unsigned int) grobner's number of equalities growth  (default: 10)
  arith.nl.grobner_exp_delay (bool) use exponential delay between grobner basis attempts (default: true)
  arith.nl.grobner_expand_terms (bool) expand terms before computing grobner basis (default: true)
  arith.nl.grobner_expr_degree_growth (unsigned int) grobner's maximum expr degree growth (default: 2)
  arith.nl.grobner_expr_size_growth (unsigned int) grobner's maximum expr size growth (default: 2)
  arith.nl.grobner_frequency (unsigned int) grobner's call frequency (default: 4)
  arith.nl.grobner_gcd_test (bool) detect gcd conflicts for polynomial powers x^k - y = 0 (default: true)
  arith.nl.grobner_max_simplified (unsigned int) grobner's maximum number of simplifications (default: 10000)
  arith.nl.grobner_perfect_squares (bool) expand perfect squares with Grobner (default: true)
  arith.nl.grobner_propagate_quotients (bool) detect conflicts x*y + z = 0 where x doesn't divide z (default: true)
  arith.nl.grobner_row_length_limit (unsigned int) row is disregarded by the heuristic if its length is longer than the value (default: 10)
  arith.nl.grobner_subs_fixed (unsigned int) 0 - no subs, 1 - substitute, 2 - substitute fixed zeros only (default: 1)
  arith.nl.horner (bool) run horner's heuristic (default: true)
  arith.nl.horner_frequency (unsigned int) horner's call frequency (default: 4)
  arith.nl.horner_row_length_limit (unsigned int) row is disregarded by the heuristic if its length is longer than the value (default: 10)
  arith.nl.horner_subs_fixed (unsigned int) 0 - no subs, 1 - substitute, 2 - substitute fixed zeros only (default: 2)
  arith.nl.linearize_violated_monomials (bool) in final check, install the defining row m = k*w for violated monomials with at most one non-fixed factor before resorting to case splits and horner/grobner (default: true)
  arith.nl.log (bool) Log lemmas sent to nra solver (default: false)
  arith.nl.monomial_binomial_sign (bool) derive bound on a binomial-monomial factor anchored on the current LP value of the monomial; replaces order_lemma_on_binomial_sign with a deterministic factor bound conditioned on a one-sided snapshot of the monomial value (default: false)
  arith.nl.monomial_sandwich (bool) derive bound on a monomial factor by pairing two LP rows that share the other factor (default: false)
  arith.nl.monomial_sandwich.max_fanout (unsigned int) skip monomial sandwich when the conclusion factor appears in more than this many monomials (0 = no limit) (default: 0)
  arith.nl.nra (bool) call nra_solver when incremental linearization does not produce a lemma, this option is ignored when arith.nl=false, relevant only if smt.arith.solver=6 (default: true)
  arith.nl.nra_check_assignment (bool) call check_assignment in nra_solver to verify current assignment against nlsat constraints (default: true)
  arith.nl.nra_check_assignment_max_fail (unsigned int) maximum consecutive check_assignment failures before disabling it (default: 7)
  arith.nl.optimize_bounds (bool) enable bounds optimization (default: true)
  arith.nl.optimize_bounds_lp_max_vars (unsigned int) skip LP-based nonlinear bounds optimization when the number of candidate monomial variables exceeds this threshold (0 = unlimited) (default: 120)
  arith.nl.order (bool) run order lemmas (default: true)
  arith.nl.order.binomial_sign (bool) run order_lemma_on_binomial_sign; disabling it keeps the structural order-lemma splitting (default: true)
  arith.nl.propagate_linear_monomials (bool) propagate linear monomials (default: true)
  arith.nl.reduce_pseudo_linear (bool) create incremental linearization axioms for pseudo-linear monomials (default: true)
  arith.nl.rounds (unsigned int) threshold for number of (nested) final checks for non linear arithmetic, relevant only if smt.arith.solver=2 (default: 1024)
  arith.nl.tangents (bool) run tangent lemmas (default: true)
  arith.nl.tangents.box_corners (bool) choose tangent-plane points at the bound-box corners instead of the model-centered val(x) +/- delta; produces the McCormick under/over envelope and is deterministic and snapshot-independent (default: false)
  arith.nl.transcendental (bool) delta-check transcendental function applications (sin/cos/tan/asin/acos/atan/sinh/cosh/tanh/asinh/acosh/atanh) registered by theory_lra against the current assignment using floating point evaluation (default: true)
  arith.nl.transcendental_tolerance (double) delta tolerance used when delta-checking transcendental function applications against the current assignment (default: 0.0000001)
  arith.print_ext_var_names (bool) print external variable names (default: false)
  arith.print_stats (bool) print statistic (default: false)
  arith.propagate_eqs (bool) propagate (cheap) equalities (default: true)
  arith.propagation_mode (unsigned int) 0 - no propagation, 1 - propagate existing literals, 2 - refine finite bounds (default: 1)
  arith.random_initial_value (bool) use random initial values in the simplex-based procedure for linear arithmetic (default: false)
  arith.rep_freq (unsigned int) the report frequency, in how many iterations print the cost and other info (default: 0)
  arith.simplex_strategy (unsigned int) simplex strategy for the solver (default: 0)
  arith.solver (unsigned int) arithmetic solver: 0 - no solver, 1 - bellman-ford based solver (diff. logic only), 2 - simplex based solver, 3 - floyd-warshall based solver (diff. logic only) and no theory combination 4 - utvpi, 5 - infinitary lra, 6 - lra solver (default: 6)
  arith.validate (bool) validate lemmas generated by arithmetic solver (default: false)
  array.extensional (bool) extensional array theory (default: true)
  array.weak (bool) weak array theory (default: false)
  auto_config (bool) automatically configure solver (default: true)
  bound_simplifier (bool) apply bounds simplification during pre-processing (default: true)
  bv.delay (bool) delay internalize expensive bit-vector operations (default: false)
  bv.enable_int2bv (bool) enable support for int2bv and bv2int operators (default: true)
  bv.reflect (bool) create enode for every bit-vector term (default: true)
  bv.size_reduce (bool) pre-processing; turn assertions that set the upper bits of a bit-vector to constants into a substitution that replaces the bit-vector with constant bits. Useful for minimizing circuits as many input bits to circuits are constant (default: false)
  bv.solver (unsigned int) bit-vector solver engine: 0 - bit-blasting, 1 - polysat, 2 - intblast, requires sat.smt=true (default: 0)
  bv.watch_diseq (bool) use watch lists instead of eager axioms for bit-vectors (default: false)
  candidate_models (bool) create candidate models even when quantifier or theory reasoning is incomplete (default: false)
  case_split (unsigned int) 0 - case split based on variable activity, 1 - similar to 0, but delay case splits created during the search, 2 - similar to 0, but cache the relevancy, 3 - case split based on relevancy (structural splitting), 4 - case split on relevancy and activity, 5 - case split on relevancy and current goal, 6 - activity-based case split with theory-aware branching activity (default: 1)
  case_split_relevant_first (bool) prefer relevant variables in activity-based case splits (case_split=0,1,2) when relevancy is enabled (default: false)
  clause_proof (bool) record a clausal proof; with proof=true, replace learned-clause proof DAGs by a clause trail (default: false)
  core.extend_nonlocal_patterns (bool) extend unsat cores with literals that have quantifiers with patterns that contain symbols which are not in the quantifier's body (default: false)
  core.extend_patterns (bool) extend unsat core with literals that trigger (potential) quantifier instances (default: false)
  core.extend_patterns.max_distance (unsigned int) limits the distance of a pattern-extended unsat core (default: 4294967295)
  core.minimize (bool) minimize unsat core produced by SMT context (default: false)
  core.validate (bool) [internal] validate unsat core produced by SMT context. This option is intended for debugging (default: false)
  ctrl_c (bool) enable interrupts from ctrl-c (default: true)
  cube_depth (unsigned int) cube depth. (default: 1)
  dack (unsigned int) 0 - disable dynamic ackermannization, 1 - expand Leibniz's axiom if a congruence is the root of a conflict, 2 - expand Leibniz's axiom if a congruence is used during conflict resolution (default: 1)
  dack.eq (bool) enable dynamic ackermannization for transitivity of equalities (default: false)
  dack.factor (double) number of instance per conflict (default: 0.1)
  dack.gc (unsigned int) Dynamic ackermannization garbage collection frequency (per conflict) (default: 2000)
  dack.gc_inv_decay (double) Dynamic ackermannization garbage collection decay (default: 0.8)
  dack.threshold (unsigned int)  number of times the congruence rule must be used before Leibniz's axiom is expanded (default: 10)
  delay_units (bool) if true then z3 will not restart when a unit clause is learned (default: false)
  delay_units_threshold (unsigned int) maximum number of learned unit clauses before restarting, ignored if delay_units is false (default: 32)
  distribute_forall (bool) distribute unpatterned universal conjunctions (default: false)
  dt_lazy_splits (unsigned int) How lazy datatype splits are performed: 0- eager, 1- lazy for infinite types, 2- lazy (default: 1)
  dump_benchmarks (bool) dump benchmarks for profiling (default: false)
  dump_models (bool) display intermediary models to stdout (default: false)
  elim_01 (bool) eliminate 01 variables (default: true)
  elim_quantifiers_rlimit (unsigned int) resource limit for replacing hard constraints that quantify over linear integer or linear real arithmetic by equivalent quantifier-free constraints before optimization (0 disables it) (default: 1000000)
  elim_unconstrained (bool) pre-processing: eliminate unconstrained subterms (default: true)
  ematching (bool) E-Matching based quantifier instantiation (default: true)
  enable_core_rotate (bool) enable core rotation to both sample cores and correction sets (default: false)
  enable_lns (bool) enable LNS during weighted maxsat (default: false)
  enable_sat (bool) enable the new SAT core for propositional constraints (default: true)
  enable_sls (bool) enable SLS tuning during weighted maxsat (default: false)
  ff.adaptive_basis (bool) admit larger bases within storage bounds and compact retired pair records (default: false)
  ff.adaptive_matrix (bool) allow more symbolic matrix reducers within a bounded storage allowance (default: false)
  ff.adaptive_reduction (bool) fall back to scalar basis reduction when a matrix exceeds its storage budget (default: false)
  ff.basis_bits (bool) recover Boolean domains and digit equalities from basis consequences (default: false)
  ff.basis_cache (bool) reuse exact bounded finite-field bases across native checks (default: true)
  ff.basis_max_bytes (unsigned int) estimated retained basis storage with adaptive_basis (capped at 1 GiB) (default: 16777216)
  ff.batch (bool) batch small-field critical pairs using sparse modular elimination (default: true)
  ff.bit_bounds (bool) propagate Boolean digits using no-wrap signed interval bounds (default: true)
  ff.bit_propagation (bool) repeat no-wrap bit-sum propagation after algebraic elimination (default: true)
  ff.boolean_split (bool) expose Boolean field domains to SAT (may change branching substantially) (default: false)
  ff.bounded_elimination (bool) retain nonlinear definitions when substitution predicts polynomial growth (default: false)
  ff.bv_fallback_limit (unsigned int) give up (unknown) instead of bit-blasting a field when the estimated size of the exact BV fallback (bits, plus width^2 per nonlinear product) exceeds this (0 = no limit) (default: 0)
  ff.compact_encoding (bool) retain compact definitions when polynomial expansion would grow (default: true)
  ff.compact_matrix (bool) use packed sparse matrix rows and smaller critical-pair batches (default: false)
  ff.compact_retry (bool) retry the algebra tactic with compact definitions after an encoding size limit (default: true)
  ff.disjunctive_bits (bool) rewrite disjunctive Boolean field domains as polynomial equations (default: true)
  ff.div_masks (bool) filter reducer divisibility tests using support masks (default: false)
  ff.f4 (bool) use the fixed-width F4 backend with zero-dimensional model construction (default: true)
  ff.f4_budget (unsigned int) F4 work units allowed per unit of ff.max_steps (default: 40)
  ff.f4_max_quotient (unsigned int) largest quotient-ring dimension explored by F4 model construction (default: 1024)
  ff.f4_short_budget (unsigned int) F4 work units per unit of ff.max_steps on circuit-like systems (many Boolean variables) (default: 1)
  ff.f4_slice (unsigned int) random x = r slices tried per level on positive-dimensional ideals in F4 model construction (SAT only) (default: 4)
  ff.f4_value_split (bool) in F4 model construction over small fields, enumerate the values of a free variable (default: false)
  ff.factor_split (bool) case-split equations whose monomials share a common symbolic factor, generalizing the literal top-level product-is-zero rule (may change branching substantially) (default: true)
  ff.fused_reduction (bool) add scalar reducer multiples directly without temporary polynomials (default: false)
  ff.geobucket (bool) accumulate scalar polynomial reductions in geometric buckets (default: false)
  ff.gm_pairs (bool) install critical pairs using minimal lcm and strict chain criteria (default: true)
  ff.lazy_matrix (bool) retain matrix reducers as basis references and monomial multipliers (default: false)
  ff.linear_split (bool) exchange bounded linear and nonlinear basis consequences before elimination (default: false)
  ff.max_factor_splits (unsigned int) maximum factor-split clauses emitted in one SMT search (0 disables factor splitting) (default: 4)
  ff.max_steps (unsigned int) maximum native finite-field algebra operations before exact BV fallback (default: 2000000)
  ff.max_terms (unsigned int) maximum terms in an expanded finite-field polynomial (default: 4096)
  ff.model_search (bool) derive bounded quotient minimal polynomials and diversify witness probes (default: true)
  ff.quotient_field (bool) adjoin bounded quotient reductions of finite-field Frobenius axioms (default: false)
  ff.root_completion (bool) derive bounded quotient minimal polynomials without extra witness probes (default: false)
  ff.root_split (bool) emit bounded finite-field factor and square-root case splits (default: true)
  ff.small_coefficients (bool) use exact machine arithmetic for small-field polynomial coefficients (default: false)
  ff.sparse_matrix_reducers (bool) prefer fewer-term basis rows during matrix symbolic preprocessing (default: false)
  ff.sparse_witness (bool) try bounded univariate slices for underdetermined systems (default: true)
  ff.sugar_pairs (bool) rank critical pairs by propagated sugar degree in all field sizes (default: true)
  ff.tiny (bool) complete finite-domain search with forward checking over fields with p < 64 (default: true)
  ff.tiny_budget (unsigned int) tiny-field search work units per unit of ff.max_steps (default: 200)
  ff.unique (bool) bounded uniqueness propagation before field solving (default: true)
  ff.unique_depth (unsigned int) maximum Boolean split depth in uniqueness search (capped at 64) (default: 16)
  ff.unique_equalities (bool) add derived root equalities after uniqueness propagation (default: false)
  ff.unique_nodes (unsigned int) maximum nodes in uniqueness search (default: 50000)
  ff.unique_work (unsigned int) local work allowance for the entire uniqueness attempt (default: 1000000)
  finite_set.reuse_witness (bool) reuse known distinguishing members instead of introducing finite-set extensionality witnesses (may change branching) (default: false)
  ho_matching (bool) higher-order matching for quantifier instantiation (default: false)
  ho_matching_bound (unsigned int) per-problem expansion-step budget of the higher-order matching search; bounds the (undecidable) HO unification to guarantee termination (default: 10000)
  ho_qmatcher (bool) higher-order matching and term-enumeration quantifier engine (default: false)
  incremental (bool) set incremental mode. It disables pre-processing and enables adding constraints in model event handler (default: false)
  induction (bool) enable generation of induction lemmas (default: false)
  lemma_gc_strategy (unsigned int) lemma garbage collection strategy: 0 - fixed, 1 - geometric, 2 - at restart, 3 - none (default: 0)
  lns_conflicts (unsigned int) initial conflict count for LNS search (default: 1000)
  logic (symbol) logic used to setup the SMT solver
  macro_finder (bool) try to find universally quantified formulas that can be viewed as macros (default: false)
  max_conflicts (unsigned int) maximum number of conflicts before giving up. (default: 4294967295)
  maxlex.enable (bool) enable maxlex heuristic for lexicographic MaxSAT problems (default: true)
  maxres.add_upper_bound_block (bool) restrict upper bound with constraint (default: false)
  maxres.hill_climb (bool) give preference for large weight cores (default: true)
  maxres.lp_relaxation (bool) bound the cost of core-guided MaxSMT from below by the linear relaxation of the hard constraints over the soft literals, and try the relaxation's integral soft literals as the first assignment (default: true)
  maxres.lp_relaxation_rlimit (unsigned int) resource limit for solving the linear relaxation (0 disables the limit) (default: 1000000)
  maxres.max_core_size (unsigned int) break batch of generated cores if size reaches this number (default: 3)
  maxres.max_correction_set_size (unsigned int) allow generating correction set constraints up to maximal size (default: 3)
  maxres.max_num_cores (unsigned int) maximal number of cores per round (default: 200)
  maxres.maximize_assignment (bool) find an MSS/MCS to improve current assignment (default: false)
  maxres.pivot_on_correction_set (bool) reduce soft constraints if the current correction set is smaller than current core (default: true)
  maxres.wmax (bool) use weighted theory solver to constrain upper bounds (default: false)
  maxsat_engine (symbol) select engine for maxsat: 'core_maxsat', 'wmax', 'maxres', 'maxresw', 'pd-maxres', 'maxres-bin', 'rc2' (default: maxres)
  mbqi (bool) model based quantifier instantiation (MBQI) (default: true)
  mbqi.force_template (unsigned int) some quantifiers can be used as templates for building interpretations for functions. Z3 uses heuristics to decide whether a quantifier will be used as a template or not. Quantifiers with weight >= mbqi.force_template are forced to be used as a template (default: 10)
  mbqi.id (string) Only use model-based instantiation for quantifiers with id's beginning with string
  mbqi.max_cexs (unsigned int) initial maximal number of counterexamples used in MBQI, each counterexample generates a quantifier instantiation (default: 1)
  mbqi.max_cexs_incr (unsigned int) increment for MBQI_MAX_CEXS, the increment is performed after each round of MBQI (default: 0)
  mbqi.max_iterations (unsigned int) maximum number of rounds of MBQI (default: 1000)
  mbqi.trace (bool) generate tracing messages for Model Based Quantifier Instantiation (MBQI). It will display a message before every round of MBQI, and the quantifiers that were not satisfied (default: false)
  optsmt_bisect_rounds (unsigned int) maximal number of solver calls spent bisecting the interval between the best model value and the refuted arithmetic bound of a real-valued objective (e.g. under nonlinear constraints); when exhausted the objective is reported as unknown with that interval (default: 64)
  optsmt_dual_bound_rlimit (unsigned int) resource limit for a cross-branch nonlinear bound probe while no finite upper bound is known (0 disables the extra check) (default: 100)
  optsmt_dual_bounds (bool) retain exact rational nonlinear relaxation upper bounds, independently of hint attainability (default: true)
  optsmt_engine (symbol) select optimization engine: 'basic', 'symba' (default: basic)
  optsmt_lex_after_unbounded (bool) after an unbounded lexicographic objective, determine later arithmetic objectives as the limits of their optima; false leaves them as unrestricted intervals (default: true)
  optsmt_nlsat (bool) optimize real objectives under nonlinear constraints exactly over nlsat cells (algebraic optima print as root-obj; unboundedness proven by native nlsat projection under an escalating rlimit budget) (default: true)
  optsmt_nlsat_supremum_rlimit (unsigned int) resource limit for certifying finite open suprema with native nlsat projection (0 disables the extra check) (default: 100000)
  optsmt_unbounded_curve (bool) certify an unbounded objective along a polynomial curve through recent models (a ray, a quadratic, a cubic, or a unit direction) whose points all satisfy the hard constraints; applies to integer and mixed objectives as well (default: true)
  pareto_cone_rlimit (unsigned int) resource limit for the step that, once a Pareto climb finds a dominating model, maximizes the objectives in turn over the models that are at least as good as that one, so that a continuous front yields a point (0 disables it) (default: 1000000)
  pareto_nlsat (bool) enumerate Pareto fronts of pure NRA problems over an nlsat-backed solver, comparing objectives against exact algebraic model values instead of rounded isolating-interval endpoints (default: true)
  pareto_nlsat_max_lemmas (unsigned int) maximum number of independent learned clauses retained between Pareto climbs; shorter clauses are preferred (default: 128)
  pareto_nlsat_reuse (bool) reuse nlsat clauses across Pareto checks on polynomial real problems; false keeps the exact solver that starts each check from scratch (default: true)
  pb.compile_equality (bool) compile arithmetical equalities into pseudo-Boolean equality (instead of two inequalites) (default: false)
  pb.conflict_frequency (unsigned int) conflict frequency for Pseudo-Boolean theory (default: 1000)
  pb.learn_complements (bool) learn complement literals for Pseudo-Boolean theory (default: true)
  phase_caching_off (unsigned int) number of conflicts while phase caching is off (default: 100)
  phase_caching_on (unsigned int) number of conflicts while phase caching is on (default: 400)
  phase_selection (unsigned int) phase selection heuristic: 0 - always false, 1 - always true, 2 - phase caching, 3 - phase caching conservative, 4 - phase caching conservative 2, 5 - random, 6 - number of occurrences, 7 - theory (default: 3)
  pp.neat (bool) use neat (as opposed to less readable, but faster) pretty printer when displaying context (default: true)
  pp.wcnf (bool) print maxsat benchmark into wcnf format (default: false)
  priority (symbol) select how to prioritize objectives: 'lex' (lexicographic), 'pareto', 'box' (default: lex)
  propagate_values (bool) pre-processing: propagate values (default: true)
  pull_nested_quantifiers (bool) pre-processing: pull nested quantifiers (default: false)
  q.lift_ite (unsigned int) 0 - don not lift non-ground if-then-else, 1 - use conservative ite lifting, 2 - use full lifting of if-then-else under quantifiers (default: 0)
  q.lite (bool) Use cheap quantifier elimination during pre-processing (default: false)
  qi.cost (string) expression specifying what is the cost of a given quantifier instantiation (default: (+ weight generation))
  qi.eager_threshold (double) threshold for eager quantifier instantiation (default: 10.0)
  qi.lazy_threshold (double) threshold for lazy quantifier instantiation (default: 20.0)
  qi.max_instances (unsigned int) maximum number of quantifier instantiations (default: 4294967295)
  qi.max_multi_patterns (unsigned int) specify the number of extra multi patterns (default: 0)
  qi.max_persistent_instances (unsigned int) maximal number of pattern-based quantifier instances re-asserted on a re-search when qi.persist_instances is set (default: 1000)
  qi.persist_instances (bool) re-assert the quantifier instances produced by model-based instantiation (and up to qi.max_persistent_instances pattern-based ones) at base level when a theory requests a re-search, e.g. after a recursive function unfolding depth increase (default: false)
  qi.profile (bool) profile quantifier instantiation (default: false)
  qi.profile_freq (unsigned int) how frequent results are reported by qi.profile (default: 4294967295)
  qi.quick_checker (unsigned int) specify quick checker mode, 0 - no quick checker, 1 - using unsat instances, 2 - using both unsat and no-sat instances (default: 0)
  qi.update_generation (bool) lower the generation of an already-internalized term when it is re-internalized at a lower generation (e.g., by a quantifier instantiation). when false, a term keeps the generation assigned at its first internalization (default: true)
  qsat_use_qel (bool) Use QEL for lite quantifier elimination and model-based projection in QSAT (default: true)
  quasi_macros (bool) try to find universally quantified formulas that are quasi-macros (default: false)
  random_seed (unsigned int) random seed for the smt solver (default: 0)
  rc2.totalizer (bool) use totalizer for rc2 encoding (default: true)
  recfun_finder (bool) detect (mutually) recursive function definitions among universally quantified axioms of the form (forall X (= (f X) body)) and register them as recursive function definitions (default: false)
  refine_inj_axioms (bool) pre-processing: refine injectivity axioms (default: true)
  relevancy (unsigned int) relevancy propagation heuristic: 0 - disabled, 1 - relevancy is tracked by only affects quantifier instantiation, 2 - relevancy is tracked, and an atom is only asserted if it is relevant (default: 2)
  restart.max (unsigned int) maximal number of restarts. (default: 4294967295)
  restart_factor (double) when using geometric (or inner-outer-geometric) progression of restarts, it specifies the constant used to multiply the current restart threshold (default: 1.1)
  restart_strategy (unsigned int) 0 - geometric, 1 - inner-outer-geometric, 2 - luby, 3 - fixed, 4 - arithmetic (default: 1)
  restricted_quasi_macros (bool) try to find universally quantified formulas that are restricted quasi-macros (default: false)
  rlimit (unsigned int) resource limit (0 means no limit) (default: 0)
  seq.block_compression (unsigned int) nseq: split a variable against a whole character block at once; 0 means unlimited (default: 0)
  seq.eq_approx (bool) nseq: enable eq_approx_split (c3's opt-in rule) (default: false)
  seq.mem_monadic_endgame (bool) nseq: use seq_monadic with ambient length bounds as the end-game witness solver (default: false)
  seq.mem_parikh (bool) nseq: enable mem_parikh_split (c3's Parikh feasibility check) (default: false)
  seq.monadic_leaf (bool) nseq: enable mem_leaf_split, the whole-language monadic decision over plain regex memberships (default: true)
  seq.monadic_leaf_budget (unsigned int) nseq: work budget for mem_leaf_split's per-node ask (default: 300000)
  seq.monadic_leaf_budget_root (unsigned int) nseq: work budget for mem_leaf_split's root-only ask (default: 50000)
  seq.monadic_leaf_root (bool) nseq: run one refutation-only mem_leaf_split ask at the search root (default: true)
  seq.monadic_leaf_root_period (unsigned int) nseq: while equations are pending, retry the root-only mem_leaf_split ask every N split() visits (0 = ask once only) (default: 64)
  seq.power_trichotomy (bool) nseq: enable decomposition of power terms based on each other (default: true)
  seq.regex_budget (unsigned int) work budget (search nodes and product expansions) for a single decision of the monadic regular-expression solver, after which it gives up. A budget of 0 makes it give up immediately (default: 1000000)
  seq.regex_orientation (symbol) direction the monadic regular-expression solver reads memberships in. options are: 'forward', 'reversed' (solve rev(t) in rev(R), which is equisatisfiable and can have a far smaller derivative automaton), 'retry' (read forwards and, if the search runs out of budget, read the same decision backwards) (default: retry)
  seq.regex_precheck (bool) nseq: incremental single-variable regex-intersection feasibility check (default: true)
  seq.regex_split (unsigned int) maximum refinement rounds the monadic regular-expression solver spends decomposing a membership in an intersection of regexes, once reading the decision in both directions has run out of budget. Each round decides a relaxation that keeps only some of the intersected regexes: a relaxation that is unsatisfiable refutes the original, and a model accepted by every dropped regex satisfies it. 0 disables the decomposition (default: 10)
  seq.regex_transition_mode (symbol) transition mode of the monadic regular-expression solver. options are: 'light-ant' (split derivative targets over top-level unions), 'brz' (keep derivative targets in Brzozowski normal form) (default: light-ant)
  seq.regular (bool) nseq: group regular string observations and take exact preimages before general rewriting (default: true)
  seq.regular_max_steps (unsigned int) nseq: work limit for transactional grouped regular preprocessing (default: 100000)
  sls.enable (bool) enable sls co-processor with SMT engine (default: false)
  sls.parallel (bool) use sls co-processor in parallel or sequential with SMT engine (default: true)
  solution_prefix (symbol) path prefix to dump intermediary, but non-optimal, solutions
  solve_eqs (bool) pre-processing: solve equalities (default: true)
  solve_eqs.linear (bool) allow only linear substitutions where a variable is replaced by a term having at most one non-constant argument (default: false)
  solve_eqs.non_ground (bool) pre-processing: solve equalities. Allow eliminating variables by non-ground solutions which can break behavior for model evaluation. (default: true)
  string_solver (symbol) string/sequence solver: nseq (also seq or auto), empty, char, or none (default: nseq)
  term_enumeration (bool) use term enumeration to populate instantiation sets for higher-order variables during model-based quantifier instantiation (default: false)
  theory_aware_branching (bool) Allow the context to use extra information from theory solvers regarding literal branching prioritization. (default: false)
  theory_case_split (bool) Allow the context to use heuristics involving theory case splits, which are a set of literals of which exactly one can be assigned True. If this option is false, the context will generate extra axioms to enforce this instead. (default: false)
  threads (unsigned int) maximal number of parallel threads. (default: 1)
  threads.cube_frequency (unsigned int) frequency for using cubing (default: 2)
  threads.max_conflicts (unsigned int) maximal number of conflicts between rounds of cubing for parallel SMT (default: 400)
  timeout (unsigned int) timeout (in milliseconds) (UINT_MAX and 0 mean no timeout) (default: 4294967295)
  up.persist_clauses (bool) replay propagated clauses below the levels they are asserted (default: false)
  
  (optsmt_engine, optsmt_bisect_rounds, optsmt_nlsat, optsmt_dual_bounds, optsmt_dual_bound_rlimit, optsmt_nlsat_supremum_rlimit, optsmt_lex_after_unbounded, optsmt_unbounded_curve, pareto_nlsat, pareto_nlsat_reuse, pareto_cone_rlimit, pareto_nlsat_max_lemmas, maxsat_engine, priority, dump_benchmarks, dump_models, solution_prefix, timeout, rlimit, enable_sls, enable_lns, lns_conflicts, enable_core_rotate, enable_sat, elim_01, elim_quantifiers_rlimit, incremental, pp.neat, pb.compile_equality, pp.wcnf, maxlex.enable, rc2.totalizer, maxres.hill_climb, maxres.add_upper_bound_block, maxres.max_num_cores, maxres.max_core_size, maxres.maximize_assignment, maxres.max_correction_set_size, maxres.wmax, maxres.lp_relaxation, maxres.lp_relaxation_rlimit, maxres.pivot_on_correction_set, finite_set.reuse_witness, ff.unique, ff.unique_work, ff.unique_nodes, ff.unique_depth, ff.unique_equalities, ff.root_split, ff.bit_propagation, ff.boolean_split, ff.factor_split, ff.max_factor_splits, ff.batch, ff.sparse_witness, ff.disjunctive_bits, ff.linear_split, ff.basis_bits, ff.compact_matrix, ff.model_search, ff.root_completion, ff.quotient_field, ff.bit_bounds, ff.adaptive_reduction, ff.lazy_matrix, ff.sparse_matrix_reducers, ff.fused_reduction, ff.adaptive_matrix, ff.adaptive_basis, ff.basis_max_bytes, ff.bounded_elimination, ff.sugar_pairs, ff.gm_pairs, ff.div_masks, ff.geobucket, ff.small_coefficients, ff.compact_retry, ff.compact_encoding, ff.basis_cache, ff.max_steps, ff.f4, ff.f4_max_quotient, ff.f4_budget, ff.f4_slice, ff.f4_value_split, ff.f4_short_budget, ff.tiny, ff.tiny_budget, ff.bv_fallback_limit, ff.max_terms, auto_config, logic, random_seed, relevancy, macro_finder, distribute_forall, recfun_finder, quasi_macros, restricted_quasi_macros, ematching, ho_matching, ho_qmatcher, ho_matching_bound, term_enumeration, phase_selection, phase_caching_on, phase_caching_off, restart_strategy, restart_factor, case_split, case_split_relevant_first, delay_units, delay_units_threshold, elim_unconstrained, solve_eqs, solve_eqs.non_ground, solve_eqs.linear, propagate_values, bound_simplifier, pull_nested_quantifiers, refine_inj_axioms, candidate_models, max_conflicts, restart.max, cube_depth, threads, threads.max_conflicts, threads.cube_frequency, mbqi, mbqi.max_cexs, mbqi.max_cexs_incr, mbqi.max_iterations, mbqi.trace, mbqi.force_template, mbqi.id, q.lift_ite, q.lite, qi.profile, qi.profile_freq, qi.max_instances, qi.persist_instances, qi.max_persistent_instances, qi.eager_threshold, qi.lazy_threshold, qi.cost, qi.max_multi_patterns, qi.update_generation, qi.quick_checker, induction, bv.reflect, bv.enable_int2bv, bv.watch_diseq, bv.delay, bv.size_reduce, bv.solver, arith.random_initial_value, arith.solver, arith.nl, arith.nl.nra, arith.nl.nra_check_assignment, arith.nl.nra_check_assignment_max_fail, arith.nl.transcendental, arith.nl.transcendental_tolerance, arith.nl.branching, arith.nl.expensive_patching, arith.nl.rounds, arith.nl.order, arith.nl.order.binomial_sign, arith.nl.expp, arith.nl.tangents, arith.nl.tangents.box_corners, arith.nl.horner, arith.nl.horner_subs_fixed, arith.nl.horner_frequency, arith.nl.horner_row_length_limit, arith.nl.grobner_row_length_limit, arith.nl.grobner_frequency, arith.nl.grobner, arith.nl.grobner_eqs_growth, arith.nl.grobner_expr_size_growth, arith.nl.grobner_expr_degree_growth, arith.nl.grobner_max_simplified, arith.nl.grobner_cnfl_to_report, arith.nl.grobner_propagate_quotients, arith.nl.grobner_gcd_test, arith.nl.grobner_exp_delay, arith.nl.grobner_adaptive, arith.nl.gr_q, arith.nl.grobner_subs_fixed, arith.nl.grobner_expand_terms, arith.nl.grobner_perfect_squares, arith.nl.monomial_sandwich, arith.nl.monomial_sandwich.max_fanout, arith.nl.monomial_binomial_sign, arith.nl.reduce_pseudo_linear, arith.nl.delay, arith.nl.propagate_linear_monomials, arith.nl.linearize_violated_monomials, arith.nl.optimize_bounds, arith.nl.optimize_bounds_lp_max_vars, arith.nl.cross_nested, arith.nl.log, arith.propagate_eqs, arith.epsilon, arith.propagation_mode, arith.branch_cut_ratio, arith.int_eq_branch, arith.ignore_int, arith.dump_lemmas, arith.dump_bound_lemmas, arith.greatest_error_pivot, arith.eager_eq_axioms, arith.auto_config_simplex, arith.rep_freq, arith.min, arith.print_stats, arith.validate, arith.simplex_strategy, arith.enable_hnf, arith.bprop_on_pivoted_rows, arith.print_ext_var_names, pb.conflict_frequency, pb.learn_complements, up.persist_clauses, array.weak, array.extensional, clause_proof, dack, dack.eq, dack.factor, dack.gc, dack.gc_inv_decay, dack.threshold, theory_case_split, string_solver, seq.regular, seq.regular_max_steps, core.validate, seq.eq_approx, seq.power_trichotomy, seq.mem_parikh, seq.monadic_leaf, seq.monadic_leaf_budget, seq.monadic_leaf_root, seq.monadic_leaf_root_period, seq.monadic_leaf_budget_root, seq.regex_precheck, seq.mem_monadic_endgame, seq.block_compression, seq.regex_budget, seq.regex_transition_mode, seq.regex_orientation, seq.regex_split, theory_aware_branching, sls.enable, sls.parallel, core.minimize, core.extend_patterns, core.extend_patterns.max_distance, core.extend_nonlocal_patterns, lemma_gc_strategy, dt_lazy_splits, qsat_use_qel, ctrl_c)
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
  sat a!0 -> (- 40)
  b!1 -> 66
  
  objective 1: oo oo
  objective 2: (* (- 1) oo) (- 106)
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
    0
    (- 106)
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
  
  
