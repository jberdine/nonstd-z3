Test Z3 sequence APIs (sets, sequences, regex, chars, strings)

  $ ./test_sequences.exe
  
  === sets ===
  
  (Array Int Bool) (Array Int Bool) (Array Int Bool)
  ((as const (Array Int Bool)) false)
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 2 false false true
    (declare-fun const (Bool) (Array Int Bool)): const_array
    (declare-fun const (Sort Array) (Bool) Array) (false)
    
  ((as const (Array Int Bool)) true)
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 2 false false true
    (declare-fun const (Bool) (Array Int Bool)): const_array
    (declare-fun const (Sort Array) (Bool) Array) (true)
    
  (store ((as const (Array Int Bool)) false) 2 true)
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun store ((Array Int Bool) Int Bool) (Array Int Bool)): store
    (declare-fun store () (Array Int Bool) Array)
    (((as const (Array Int Bool)) false), 2, true)
    
  (store ((as const (Array Int Bool)) true) 2 false)
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun store ((Array Int Bool) Int Bool) (Array Int Bool)): store
    (declare-fun store () (Array Int Bool) Array)
    (((as const (Array Int Bool)) true), 2, false)
    
  ((as union (Array Int Bool))
    ((as const (Array Int Bool)) false)
    ((as const (Array Int Bool)) true))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun union ((Array Int Bool) (Array Int Bool)) (Array Int Bool)):
    set_union (declare-fun union (Sort Array) (Array Array) Array)
    (((as const (Array Int Bool)) false), ((as const (Array Int Bool)) true))
    
  (intersection ((as const (Array Int Bool)) false)
                ((as const (Array Int Bool)) true))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun intersection ((Array Int Bool) (Array Int Bool)) (Array Int Bool)):
    set_intersect (declare-fun intersection () (Array Array) Array)
    (((as const (Array Int Bool)) false), ((as const (Array Int Bool)) true))
    
  (setminus ((as const (Array Int Bool)) false)
            ((as const (Array Int Bool)) true))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun setminus ((Array Int Bool) (Array Int Bool)) (Array Int Bool)):
    set_difference (declare-fun setminus () (Array Array) Array)
    (((as const (Array Int Bool)) false), ((as const (Array Int Bool)) true))
    
  (complement ((as const (Array Int Bool)) false))
    (Array Int Bool) (Array Int Bool) (Array Int Bool)
    true true 3 false false true
    (declare-fun complement ((Array Int Bool)) (Array Int Bool)):
    set_complement (declare-fun complement () (Array) Array)
    (((as const (Array Int Bool)) false))
    
  (select ((as const (Array Int Bool)) false) 2)
    Bool Bool Bool
    true true 3 false false true
    (declare-fun select ((Array Int Bool) Int) Bool): select
    (declare-fun select () (Array Int) Bool)
    (((as const (Array Int Bool)) false), 2)
    
  (subset ((as const (Array Int Bool)) false) ((as const (Array Int Bool)) true))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun subset ((Array Int Bool) (Array Int Bool)) Bool): set_subset
    (declare-fun subset () (Array Array) Bool)
    (((as const (Array Int Bool)) false), ((as const (Array Int Bool)) true))
    
  
  === sequences ===
  
  (Seq Int) (Seq Int) (Seq Int)
  true
  Int Int Int
  (as seq.empty (Seq Int))
    (Seq Int) (Seq Int) (Seq Int)
    true true 1 false false true
    (declare-fun seq.empty () (Seq Int)): seq_empty
    (declare-fun seq.empty (Sort Seq) () Seq) ()
    
  (seq.unit 10)
    (Seq Int) (Seq Int) (Seq Int)
    true true 2 false false true
    (declare-fun seq.unit (Int) (Seq Int)): seq_unit
    (declare-fun seq.unit () (Int) Seq) (10)
    
  (seq.unit 20)
    (Seq Int) (Seq Int) (Seq Int)
    true true 2 false false true
    (declare-fun seq.unit (Int) (Seq Int)): seq_unit
    (declare-fun seq.unit () (Int) Seq) (20)
    
  (seq.++ (as seq.empty (Seq Int)) (seq.unit 10) (seq.unit 20))
    (Seq Int) (Seq Int) (Seq Int)
    true true 4 false false true
    (declare-fun seq.++ ((Seq Int) (Seq Int)) (Seq Int)): seq_concat
    (declare-fun seq.++ () (Seq Seq) Seq)
    ((as seq.empty (Seq Int)), (seq.++ (seq.unit 10) (seq.unit 20)))
    
  (seq.prefixof (as seq.empty (Seq Int)) (seq.unit 20))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun seq.prefixof ((Seq Int) (Seq Int)) Bool): seq_prefix
    (declare-fun seq.prefixof () (Seq Seq) Bool)
    ((as seq.empty (Seq Int)), (seq.unit 20))
    
  (seq.suffixof (as seq.empty (Seq Int)) (seq.unit 20))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun seq.suffixof ((Seq Int) (Seq Int)) Bool): seq_suffix
    (declare-fun seq.suffixof () (Seq Seq) Bool)
    ((as seq.empty (Seq Int)), (seq.unit 20))
    
  (seq.contains (seq.unit 20) (seq.unit 10))
    Bool Bool Bool
    true true 3 false false true
    (declare-fun seq.contains ((Seq Int) (Seq Int)) Bool): seq_contains
    (declare-fun seq.contains () (Seq Seq) Bool) ((seq.unit 20), (seq.unit 10))
    
  (seq.extract (seq.unit 20) 0 1)
    (Seq Int) (Seq Int) (Seq Int)
    true true 3 false false true
    (declare-fun seq.extract ((Seq Int) Int Int) (Seq Int)): seq_extract
    (declare-fun seq.extract () (Seq Int Int) Seq) ((seq.unit 20), 0, 1)
    
  (seq.replace (seq.unit 20) (seq.unit 10) (seq.unit 20))
    (Seq Int) (Seq Int) (Seq Int)
    true true 3 false false true
    (declare-fun seq.replace ((Seq Int) (Seq Int) (Seq Int)) (Seq Int)):
    seq_replace (declare-fun seq.replace () (Seq Seq Seq) Seq)
    ((seq.unit 20), (seq.unit 10), (seq.unit 20))
    
  (str.replace_all (seq.unit 20) (seq.unit 10) (seq.unit 20))
    (Seq Int) (Seq Int) (Seq Int)
    true true 3 false false true
    (declare-fun str.replace_all ((Seq Int) (Seq Int) (Seq Int)) (Seq Int)):
    seq_replace_all (declare-fun str.replace_all () (Seq Seq Seq) Seq)
    ((seq.unit 20), (seq.unit 10), (seq.unit 20))
    
  (str.replace_re (seq.unit 20) (seq.to.re (seq.unit 10)) (seq.unit 20))
    (Seq Int) (Seq Int) (Seq Int)
    true true 4 false false true
    (declare-fun str.replace_re ((Seq Int) (RegEx (Seq Int)) (Seq Int)) (Seq Int)):
    seq_replace_re (declare-fun str.replace_re () (Seq RegEx Seq) Seq)
    ((seq.unit 20), (seq.to.re (seq.unit 10)), (seq.unit 20))
    
  (str.replace_re_all (seq.unit 20) (seq.to.re (seq.unit 10)) (seq.unit 20))
    (Seq Int) (Seq Int) (Seq Int)
    true true 4 false false true
    (declare-fun str.replace_re_all
               ((Seq Int) (RegEx (Seq Int)) (Seq Int))
               (Seq Int)):
    seq_replace_re_all (declare-fun str.replace_re_all () (Seq RegEx Seq) Seq)
    ((seq.unit 20), (seq.to.re (seq.unit 10)), (seq.unit 20))
    
  (seq.at (seq.unit 20) 1)
    (Seq Int) (Seq Int) (Seq Int)
    true true 3 false false true
    (declare-fun seq.at ((Seq Int) Int) (Seq Int)): seq_at
    (declare-fun seq.at () (Seq Int) Seq) ((seq.unit 20), 1)
    
  (seq.nth (seq.unit 20) 1)
    Int Int Int
    true true 3 false false true
    (declare-fun seq.nth ((Seq Int) Int) Int): seq_nth
    (declare-fun seq.nth () (Seq Int) Int) ((seq.unit 20), 1)
    
  (seq.len (seq.unit 20))
    Int Int Int
    true true 3 false false true
    (declare-fun seq.len ((Seq Int)) Int): seq_length
    (declare-fun seq.len () (Seq) Int) ((seq.unit 20))
    
  (seq.indexof (seq.unit 20) (seq.unit 10) 1)
    Int Int Int
    true true 3 false false true
    (declare-fun seq.indexof ((Seq Int) (Seq Int) Int) Int): seq_index
    (declare-fun seq.indexof () (Seq Seq Int) Int)
    ((seq.unit 20), (seq.unit 10), 1)
    
  (seq.last_indexof (seq.unit 20) (seq.unit 10))
    Int Int Int
    true true 3 false false true
    (declare-fun seq.last_indexof ((Seq Int) (Seq Int)) Int): internal
    (declare-fun seq.last_indexof () (Seq Seq) Int)
    ((seq.unit 20), (seq.unit 10))
    
  (seq.power (seq.unit 10) 3)
    (Seq Int) (Seq Int) (Seq Int)
    true true 3 false false true
    (declare-fun seq.power ((Seq Int) Int) (Seq Int)): seq_power
    (declare-fun seq.power () (Seq Int) Seq) ((seq.unit 10), 3)
    
  3
    Int Int Int
    true true 1 true false true
    ast: 3 int: 3 uint: 3 int64: 3 uint64: 3 rational int64: 3/1 double: 3.000000 numerator: 3 denominator: 1 binary: 11 string: 3 decimal: 3
    (declare-fun Int () Int): anum (declare-fun Int (Rational 3 Int 1) () Int)
    
  (seq.map (lambda ((v!0 Int)) (* 2 v!0)) (seq.unit 10))
    (Seq Int) (Seq Int) (Seq Int)
    true false 4 false false true
    (declare-fun seq.map ((Array Int Int) (Seq Int)) (Seq Int)): seq_map
    (declare-fun seq.map () (Array Seq) Seq)
    ((lambda ((v!0 Int)) (* 2 v!0)), (seq.unit 10))
    
  (seq.mapi (lambda ((v!0 Int) (o!1 Int)) (* v!0 o!1)) 0 (seq.unit 10))
    (Seq Int) (Seq Int) (Seq Int)
    true false 4 false false true
    (declare-fun seq.mapi ((Array Int Int Int) Int (Seq Int)) (Seq Int)):
    seq_mapi (declare-fun seq.mapi () (Array Int Seq) Seq)
    ((lambda ((v!0 Int) (o!1 Int)) (* v!0 o!1)), 0, (seq.unit 10))
    
  (seq.fold_left (lambda ((a!2 Int) (v!0 Int)) (+ a!2 v!0)) 1 (seq.unit 10))
    Int Int Int
    true false 4 false false true
    (declare-fun seq.fold_left ((Array Int Int Int) Int (Seq Int)) Int):
    seq_foldl (declare-fun seq.fold_left () (Array Int Seq) Int)
    ((lambda ((a!2 Int) (v!0 Int)) (+ a!2 v!0)), 1, (seq.unit 10))
    
  (seq.fold_lefti (lambda ((o!1 Int) (a!2 Int) (v!0 Int)) (+ o!1 a!2 v!0))
                  0
                  1
                  (seq.unit 10))
    Int Int Int
    true false 4 false false true
    (declare-fun seq.fold_lefti ((Array Int Int Int Int) Int Int (Seq Int)) Int):
    seq_foldli (declare-fun seq.fold_lefti () (Array Int Int Seq) Int)
    ((lambda ((o!1 Int) (a!2 Int) (v!0 Int)) (+ o!1 a!2 v!0)), 0, 1,
     (seq.unit 10))
    
  
  === regular expressions ===
  
  (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
  true
  (Seq Int) (Seq Int) (Seq Int)
  (seq.to.re (seq.unit 10))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 3 false false true
    (declare-fun seq.to.re ((Seq Int)) (RegEx (Seq Int))): seq_to_re
    (declare-fun seq.to.re () (Seq) RegEx) ((seq.unit 10))
    
  (seq.to.re (seq.unit 20))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 3 false false true
    (declare-fun seq.to.re ((Seq Int)) (RegEx (Seq Int))): seq_to_re
    (declare-fun seq.to.re () (Seq) RegEx) ((seq.unit 20))
    
  (seq.in.re (seq.unit 20) (seq.to.re (seq.unit 10)))
    Bool Bool Bool
    true true 4 false false true
    (declare-fun seq.in.re ((Seq Int) (RegEx (Seq Int))) Bool): seq_in_re
    (declare-fun seq.in.re () (Seq RegEx) Bool)
    ((seq.unit 20), (seq.to.re (seq.unit 10)))
    
  (re.+ (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.+ ((RegEx (Seq Int))) (RegEx (Seq Int))): re_plus
    (declare-fun re.+ () (RegEx) RegEx) ((seq.to.re (seq.unit 10)))
    
  (re.* (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.* ((RegEx (Seq Int))) (RegEx (Seq Int))): re_star
    (declare-fun re.* () (RegEx) RegEx) ((seq.to.re (seq.unit 10)))
    
  (re.opt (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.opt ((RegEx (Seq Int))) (RegEx (Seq Int))): re_option
    (declare-fun re.opt () (RegEx) RegEx) ((seq.to.re (seq.unit 10)))
    
  (re.union (seq.to.re (seq.unit 10)) (seq.to.re (seq.unit 20)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.union ((RegEx (Seq Int)) (RegEx (Seq Int))) (RegEx (Seq Int))):
    re_union (declare-fun re.union () (RegEx RegEx) RegEx)
    ((seq.to.re (seq.unit 10)), (seq.to.re (seq.unit 20)))
    
  (re.++ (seq.to.re (seq.unit 10)) (seq.to.re (seq.unit 20)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.++ ((RegEx (Seq Int)) (RegEx (Seq Int))) (RegEx (Seq Int))):
    re_concat (declare-fun re.++ () (RegEx RegEx) RegEx)
    ((seq.to.re (seq.unit 10)), (seq.to.re (seq.unit 20)))
    
  (re.range (seq.unit 10) (seq.unit 20))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 3 false false true
    (declare-fun re.range ((Seq Int) (Seq Int)) (RegEx (Seq Int))): re_range
    (declare-fun re.range () (Seq Seq) RegEx) ((seq.unit 10), (seq.unit 20))
    
  re.allchar
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 1 false false true
    (declare-fun re.allchar () (RegEx (Seq Int))): re_full_char_set
    (declare-fun re.allchar () () RegEx) ()
    
  ((_ re.loop 1 3) (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.loop ((RegEx (Seq Int))) (RegEx (Seq Int))): re_loop
    (declare-fun re.loop (Int 1 Int 3) (RegEx) RegEx)
    ((seq.to.re (seq.unit 10)))
    
  ((_ re.^ 2) (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.^ ((RegEx (Seq Int))) (RegEx (Seq Int))): re_power
    (declare-fun re.^ (Int 2) (RegEx) RegEx) ((seq.to.re (seq.unit 10)))
    
  (re.inter (seq.to.re (seq.unit 10)) (seq.to.re (seq.unit 20)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.inter ((RegEx (Seq Int)) (RegEx (Seq Int))) (RegEx (Seq Int))):
    re_intersect (declare-fun re.inter () (RegEx RegEx) RegEx)
    ((seq.to.re (seq.unit 10)), (seq.to.re (seq.unit 20)))
    
  (re.comp (seq.to.re (seq.unit 10)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.comp ((RegEx (Seq Int))) (RegEx (Seq Int))): re_complement
    (declare-fun re.comp () (RegEx) RegEx) ((seq.to.re (seq.unit 10)))
    
  (re.diff (seq.to.re (seq.unit 10)) (seq.to.re (seq.unit 20)))
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 4 false false true
    (declare-fun re.diff ((RegEx (Seq Int)) (RegEx (Seq Int))) (RegEx (Seq Int))):
    re_diff (declare-fun re.diff () (RegEx RegEx) RegEx)
    ((seq.to.re (seq.unit 10)), (seq.to.re (seq.unit 20)))
    
  re.empty
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 1 false false true
    (declare-fun re.empty () (RegEx (Seq Int))): re_empty_set
    (declare-fun re.empty () () RegEx) ()
    
  re.all
    (RegEx (Seq Int)) (RegEx (Seq Int)) (RegEx (Seq Int))
    true true 1 false false true
    (declare-fun re.all () (RegEx (Seq Int))): re_full_set
    (declare-fun re.all () () RegEx) ()
    
  
  === characters ===
  
  Unicode Unicode Char
  true
  (_ Char 105)
    Unicode Unicode Char
    true true 1 false false true
    (declare-fun Char () Unicode): char_const
    (declare-fun Char (Int 105) () Unicode) ()
    
  (_ Char 106)
    Unicode Unicode Char
    true true 1 false false true
    (declare-fun Char () Unicode): char_const
    (declare-fun Char (Int 106) () Unicode) ()
    
  (char.<= (_ Char 105) (_ Char 106))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun char.<= (Unicode Unicode) Bool): char_le
    (declare-fun char.<= () (Unicode Unicode) Bool)
    ((_ Char 105), (_ Char 106))
    
  (char.to_int (_ Char 105))
    Int Int Int
    true true 2 false false true
    (declare-fun char.to_int (Unicode) Int): char_to_int
    (declare-fun char.to_int () (Unicode) Int) ((_ Char 105))
    
  (char.to_bv (_ Char 105))
    (_ BitVec 18) (_ BitVec 18) (BitVec 18)
    true true 2 false false true
    (declare-fun char.to_bv (Unicode) (_ BitVec 18)): char_to_bv
    (declare-fun char.to_bv () (Unicode) bv) ((_ Char 105))
    
  (char.from_bv #b000000000001101001)
    Unicode Unicode Char
    true true 2 false false true
    (declare-fun char.from_bv ((_ BitVec 18)) Unicode): char_from_bv
    (declare-fun char.from_bv () (bv) Unicode) (#b000000000001101001)
    
  (char.is_digit (_ Char 105))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun char.is_digit (Unicode) Bool): char_is_digit
    (declare-fun char.is_digit () (Unicode) Bool) ((_ Char 105))
    
  
  === strings ===
  
  String String (Seq Char)
  true
  "foo"
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string: foo lstring: foo length: 3 contents: \u{66}\u{6f}\u{6f}
    
  "\u{f0}\u{9f}\u{a4}\u{98}"
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string: \u{f0}\u{9f}\u{a4}\u{98} lstring: 🤘 length: 4 contents: \u{f0}\u{9f}\u{a4}\u{98}
    
  "\u{f0}\u{9f}\u{a4}\u{98}"
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string: \u{f0}\u{9f}\u{a4}\u{98} lstring: 🤘 length: 4 contents: \u{f0}\u{9f}\u{a4}\u{98}
    
  "\u{f0}\u{9f}\u{a4}\u{98}"
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string: \u{f0}\u{9f}\u{a4}\u{98} lstring: 🤘 length: 4 contents: \u{f0}\u{9f}\u{a4}\u{98}
    
  ""
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string:  lstring:  length: 0 contents: 
    
  "\u{f0}\u{9f}\u{a4}\u{98}"
    String String (Seq Char)
    true true 1 false false true
    (declare-fun String () String): internal
    (declare-fun String (String) () String) ()
    string: \u{f0}\u{9f}\u{a4}\u{98} lstring: 🤘 length: 4 contents: \u{f0}\u{9f}\u{a4}\u{98}
    
  (str.< "\u{f0}\u{9f}\u{a4}\u{98}" "\u{f0}\u{9f}\u{a4}\u{98}")
    Bool Bool Bool
    true true 2 false false true
    (declare-fun str.< (String String) Bool): string_lt
    (declare-fun str.< () (String String) Bool)
    ("\u{f0}\u{9f}\u{a4}\u{98}", "\u{f0}\u{9f}\u{a4}\u{98}")
    
  (str.<= "\u{f0}\u{9f}\u{a4}\u{98}" "\u{f0}\u{9f}\u{a4}\u{98}")
    Bool Bool Bool
    true true 2 false false true
    (declare-fun str.<= (String String) Bool): string_le
    (declare-fun str.<= () (String String) Bool)
    ("\u{f0}\u{9f}\u{a4}\u{98}", "\u{f0}\u{9f}\u{a4}\u{98}")
    
  (str.to_int "\u{f0}\u{9f}\u{a4}\u{98}")
    Int Int Int
    true true 2 false false true
    (declare-fun str.to_int (String) Int): str_to_int
    (declare-fun str.to_int () (String) Int) ("\u{f0}\u{9f}\u{a4}\u{98}")
    
  (str.from_int 2)
    String String (Seq Char)
    true true 2 false false true
    (declare-fun str.from_int (Int) String): int_to_str
    (declare-fun str.from_int () (Int) String) (2)
    
  (str.to_code "\u{f0}\u{9f}\u{a4}\u{98}")
    Int Int Int
    true true 2 false false true
    (declare-fun str.to_code (String) Int): str_to_code
    (declare-fun str.to_code () (String) Int) ("\u{f0}\u{9f}\u{a4}\u{98}")
    
  (str.from_code 4)
    String String (Seq Char)
    true true 2 false false true
    (declare-fun str.from_code (Int) String): str_from_code
    (declare-fun str.from_code () (Int) String) (4)
    
  (str.from_ubv #b01)
    String String (Seq Char)
    true true 2 false false true
    (declare-fun str.from_ubv ((_ BitVec 2)) String): ubv_to_str
    (declare-fun str.from_ubv () (bv) String) (#b01)
    
  (str.from_sbv #b01)
    String String (Seq Char)
    true true 2 false false true
    (declare-fun str.from_sbv ((_ BitVec 2)) String): sbv_to_str
    (declare-fun str.from_sbv () (bv) String) (#b01)
    
  
