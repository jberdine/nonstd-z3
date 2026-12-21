Test complex

  $ ./test_complex.exe
  
  === complex numbers ===
  
  Complex Complex Complex
  (complex.make (/ 1.0 2.0) 3.0)
    Complex Complex Complex
    true true 2 false false true
    ast: (complex.make (/ 1.0 2.0) 3.0) int: - uint: - int64: - uint64: - rational int64: -
    (declare-fun complex.make (Real Real) Complex): complex
    (declare-fun complex.make () (Real Real) Complex)
    
  (complex.real (complex.make (/ 1.0 2.0) 3.0))
    Real Real Real
    true true 3 false false true
    (declare-fun complex.real (Complex) Real): real_part
    (declare-fun complex.real () (Complex) Real)
    ((complex.make (/ 1.0 2.0) 3.0))
    
  (complex.imag (complex.make (/ 1.0 2.0) 3.0))
    Real Real Real
    true true 3 false false true
    (declare-fun complex.imag (Complex) Real): imag_part
    (declare-fun complex.imag () (Complex) Real)
    ((complex.make (/ 1.0 2.0) 3.0))
    
  (/ 1.0 2.0)
    Real Real Real
    true true 1 true false true
    ast: (/ 1.0 2.0) int: - uint: - int64: - uint64: - rational int64: 1/2 double: 0.500000 numerator: 1 denominator: 2 string: 1/2 decimal: 0.5
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 1/2 Int 0) () Real)
    
  3.0
    Real Real Real
    true true 1 true false true
    ast: 3.0 int: 3 uint: 3 int64: 3 uint64: 3 rational int64: 3/1 double: 3.000000 numerator: 3 denominator: 1 binary: 11 string: 3 decimal: 3
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 3 Int 0) () Real)
    
  
  === complex solving ===
  
  true
  false
  
