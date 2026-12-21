Test finite_field

  $ ./test_finite_field.exe
  
  === finite field sorts ===
  
  (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
  5
  (_ FiniteField 170141183460469231731687303715884105727) (_ FiniteField 170141183460469231731687303715884105727)
  (FiniteField 170141183460469231731687303715884105727)
  170141183460469231731687303715884105727
  not a prime: FiniteField modulus must be prime
  
  === finite field operations ===
  
  (as ff3 (_ FiniteField 5))
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 1 true false true
    ast: (as ff3 (_ FiniteField 5)) int: 3 uint: 3 int64: 3 uint64: 3 rational int64: 3/1 binary: 11 string: 3 decimal: 3
    (declare-fun ff () (_ FiniteField 5)): ff_num
    (declare-fun ff (Rational 3) () FiniteField)
    
  (ff.add x y (as ff3 (_ FiniteField 5)))
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 2 false false true
    (declare-fun ff.add ((_ FiniteField 5) (_ FiniteField 5)) (_ FiniteField 5)):
    ff_add (declare-fun ff.add () (FiniteField FiniteField) FiniteField)
    (x, y, (as ff3 (_ FiniteField 5)))
    
  (ff.mul x y)
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 2 false false true
    (declare-fun ff.mul ((_ FiniteField 5) (_ FiniteField 5)) (_ FiniteField 5)):
    ff_mul (declare-fun ff.mul () (FiniteField FiniteField) FiniteField) (
    x, y)
    
  (ff.neg x)
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 2 false false true
    (declare-fun ff.neg ((_ FiniteField 5)) (_ FiniteField 5)): ff_neg
    (declare-fun ff.neg () (FiniteField) FiniteField) (x)
    
  (ff.bitsum x y (as ff3 (_ FiniteField 5)))
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 2 false false true
    (declare-fun ff.bitsum
               ((_ FiniteField 5) (_ FiniteField 5) (_ FiniteField 5))
               (_ FiniteField 5)):
    ff_bitsum
    (declare-fun ff.bitsum () (FiniteField FiniteField FiniteField) FiniteField)
    (x, y, (as ff3 (_ FiniteField 5)))
    
  (as ff1 (_ FiniteField 5))
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 1 true false true
    ast: (as ff1 (_ FiniteField 5)) int: 1 uint: 1 int64: 1 uint64: 1 rational int64: 1/1 binary: 1 string: 1 decimal: 1
    (declare-fun ff () (_ FiniteField 5)): ff_num
    (declare-fun ff (Rational 1) () FiniteField)
    
  
  === finite field solving ===
  
  4: true
  (as ff4 (_ FiniteField 5))
    (_ FiniteField 5) (_ FiniteField 5) (FiniteField 5)
    true true 1 true false true
    ast: (as ff4 (_ FiniteField 5)) int: 4 uint: 4 int64: 4 uint64: 4 rational int64: 4/1 binary: 100 string: 4 decimal: 4
    (declare-fun ff () (_ FiniteField 5)): ff_num
    (declare-fun ff (Rational 4) () FiniteField)
    
  2: false
  
