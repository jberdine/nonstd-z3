Test Z3 floating-point arithmetic APIs

  $ ./test_fpa.exe
  
  === floating-point arithmetic ===
  
  RoundingMode RoundingMode RoundingMode
  roundNearestTiesToEven
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundNearestTiesToEven int: - uint: - int64: - uint64: - rational int64: - string: roundNearestTiesToEven decimal: roundNearestTiesToEven
    (declare-fun roundNearestTiesToEven () RoundingMode):
    fpa_rm_nearest_ties_to_even
    (declare-fun roundNearestTiesToEven () () RoundingMode)
    
  roundNearestTiesToEven
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundNearestTiesToEven int: - uint: - int64: - uint64: - rational int64: - string: roundNearestTiesToEven decimal: roundNearestTiesToEven
    (declare-fun roundNearestTiesToEven () RoundingMode):
    fpa_rm_nearest_ties_to_even
    (declare-fun roundNearestTiesToEven () () RoundingMode)
    
  roundNearestTiesToAway
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundNearestTiesToAway int: - uint: - int64: - uint64: - rational int64: - string: roundNearestTiesToAway decimal: roundNearestTiesToAway
    (declare-fun roundNearestTiesToAway () RoundingMode):
    fpa_rm_nearest_ties_to_away
    (declare-fun roundNearestTiesToAway () () RoundingMode)
    
  roundNearestTiesToAway
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundNearestTiesToAway int: - uint: - int64: - uint64: - rational int64: - string: roundNearestTiesToAway decimal: roundNearestTiesToAway
    (declare-fun roundNearestTiesToAway () RoundingMode):
    fpa_rm_nearest_ties_to_away
    (declare-fun roundNearestTiesToAway () () RoundingMode)
    
  roundTowardPositive
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardPositive int: - uint: - int64: - uint64: - rational int64: - string: roundTowardPositive decimal: roundTowardPositive
    (declare-fun roundTowardPositive () RoundingMode): fpa_rm_toward_positive
    (declare-fun roundTowardPositive () () RoundingMode)
    
  roundTowardPositive
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardPositive int: - uint: - int64: - uint64: - rational int64: - string: roundTowardPositive decimal: roundTowardPositive
    (declare-fun roundTowardPositive () RoundingMode): fpa_rm_toward_positive
    (declare-fun roundTowardPositive () () RoundingMode)
    
  roundTowardNegative
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardNegative int: - uint: - int64: - uint64: - rational int64: - string: roundTowardNegative decimal: roundTowardNegative
    (declare-fun roundTowardNegative () RoundingMode): fpa_rm_toward_negative
    (declare-fun roundTowardNegative () () RoundingMode)
    
  roundTowardNegative
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardNegative int: - uint: - int64: - uint64: - rational int64: - string: roundTowardNegative decimal: roundTowardNegative
    (declare-fun roundTowardNegative () RoundingMode): fpa_rm_toward_negative
    (declare-fun roundTowardNegative () () RoundingMode)
    
  roundTowardZero
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardZero int: - uint: - int64: - uint64: - rational int64: - string: roundTowardZero decimal: roundTowardZero
    (declare-fun roundTowardZero () RoundingMode): fpa_rm_toward_zero
    (declare-fun roundTowardZero () () RoundingMode)
    
  roundTowardZero
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundTowardZero int: - uint: - int64: - uint64: - rational int64: - string: roundTowardZero decimal: roundTowardZero
    (declare-fun roundTowardZero () RoundingMode): fpa_rm_toward_zero
    (declare-fun roundTowardZero () () RoundingMode)
    
  roundNearestTiesToAway
    RoundingMode RoundingMode RoundingMode
    true true 1 true false true
    ast: roundNearestTiesToAway int: - uint: - int64: - uint64: - rational int64: - string: roundNearestTiesToAway decimal: roundNearestTiesToAway
    (declare-fun roundNearestTiesToAway () RoundingMode):
    fpa_rm_nearest_ties_to_away
    (declare-fun roundNearestTiesToAway () () RoundingMode)
    
  (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
  (_ FloatingPoint 5 11) (_ FloatingPoint 5 11) (FloatingPoint 5 11)
  (_ FloatingPoint 5 11) (_ FloatingPoint 5 11) (FloatingPoint 5 11)
  (_ FloatingPoint 8 24) (_ FloatingPoint 8 24) (FloatingPoint 8 24)
  (_ FloatingPoint 8 24) (_ FloatingPoint 8 24) (FloatingPoint 8 24)
  (_ FloatingPoint 11 53) (_ FloatingPoint 11 53) (FloatingPoint 11 53)
  (_ FloatingPoint 11 53) (_ FloatingPoint 11 53) (FloatingPoint 11 53)
  (_ FloatingPoint 15 113) (_ FloatingPoint 15 113) (FloatingPoint 15 113)
  (_ FloatingPoint 15 113) (_ FloatingPoint 15 113) (FloatingPoint 15 113)
  (_ NaN 3 5)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    ¬normal ∧ ¬subnormal NaN
    (declare-fun NaN () (_ FloatingPoint 3 5)): fpa_nan
    (declare-fun NaN () () FloatingPoint) ()
    
  (_ -oo 3 5)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    ¬normal ∧ ¬subnormal -∞
    - 0 e 4
    - 0 e 4
    #b1 #x0 e #b100
    (declare-fun -oo () (_ FloatingPoint 3 5)): fpa_minus_inf
    (declare-fun -oo () () FloatingPoint) ()
    
  (_ +oo 3 5)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    ¬normal ∧ ¬subnormal +∞
    + 0 e 4
    + 0 e 4
    #b0 #x0 e #b100
    (declare-fun +oo () (_ FloatingPoint 3 5)): fpa_plus_inf
    (declare-fun +oo () () FloatingPoint) ()
    
  (_ -zero 3 5)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    ¬normal ∧ ¬subnormal -0
    - 1 e 0
    - 0 e 0
    #b1 #x0 e #b000
    (declare-fun -zero () (_ FloatingPoint 3 5)): fpa_minus_zero
    (declare-fun -zero () () FloatingPoint) ()
    
  (_ +zero 3 5)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    ¬normal ∧ ¬subnormal +0
    + 1 e 0
    + 0 e 0
    #b0 #x0 e #b000
    (declare-fun +zero () (_ FloatingPoint 3 5)): fpa_plus_zero
    (declare-fun +zero () () FloatingPoint) ()
    
  (_ BitVec 3) (_ BitVec 3) (BitVec 3)
  (_ BitVec 5) (_ BitVec 5) (BitVec 5)
  (fp #b0 #b010 #b01011)
    (_ FloatingPoint 3 6) (_ FloatingPoint 3 6) (FloatingPoint 3 6)
    true true 2 false false true
    ast: (fp #b0 #b010 #b01011) int: - uint: - int64: - uint64: - rational int64: -
    (declare-fun fp ((_ BitVec 1) (_ BitVec 3) (_ BitVec 5)) (_ FloatingPoint 3 6)):
    fpa_fp (declare-fun fp () (bv bv bv) FloatingPoint)
    
  (_ FloatingPoint 3 6) (_ FloatingPoint 3 6) (FloatingPoint 3 6)
  (fp #b0 #b100 #x9)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    + 1.5625 e 1
    + 9 e 1
    #b0 #x9 e #b001
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp #b1 #b100 #x9)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    - 1.5625 e 1
    - 9 e 1
    #b1 #x9 e #b001
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp #b0 #b100 #x9)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    + 1.5625 e 1
    + 9 e 1
    #b0 #x9 e #b001
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp #b0 #b100 #x0)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    + 1 e 1
    + 0 e 1
    #b0 #x0 e #b001
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp #b1 #b101 #x3)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    - 1.1875 e 2
    - 3 e 2
    #b1 #x3 e #b010
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp #b0 #b010 #x4)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 1 true false true
    + 1.25 e -1
    + 4 e -1
    #b0 #x4 e #b111
    (declare-fun fp.numeral () (_ FloatingPoint 3 5)): fpa_num
    (declare-fun fp.numeral (Internal) () FloatingPoint) ()
    
  (fp.abs (fp #b0 #b100 #x9))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.abs ((_ FloatingPoint 3 5)) (_ FloatingPoint 3 5)): fpa_abs
    (declare-fun fp.abs () (FloatingPoint) FloatingPoint) ((fp #b0 #b100 #x9))
    
  (fp.neg (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.neg ((_ FloatingPoint 3 5)) (_ FloatingPoint 3 5)): fpa_neg
    (declare-fun fp.neg () (FloatingPoint) FloatingPoint) ((fp #b0 #b100 #x0))
    
  (fp.add roundNearestTiesToEven (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.add
               (RoundingMode (_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_add
    (declare-fun fp.add ()
                 (RoundingMode FloatingPoint FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.sub roundNearestTiesToEven (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.sub
               (RoundingMode (_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_sub
    (declare-fun fp.sub ()
                 (RoundingMode FloatingPoint FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.mul roundNearestTiesToEven (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.mul
               (RoundingMode (_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_mul
    (declare-fun fp.mul ()
                 (RoundingMode FloatingPoint FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.div roundNearestTiesToEven (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.div
               (RoundingMode (_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_div
    (declare-fun fp.div ()
                 (RoundingMode FloatingPoint FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.fma roundNearestTiesToEven
          (fp #b0 #b100 #x9)
          (fp #b0 #b100 #x0)
          (fp #b1 #b100 #x9))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.fma
               (RoundingMode
                (_ FloatingPoint 3 5)
                (_ FloatingPoint 3 5)
                (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_fma
    (declare-fun fp.fma ()
                 (RoundingMode FloatingPoint FloatingPoint FloatingPoint)
                  FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9), (fp #b0 #b100 #x0),
     (fp #b1 #b100 #x9))
    
  (fp.sqrt roundNearestTiesToEven (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.sqrt (RoundingMode (_ FloatingPoint 3 5)) (_ FloatingPoint 3 5)):
    fpa_sqrt
    (declare-fun fp.sqrt () (RoundingMode FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x0))
    
  (fp.rem (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.rem
               ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_rem (declare-fun fp.rem () (FloatingPoint FloatingPoint) FloatingPoint)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.roundToIntegral roundNearestTiesToEven (fp #b0 #b100 #x9))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.roundToIntegral
               (RoundingMode (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_round_to_integral
    (declare-fun fp.roundToIntegral ()
                 (RoundingMode FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9))
    
  (fp.min (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.min
               ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_min (declare-fun fp.min () (FloatingPoint FloatingPoint) FloatingPoint)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.max (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun fp.max
               ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5))
               (_ FloatingPoint 3 5)):
    fpa_max (declare-fun fp.max () (FloatingPoint FloatingPoint) FloatingPoint)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.leq (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.leq ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5)) Bool):
    fpa_le (declare-fun fp.leq () (FloatingPoint FloatingPoint) Bool)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.lt (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.lt ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5)) Bool):
    fpa_lt (declare-fun fp.lt () (FloatingPoint FloatingPoint) Bool)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.geq (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.geq ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5)) Bool):
    fpa_ge (declare-fun fp.geq () (FloatingPoint FloatingPoint) Bool)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.gt (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.gt ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5)) Bool):
    fpa_gt (declare-fun fp.gt () (FloatingPoint FloatingPoint) Bool)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.eq (fp #b0 #b100 #x9) (fp #b0 #b100 #x0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.eq ((_ FloatingPoint 3 5) (_ FloatingPoint 3 5)) Bool):
    fpa_eq (declare-fun fp.eq () (FloatingPoint FloatingPoint) Bool)
    ((fp #b0 #b100 #x9), (fp #b0 #b100 #x0))
    
  (fp.isNormal (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isNormal ((_ FloatingPoint 3 5)) Bool): fpa_is_normal
    (declare-fun fp.isNormal () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isSubnormal (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isSubnormal ((_ FloatingPoint 3 5)) Bool): fpa_is_subnormal
    (declare-fun fp.isSubnormal () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isZero (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isZero ((_ FloatingPoint 3 5)) Bool): fpa_is_zero
    (declare-fun fp.isZero () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isInfinite (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isInfinite ((_ FloatingPoint 3 5)) Bool): fpa_is_inf
    (declare-fun fp.isInfinite () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isNaN (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isNaN ((_ FloatingPoint 3 5)) Bool): fpa_is_nan
    (declare-fun fp.isNaN () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isNegative (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isNegative ((_ FloatingPoint 3 5)) Bool): fpa_is_negative
    (declare-fun fp.isNegative () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.isPositive (fp #b0 #b100 #x9))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun fp.isPositive ((_ FloatingPoint 3 5)) Bool): fpa_is_positive
    (declare-fun fp.isPositive () (FloatingPoint) Bool) ((fp #b0 #b100 #x9))
    
  (fp.to_ieee_bv (fp #b0 #b100 #x9))
    (_ BitVec 8) (_ BitVec 8) (BitVec 8)
    true true 2 false false true
    (declare-fun fp.to_ieee_bv ((_ FloatingPoint 3 5)) (_ BitVec 8)):
    fpa_to_ieee_bv (declare-fun fp.to_ieee_bv () (FloatingPoint) bv)
    ((fp #b0 #b100 #x9))
    
  ((_ to_fp 3 5) (fp.to_ieee_bv (fp #b0 #b100 #x9)))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 3 false false true
    (declare-fun to_fp ((_ BitVec 8)) (_ FloatingPoint 3 5)): fpa_to_fp
    (declare-fun to_fp (Int 3 Int 5) (bv) FloatingPoint)
    ((fp.to_ieee_bv (fp #b0 #b100 #x9)))
    
  ((_ to_fp 3 5) roundNearestTiesToEven (fp #b0 #b010 #b01011))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 3 false false true
    (declare-fun to_fp (RoundingMode (_ FloatingPoint 3 6)) (_ FloatingPoint 3 5)):
    fpa_to_fp
    (declare-fun to_fp (Int 3 Int 5) (RoundingMode FloatingPoint) FloatingPoint)
    (roundNearestTiesToEven, (fp #b0 #b010 #b01011))
    
  ((_ to_fp 3 5) roundNearestTiesToEven (/ 2.0 3.0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun to_fp (RoundingMode Real) (_ FloatingPoint 3 5)): fpa_to_fp
    (declare-fun to_fp (Int 3 Int 5) (RoundingMode Real) FloatingPoint)
    (roundNearestTiesToEven, (/ 2.0 3.0))
    
  ((_ to_fp 3 5) roundNearestTiesToEven 2 (/ 2.0 3.0))
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun to_fp (RoundingMode Int Real) (_ FloatingPoint 3 5)):
    fpa_to_fp
    (declare-fun to_fp (Int 3 Int 5) (RoundingMode Int Real) FloatingPoint)
    (roundNearestTiesToEven, 2, (/ 2.0 3.0))
    
  ((_ to_fp 3 5) roundNearestTiesToEven #b01011)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun to_fp (RoundingMode (_ BitVec 5)) (_ FloatingPoint 3 5)):
    fpa_to_fp (declare-fun to_fp (Int 3 Int 5) (RoundingMode bv) FloatingPoint)
    (roundNearestTiesToEven, #b01011)
    
  ((_ to_fp_unsigned 3 5) roundNearestTiesToEven #b01011)
    (_ FloatingPoint 3 5) (_ FloatingPoint 3 5) (FloatingPoint 3 5)
    true true 2 false false true
    (declare-fun to_fp_unsigned (RoundingMode (_ BitVec 5)) (_ FloatingPoint 3 5)):
    fpa_to_fp_unsigned
    (declare-fun to_fp_unsigned (Int 3 Int 5) (RoundingMode bv) FloatingPoint)
    (roundNearestTiesToEven, #b01011)
    
  ((_ fp.to_ubv 8) roundNearestTiesToEven (fp #b0 #b100 #x9))
    (_ BitVec 8) (_ BitVec 8) (BitVec 8)
    true true 2 false false true
    (declare-fun fp.to_ubv (RoundingMode (_ FloatingPoint 3 5)) (_ BitVec 8)):
    fpa_to_ubv (declare-fun fp.to_ubv (Int 8) (RoundingMode FloatingPoint) bv)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9))
    
  ((_ fp.to_sbv 8) roundNearestTiesToEven (fp #b0 #b100 #x9))
    (_ BitVec 8) (_ BitVec 8) (BitVec 8)
    true true 2 false false true
    (declare-fun fp.to_sbv (RoundingMode (_ FloatingPoint 3 5)) (_ BitVec 8)):
    fpa_to_sbv (declare-fun fp.to_sbv (Int 8) (RoundingMode FloatingPoint) bv)
    (roundNearestTiesToEven, (fp #b0 #b100 #x9))
    
  (fp.to_real (fp #b0 #b100 #x9))
    Real Real Real
    true true 2 false false true
    (declare-fun fp.to_real ((_ FloatingPoint 3 5)) Real): fpa_to_real
    (declare-fun fp.to_real () (FloatingPoint) Real) ((fp #b0 #b100 #x9))
    
  

