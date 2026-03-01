open Util

(* version *)
let () =
  printf "@\n=== version ===@\n@\n" ;
  let major, minor, build, revision = Z3.get_version () in
  printf "Z3 %i.%i.%i.%i@\n" major minor build revision ;
  printf "%s@\n" (Z3.get_full_version ()) ;
  ()

(* global params *)
let () =
  printf "@\n=== global params ===@\n@\n" ;
  Z3.toggle_warning_messages false ;
  Z3.global_param_set "nonexistent" "" ;
  Z3.toggle_warning_messages true ;
  Z3.global_param_set "nonexistent" "" ;
  Z3.global_param_set "warning" "false" ;
  printf "%a@\n" pp_string_opt (Z3.global_param_get "fake") ;
  Z3.global_param_set "trace_file_name" "" ;
  printf "%a@\n" pp_string_opt (Z3.global_param_get "trace_file_name") ;
  Z3.global_param_reset_all () ;
  printf "%a@\n" pp_string_opt (Z3.global_param_get "trace_file_name") ;
  ()

(* context params *)
let () =
  printf "@\n=== context params ===@\n@\n" ;
  let ctx = Z3.mk_context [("debug_ref_count", "true")] in
  Z3.update_param_value ctx "proof" "true" ;
  (* [NOTE] No way to query context params from Z3 C api. *)
  Z3.enable_concurrent_dec_ref ctx ;
  Z3.interrupt ctx ;
  ()

(* stats *)
let () =
  printf "@\n=== stats ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let slv = Z3.mk_solver ctx in
  Z3.solver_interrupt ctx slv ;
  let stats = Z3.solver_get_statistics ctx slv in
  printf "stats:%a@\nalloc size: %Lu@\n" pp_stats stats
    (Z3.get_estimated_alloc_size ()) ;
  ()

(* error signaling *)
let () =
  printf "@\n=== error signaling ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  Z3.enable_trace "sat" ;
  let _success = Z3.open_log "test.log" in
  Z3.set_error ctx OK ;
  ( try
      Z3.append_log "before error" ;
      Z3.set_error ctx INVALID_ARG ;
      printf "failed to get expected exception@\n"
    with Z3.Fatal _ ->
      Z3.append_log "caught error" ;
      printf "successfully got expected exception@\n" ) ;
  Z3.close_log () ;
  printf "%s@\n" In_channel.(input_all (open_text "test.log")) ;
  Z3.disable_trace "sat" ;
  ()

(* ast_vectors *)
let () =
  printf "@\n=== ast_vectors ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_int_sort ctx in
  let v = Z3.mk_ast_vector ctx in
  Z3.ast_vector_push ctx v (Z3.mk_int ctx 1 s) ;
  print_ast_vector v ;
  Z3.ast_vector_set ctx v 0 (Z3.mk_int ctx 2 s) ;
  print_ast_vector v ;
  Z3.ast_vector_push ctx v (Z3.mk_int ctx 3 s) ;
  print_ast_vector v ;
  Z3.ast_vector_resize ctx v 1 ;
  print_ast_vector v ;
  print_ast_vector
    (ast_vector_of_array ctx
       [|Z3.mk_int ctx 1 s; Z3.mk_int ctx 2 s; Z3.mk_int ctx 3 s|] ) ;
  let ctx' = Z3.mk_context [] in
  let v' = Z3.ast_vector_translate ctx v ctx' in
  print_ast_vector v' ;
  ()

(* ast_maps *)
let () =
  printf "@\n=== ast_maps ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_int_sort ctx in
  let i n = Z3.mk_int ctx n s in
  let m = ast_map_of_array ctx [|(i 0, i 1); (i 2, i 3); (i 4, i 5)|] in
  print_ast_map m ;
  printf "%b@\n" (Z3.ast_map_contains ctx m (i 2)) ;
  Z3.ast_map_erase ctx m (i 2) ;
  print_ast_map m ;
  printf "%b@\n" (Z3.ast_map_contains ctx m (i 2)) ;
  Z3.ast_map_reset ctx m ;
  print_ast_map m ;
  ()

(* params and param_descrs *)
let () =
  printf "@\n=== params and param_descrs ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let param_descrs = Z3.get_global_param_descrs ctx in
  let ctx = Z3.param_descrs_get_context param_descrs in
  printf "%s@\n" (Z3.param_descrs_to_string ctx param_descrs) ;
  printf "%s@\n"
    (param_kind_to_string
       (Z3.param_descrs_get_kind ctx param_descrs
          (Z3.mk_string_symbol ctx "proof") ) ) ;
  printf "%s@\n"
    (param_kind_to_string
       (Z3.param_descrs_get_kind ctx param_descrs
          (Z3.mk_string_symbol ctx "memory_high_watermark_mb") ) ) ;
  let params = Z3.mk_params ctx in
  let ctx = Z3.params_get_context params in
  Z3.params_set_bool ctx params (Z3.mk_string_symbol ctx "proof") true ;
  Z3.params_set_uint ctx params
    (Z3.mk_string_symbol ctx "memory_high_watermark_mb")
    ((1 lsl 32) - 1) ;
  Z3.params_set_uint ctx params
    (Z3.mk_string_symbol ctx "memory_max_alloc_count")
    (-1) ;
  Z3.params_set_uint ctx params
    (Z3.mk_string_symbol ctx "memory_max_size")
    (1 lsl 32) ;
  Z3.params_validate ctx params param_descrs ;
  Z3.params_set_double ctx params
    (Z3.mk_string_symbol ctx "double_param")
    3.14 ;
  Z3.params_set_symbol ctx params
    (Z3.mk_string_symbol ctx "symbol_param")
    (Z3.mk_string_symbol ctx "symbol_value") ;
  printf "%i %s@\n"
    (Z3.param_descrs_size ctx param_descrs)
    (Z3.params_to_string ctx params) ;
  printf "%s %s@\n"
    (symbol_to_string ctx (Z3.param_descrs_get_name ctx param_descrs 0))
    (Z3.param_descrs_get_documentation ctx param_descrs
       (Z3.param_descrs_get_name ctx param_descrs 0) ) ;
  ()

(* smtlib parser *)
let () =
  printf "@\n=== smtlib parser ===@\n@\n" ;
  let ctx = Z3.mk_context [] in
  let s = Z3.mk_uninterpreted_sort ctx (Z3.mk_string_symbol ctx "free") in
  let k = Z3.mk_func_decl ctx (Z3.mk_string_symbol ctx "k") [||] s in
  let a = Z3.mk_app ctx k [||] in
  let a' = Z3.mk_const ctx (Z3.mk_string_symbol ctx "k") s in
  let f =
    Z3.mk_func_decl ctx
      (Z3.mk_string_symbol ctx "f")
      [|s|] (Z3.mk_bool_sort ctx)
  in
  let b = Z3.mk_app ctx f [|a|] in
  let bm =
    Z3.benchmark_to_smtlib_string ctx "name" "QF_UF" "sat" "attributes"
      [|Z3.mk_eq ctx a a'|]
      b
  in
  printf "@\n%s@\n@\n" bm ;
  print_ast_vector (Z3.parse_smtlib2_string ctx bm [||] [||] [||] [||]) ;
  let tmp, oc = Filename.open_temp_file "" "" in
  Out_channel.output_string oc bm ;
  Out_channel.close oc ;
  print_ast_vector (Z3.parse_smtlib2_file ctx tmp [||] [||] [||] [||]) ;
  Sys.remove tmp ;
  printf "%s@\n" (Z3.eval_smtlib2_string ctx bm) ;
  print_ast_vector
    (Z3.parser_context_from_string ctx (Z3.mk_parser_context ctx) bm) ;
  let pc = Z3.mk_parser_context ctx in
  let ctx = Z3.parser_context_get_context pc in
  Z3.parser_context_add_sort ctx pc s ;
  Z3.parser_context_add_decl ctx pc k ;
  Z3.parser_context_add_decl ctx pc f ;
  let cmds = "(assert (= k k)) (assert (f k)) (check-sat)" in
  print_ast_vector (Z3.parser_context_from_string ctx pc cmds) ;
  ()
