Test Z3 bitvector APIs

  $ ./test_bitvectors.exe
  
  === bitvectors ===
  
  (_ BitVec 4) (_ BitVec 4) (BitVec 4)
  #x0
    (_ BitVec 4) (_ BitVec 4) (BitVec 4)
    true true 1 true false true
    ast: #x0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 binary: 0 string: 0 decimal: 0
    (declare-fun bv () (_ BitVec 4)): bnum
    (declare-fun bv (Rational 0 Int 4) () bv)
    
  #x1
    (_ BitVec 4) (_ BitVec 4) (BitVec 4)
    true true 1 true false true
    ast: #x1 int: 1 uint: 1 int64: 1 uint64: 1 rational int64: 1/1 binary: 1 string: 1 decimal: 1
    (declare-fun bv () (_ BitVec 4)): bnum
    (declare-fun bv (Rational 1 Int 4) () bv)
    
  #b010
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 1 true false true
    ast: #b010 int: 2 uint: 2 int64: 2 uint64: 2 rational int64: 2/1 binary: 10 string: 2 decimal: 2
    (declare-fun bv () (_ BitVec 3)): bnum
    (declare-fun bv (Rational 2 Int 3) () bv)
    
  #b101
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 1 true false true
    ast: #b101 int: 5 uint: 5 int64: 5 uint64: 5 rational int64: 5/1 binary: 101 string: 5 decimal: 5
    (declare-fun bv () (_ BitVec 3)): bnum
    (declare-fun bv (Rational 5 Int 3) () bv)
    
  #x5
    (_ BitVec 4) (_ BitVec 4) (BitVec 4)
    true true 1 true false true
    ast: #x5 int: 5 uint: 5 int64: 5 uint64: 5 rational int64: 5/1 binary: 101 string: 5 decimal: 5
    (declare-fun bv () (_ BitVec 4)): bnum
    (declare-fun bv (Rational 5 Int 4) () bv)
    
  #b01011
    (_ BitVec 5) (_ BitVec 5) (BitVec 5)
    true true 1 true false true
    ast: #b01011 int: 11 uint: 11 int64: 11 uint64: 11 rational int64: 11/1 binary: 1011 string: 11 decimal: 11
    (declare-fun bv () (_ BitVec 5)): bnum
    (declare-fun bv (Rational 11 Int 5) () bv)
    
  (bvnot #b010)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvnot ((_ BitVec 3)) (_ BitVec 3)): bnot
    (declare-fun bvnot () (bv) bv) (#b010)
    
  (bvredand #b010)
    (_ BitVec 1) (_ BitVec 1) (BitVec 1)
    true true 2 false false true
    (declare-fun bvredand ((_ BitVec 3)) (_ BitVec 1)): bredand
    (declare-fun bvredand () (bv) bv) (#b010)
    
  (bvredor #b010)
    (_ BitVec 1) (_ BitVec 1) (BitVec 1)
    true true 2 false false true
    (declare-fun bvredor ((_ BitVec 3)) (_ BitVec 1)): bredor
    (declare-fun bvredor () (bv) bv) (#b010)
    
  (bvand #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvand ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): band
    (declare-fun bvand () (bv bv) bv) (#b010, #b101)
    
  (bvor #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvor ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bor
    (declare-fun bvor () (bv bv) bv) (#b010, #b101)
    
  (bvxor #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvxor ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bxor
    (declare-fun bvxor () (bv bv) bv) (#b010, #b101)
    
  (bvnand #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvnand ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bnand
    (declare-fun bvnand () (bv bv) bv) (#b010, #b101)
    
  (bvnor #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvnor ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bnor
    (declare-fun bvnor () (bv bv) bv) (#b010, #b101)
    
  (bvxnor #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvxnor ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bxnor
    (declare-fun bvxnor () (bv bv) bv) (#b010, #b101)
    
  (bvneg #b010)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvneg ((_ BitVec 3)) (_ BitVec 3)): bneg
    (declare-fun bvneg () (bv) bv) (#b010)
    
  (bvadd #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvadd ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): badd
    (declare-fun bvadd () (bv bv) bv) (#b010, #b101)
    
  (bvsub #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvsub ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bsub
    (declare-fun bvsub () (bv bv) bv) (#b010, #b101)
    
  (bvmul #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvmul ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bmul
    (declare-fun bvmul () (bv bv) bv) (#b010, #b101)
    
  (bvudiv #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvudiv ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): budiv
    (declare-fun bvudiv () (bv bv) bv) (#b010, #b101)
    
  (bvsdiv #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvsdiv ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bsdiv
    (declare-fun bvsdiv () (bv bv) bv) (#b010, #b101)
    
  (bvurem #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvurem ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): burem
    (declare-fun bvurem () (bv bv) bv) (#b010, #b101)
    
  (bvsrem #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvsrem ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bsrem
    (declare-fun bvsrem () (bv bv) bv) (#b010, #b101)
    
  (bvsmod #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvsmod ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bsmod
    (declare-fun bvsmod () (bv bv) bv) (#b010, #b101)
    
  (bvult #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvult ((_ BitVec 3) (_ BitVec 3)) Bool): ult
    (declare-fun bvult () (bv bv) Bool) (#b010, #b101)
    
  (bvslt #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvslt ((_ BitVec 3) (_ BitVec 3)) Bool): slt
    (declare-fun bvslt () (bv bv) Bool) (#b010, #b101)
    
  (bvule #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvule ((_ BitVec 3) (_ BitVec 3)) Bool): uleq
    (declare-fun bvule () (bv bv) Bool) (#b010, #b101)
    
  (bvsle #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvsle ((_ BitVec 3) (_ BitVec 3)) Bool): sleq
    (declare-fun bvsle () (bv bv) Bool) (#b010, #b101)
    
  (bvuge #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvuge ((_ BitVec 3) (_ BitVec 3)) Bool): ugeq
    (declare-fun bvuge () (bv bv) Bool) (#b010, #b101)
    
  (bvsge #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvsge ((_ BitVec 3) (_ BitVec 3)) Bool): sgeq
    (declare-fun bvsge () (bv bv) Bool) (#b010, #b101)
    
  (bvugt #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvugt ((_ BitVec 3) (_ BitVec 3)) Bool): ugt
    (declare-fun bvugt () (bv bv) Bool) (#b010, #b101)
    
  (bvsgt #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvsgt ((_ BitVec 3) (_ BitVec 3)) Bool): sgt
    (declare-fun bvsgt () (bv bv) Bool) (#b010, #b101)
    
  (concat #b010 #b101)
    (_ BitVec 6) (_ BitVec 6) (BitVec 6)
    true true 2 false false true
    (declare-fun concat ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 6)): concat
    (declare-fun concat () (bv bv) bv) (#b010, #b101)
    
  ((_ extract 2 1) #b010)
    (_ BitVec 2) (_ BitVec 2) (BitVec 2)
    true true 2 false false true
    (declare-fun extract ((_ BitVec 3)) (_ BitVec 2)): extract
    (declare-fun extract (Int 2 Int 1) (bv) bv) (#b010)
    
  ((_ sign_extend 4) #b101)
    (_ BitVec 7) (_ BitVec 7) (BitVec 7)
    true true 2 false false true
    (declare-fun sign_extend ((_ BitVec 3)) (_ BitVec 7)): sign_ext
    (declare-fun sign_extend (Int 4) (bv) bv) (#b101)
    
  ((_ zero_extend 4) #b101)
    (_ BitVec 7) (_ BitVec 7) (BitVec 7)
    true true 2 false false true
    (declare-fun zero_extend ((_ BitVec 3)) (_ BitVec 7)): zero_ext
    (declare-fun zero_extend (Int 4) (bv) bv) (#b101)
    
  ((_ repeat 4) #b101)
    (_ BitVec 12) (_ BitVec 12) (BitVec 12)
    true true 2 false false true
    (declare-fun repeat ((_ BitVec 3)) (_ BitVec 12)): repeat
    (declare-fun repeat (Int 4) (bv) bv) (#b101)
    
  ((_ bit2bool 1) #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bit2bool ((_ BitVec 3)) Bool): bit2bool
    (declare-fun bit2bool (Int 1) (bv) Bool) (#b101)
    
  (bvshl #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvshl ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bshl
    (declare-fun bvshl () (bv bv) bv) (#b010, #b101)
    
  (bvlshr #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvlshr ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): blshr
    (declare-fun bvlshr () (bv bv) bv) (#b010, #b101)
    
  (bvashr #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun bvashr ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)): bashr
    (declare-fun bvashr () (bv bv) bv) (#b010, #b101)
    
  ((_ rotate_left 1) #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun rotate_left ((_ BitVec 3)) (_ BitVec 3)): rotate_left
    (declare-fun rotate_left (Int 1) (bv) bv) (#b101)
    
  ((_ rotate_right 1) #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun rotate_right ((_ BitVec 3)) (_ BitVec 3)): rotate_right
    (declare-fun rotate_right (Int 1) (bv) bv) (#b101)
    
  (ext_rotate_left #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun ext_rotate_left ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)):
    ext_rotate_left (declare-fun ext_rotate_left () (bv bv) bv) (#b010, #b101)
    
  (ext_rotate_right #b010 #b101)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun ext_rotate_right ((_ BitVec 3) (_ BitVec 3)) (_ BitVec 3)):
    ext_rotate_right (declare-fun ext_rotate_right () (bv bv) bv)
    (#b010, #b101)
    
  ((_ int_to_bv 3) 2)
    (_ BitVec 3) (_ BitVec 3) (BitVec 3)
    true true 2 false false true
    (declare-fun int_to_bv (Int) (_ BitVec 3)): int2bv
    (declare-fun int_to_bv (Int 3) (Int) bv) (2)
    
  (ubv_to_int #b101)
    Int Int Int
    true true 2 false false true
    (declare-fun ubv_to_int ((_ BitVec 3)) Int): bv2int
    (declare-fun ubv_to_int () (bv) Int) (#b101)
    
  (ite (bvslt #b010 #b000) (- (ubv_to_int #b010) 8) (ubv_to_int #b010))
    Int Int Int
    true true 4 false false true
    (declare-fun ite (Bool Int Int) Int): ite
    (declare-fun if () (Bool Int Int) Int)
    ((bvslt #b010 #b000), (- (ubv_to_int #b010) 8), (ubv_to_int #b010))
    
  (= ((_ extract 3 3) (bvadd ((_ zero_extend 1) #b010) ((_ zero_extend 1) #b101)))
     #b0)
    Bool Bool Bool
    true true 5 false false true
    (declare-fun = ((_ BitVec 1) (_ BitVec 1)) Bool): eq
    (declare-fun = () (bv bv) Bool)
    (((_ extract 3 3) (bvadd ((_ zero_extend 1) #b010) ((_ zero_extend 1) #b101))),
     #b0)
    
  (=> (and (bvslt #b000 #b010) (bvslt #b000 #b101))
      (bvslt #b000 (bvadd #b010 #b101)))
    Bool Bool Bool
    true true 4 false false true
    (declare-fun => (Bool Bool) Bool): implies
    (declare-fun => () (Bool Bool) Bool)
    ((and (bvslt #b000 #b010) (bvslt #b000 #b101)),
     (bvslt #b000 (bvadd #b010 #b101)))
    
  (=> (and (bvslt #b010 #b000) (bvslt #b101 #b000))
      (bvslt (bvadd #b010 #b101) #b000))
    Bool Bool Bool
    true true 4 false false true
    (declare-fun => (Bool Bool) Bool): implies
    (declare-fun => () (Bool Bool) Bool)
    ((and (bvslt #b010 #b000) (bvslt #b101 #b000)),
     (bvslt (bvadd #b010 #b101) #b000))
    
  (ite (= #b101 (bvshl #b001 #b010))
       (bvslt #b010 #b000)
       (=> (and (bvslt #b000 #b010) (bvslt #b000 (bvneg #b101)))
           (bvslt #b000 (bvadd #b010 (bvneg #b101)))))
    Bool Bool Bool
    true true 6 false false true
    (declare-fun ite (Bool Bool Bool) Bool): ite
    (declare-fun if () (Bool Bool Bool) Bool)
    ((= #b101 (bvshl #b001 #b010)), (bvslt #b010 #b000),
     (=> (and (bvslt #b000 #b010) (bvslt #b000 (bvneg #b101)))
      (bvslt #b000 (bvadd #b010 (bvneg #b101)))))
    
  (bvule #b101 #b010)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvule ((_ BitVec 3) (_ BitVec 3)) Bool): uleq
    (declare-fun bvule () (bv bv) Bool) (#b101, #b010)
    
  (=> (bvslt #b000 #b101)
      (=> (and (bvslt #b010 #b000) (bvslt (bvneg #b101) #b000))
          (bvslt (bvadd #b010 (bvneg #b101)) #b000)))
    Bool Bool Bool
    true true 6 false false true
    (declare-fun => (Bool Bool) Bool): implies
    (declare-fun => () (Bool Bool) Bool)
    ((bvslt #b000 #b101),
     (=> (and (bvslt #b010 #b000) (bvslt (bvneg #b101) #b000))
      (bvslt (bvadd #b010 (bvneg #b101)) #b000)))
    
  (not (and (= #b010 (bvshl #b001 #b010)) (= #b101 #b111)))
    Bool Bool Bool
    true true 5 false false true
    (declare-fun not (Bool) Bool): not (declare-fun not () (Bool) Bool)
    ((and (= #b010 (bvshl #b001 #b010)) (= #b101 #b111)))
    
  (not (= #b010 (bvshl #b001 #b010)))
    Bool Bool Bool
    true true 4 false false true
    (declare-fun not (Bool) Bool): not (declare-fun not () (Bool) Bool)
    ((= #b010 (bvshl #b001 #b010)))
    
  (bvumul_noovfl #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvumul_noovfl ((_ BitVec 3) (_ BitVec 3)) Bool): bumul_no_ovfl
    (declare-fun bvumul_noovfl () (bv bv) Bool) (#b010, #b101)
    
  (bvsmul_noovfl #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvsmul_noovfl ((_ BitVec 3) (_ BitVec 3)) Bool): bsmul_no_ovfl
    (declare-fun bvsmul_noovfl () (bv bv) Bool) (#b010, #b101)
    
  (bvsmul_noudfl #b010 #b101)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun bvsmul_noudfl ((_ BitVec 3) (_ BitVec 3)) Bool): bsmul_no_udfl
    (declare-fun bvsmul_noudfl () (bv bv) Bool) (#b010, #b101)
    
  true false
  
