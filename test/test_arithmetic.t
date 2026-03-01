Test Z3 arithmetic (integers, reals, algebraic numbers)

  $ ./test_arithmetic.exe
  
  === integers ===
  
  Int Int Int
  0
    Int Int Int
    true true 1 true false true
    ast: 0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 double: 0.000000 numerator: 0 denominator: 1 binary: 0 string: 0 decimal: 0
    (declare-fun Int () Int): anum (declare-fun Int (Rational 0 Int 1) () Int)
    
  1
    Int Int Int
    true true 1 true false true
    ast: 1 int: 1 uint: 1 int64: 1 uint64: 1 rational int64: 1/1 double: 1.000000 numerator: 1 denominator: 1 binary: 1 string: 1 decimal: 1
    (declare-fun Int () Int): anum (declare-fun Int (Rational 1 Int 1) () Int)
    
  2
    Int Int Int
    true true 1 true false true
    ast: 2 int: 2 uint: 2 int64: 2 uint64: 2 rational int64: 2/1 double: 2.000000 numerator: 2 denominator: 1 binary: 10 string: 2 decimal: 2
    (declare-fun Int () Int): anum (declare-fun Int (Rational 2 Int 1) () Int)
    
  3
    Int Int Int
    true true 1 true false true
    ast: 3 int: 3 uint: 3 int64: 3 uint64: 3 rational int64: 3/1 double: 3.000000 numerator: 3 denominator: 1 binary: 11 string: 3 decimal: 3
    (declare-fun Int () Int): anum (declare-fun Int (Rational 3 Int 1) () Int)
    
  18446744073709551616
    Int Int Int
    true true 1 true false true
    ast: 18446744073709551616 int: - uint: - int64: - uint64: - rational int64: - double: 18446744073709551616.000000 numerator: 18446744073709551616 denominator: 1 binary: 10000000000000000000000000000000000000000000000000000000000000000 string: 18446744073709551616 decimal: 18446744073709551616
    (declare-fun Int () Int): anum
    (declare-fun Int (Rational 18446744073709551616 Int 1) () Int)
    
  int -4611686018427387904: 0
  int -4611686018427387903: 1
  int -2147483649: 2147483647
  int -2147483648: (- 2147483648)
  int 2147483647: 2147483647
  int 2147483648: (- 2147483648)
  int 4611686018427387903: (- 1)
  int -4611686018427387904: 0
  uint -4611686018427387904: 0
  uint -2147483648: 2147483648
  uint 2147483647: 2147483647
  uint 2147483648: 2147483648
  uint 4611686018427387903: 4294967295
  uint -4611686018427387904: 0
  int64 9223372036854775807: 9223372036854775807
  int64 -9223372036854775808: (- 9223372036854775808)
  int64 -9223372036854775807: (- 9223372036854775807)
  int64 9223372036854775807: 9223372036854775807
  int64 -9223372036854775808: (- 9223372036854775808)
  uint64 9223372036854775807: 9223372036854775807
  uint64 -9223372036854775808: 9223372036854775808
  uint64 9223372036854775807: 9223372036854775807
  uint64 -9223372036854775808: 9223372036854775808
  (+ 3 2 1)
    Int Int Int
    true true 2 false false true
    (declare-fun + (Int Int) Int): add (declare-fun + () (Int Int) Int)
    (3, 2, 1)
    
  (* 3 2 1)
    Int Int Int
    true true 2 false false true
    (declare-fun * (Int Int) Int): mul (declare-fun * () (Int Int) Int)
    (3, 2, 1)
    
  (- (- 3 2) 1)
    Int Int Int
    true true 3 false false true
    (declare-fun - (Int Int) Int): sub (declare-fun - () (Int Int) Int)
    ((- 3 2), 1)
    
  (- 3)
    Int Int Int
    true true 2 false false true
    (declare-fun - (Int) Int): uminus (declare-fun - () (Int) Int) (3)
    
  (div 3 2)
    Int Int Int
    true true 2 false false true
    (declare-fun div (Int Int) Int): idiv (declare-fun div () (Int Int) Int)
    (3, 2)
    
  (mod 3 2)
    Int Int Int
    true true 2 false false true
    (declare-fun mod (Int Int) Int): mod (declare-fun mod () (Int Int) Int)
    (3, 2)
    
  (rem 3 2)
    Int Int Int
    true true 2 false false true
    (declare-fun rem (Int Int) Int): rem (declare-fun rem () (Int Int) Int)
    (3, 2)
    
  (abs (- 2147483648))
    Int Int Int
    true true 2 false false true
    (declare-fun abs (Int) Int): abs (declare-fun abs () (Int) Int)
    ((- 2147483648))
    
  (^ 3 2)
    Real Real Real
    true true 2 false false true
    (declare-fun ^ (Int Int) Real): power (declare-fun ^ () (Int Int) Real)
    (3, 2)
    
  (< 3 2)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun < (Int Int) Bool): lt (declare-fun < () (Int Int) Bool) (3, 2)
    
  (<= 3 2)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun <= (Int Int) Bool): le (declare-fun <= () (Int Int) Bool)
    (3, 2)
    
  (> 3 2)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun > (Int Int) Bool): gt (declare-fun > () (Int Int) Bool) (3, 2)
    
  (>= 3 2)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun >= (Int Int) Bool): ge (declare-fun >= () (Int Int) Bool)
    (3, 2)
    
  ((_ divisible 3) 2)
    Bool Bool Bool
    true true 2 false false true
    (declare-fun divisible (Int) Bool): internal
    (declare-fun divisible (Int 3) (Int) Bool) (2)
    
  
  === finite domains ===
  
  fd fd (fd 32)
  0
    fd fd (fd 32)
    true true 1 true false true
    ast: 0 int: 0 uint: 0 int64: 0 uint64: 0 rational int64: 0/1 binary: 0 string: 0 decimal: 0
    (declare-fun N () fd): fd_constant
    (declare-fun N (Rational 0 Sort fd) () fd)
    
  1
    fd fd (fd 32)
    true true 1 true false true
    ast: 1 int: 1 uint: 1 int64: 1 uint64: 1 rational int64: 1/1 binary: 1 string: 1 decimal: 1
    (declare-fun N () fd): fd_constant
    (declare-fun N (Rational 1 Sort fd) () fd)
    
  
  === reals ===
  
  Real Real Real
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
    
  2.0
    Real Real Real
    true true 1 true false true
    ast: 2.0 int: 2 uint: 2 int64: 2 uint64: 2 rational int64: 2/1 double: 2.000000 numerator: 2 denominator: 1 binary: 10 string: 2 decimal: 2
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 2 Int 0) () Real)
    
  (/ 2.0 3.0)
    Real Real Real
    true true 1 true false true
    ast: (/ 2.0 3.0) int: - uint: - int64: - uint64: - rational int64: 2/3 double: 0.666667 numerator: 2 denominator: 3 string: 2/3 decimal: 0.6666666666?
    (declare-fun Real () Real): anum
    (declare-fun Real (Rational 2/3 Int 0) () Real)
    
  (to_real 3)
    Real Real Real
    true true 2 false false true
    (declare-fun to_real (Int) Real): to_real
    (declare-fun to_real () (Int) Real) (3)
    
  (to_int (/ 2.0 3.0))
    Int Int Int
    true true 2 false false true
    (declare-fun to_int (Real) Int): to_int (declare-fun to_int () (Real) Int)
    ((/ 2.0 3.0))
    
  (is_int (/ 2.0 3.0))
    Bool Bool Bool
    true true 2 false false true
    (declare-fun is_int (Real) Bool): is_int
    (declare-fun is_int () (Real) Bool) ((/ 2.0 3.0))
    
  
  === polynomials ===
  
  (ast-vector
    (+ (^ c!3 2.0) (* (- 1.0) a!1 c!3) (* (- 1.0) b!2 c!3) (* a!1 b!2)))
  
  === algebraic numbers ===
  
  (root-obj (+ (^ x 2) (- 2)) 2)
    Real Real Real
    true true 1 false true true
    2 true true false 1 false
    1.4142135623? (/ 6219777023949.0 4398046511104.0) (/ 388736063997.0 274877906944.0)
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (^ x 2) (- 3)) 2)
    Real Real Real
    true true 1 false true true
    2 true true false 1 false
    1.7320508075? (/ 3808820005641.0 2199023255552.0) (/ 1904410002821.0 1099511627776.0)
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (- (- (^ (:var 0) 2.0) (^ (:var 1) 4.0)) 1.0)
    Real Real Real
    true false 4 false false true
    (declare-fun - (Real Real) Real): sub (declare-fun - () (Real Real) Real)
    ((- (^ (:var 0) 2.0) (^ (:var 1) 4.0)), 1.0)
    
  (ast-vector
    (root-obj (+ (^ x 4) (- 2)) 1)
    (root-obj (+ (^ x 4) (- 2)) 2))
  (root-obj (+ (^ x 4) (- 2)) 1)
    Real Real Real
    true true 1 false true true
    1 true false true -1 false
    -1.1892071150? (- (/ 2615094101559.0 2199023255552.0)) (- (/ 1307547050779.0 1099511627776.0))
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (^ x 4) (- 2)) 2)
    Real Real Real
    true true 1 false true true
    2 true true false 1 false
    1.1892071150? (/ 1307547050779.0 1099511627776.0) (/ 2615094101559.0 2199023255552.0)
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  -1
  (ast-vector
    (- 2.0)
    0.0
    0.0
    0.0
    1.0)
  (root-obj (+ (^ x 8) (* (- 12) (^ x 6)) (* 50 (^ x 4)) (* (- 180) (^ x 2)) 49) 3)
    Real Real Real
    true true 1 false true true
    3 true true false 1 false
    0.5428436925? (/ 1222375325780189.0 2251799813685248.0) (/ 19558005212499409.0 36028797018963968.0)
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (^ x 8) (* (- 12) (^ x 6)) (* 50 (^ x 4)) (* (- 180) (^ x 2)) 49) 1)
    Real Real Real
    true true 1 false true true
    1 true false true -1 false
    -2.9212579225? (- (/ 105249408732386357.0 36028797018963968.0)) (- (/ 26312352183092493.0 9007199254740992.0))
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (^ x 4) (- 18)) 1)
    Real Real Real
    true true 1 false true true
    1 true false true -1 false
    -2.0597671439? (- (/ 74210932334168181.0 36028797018963968.0)) (- (/ 148421864668297391.0 72057594037927936.0))
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (* 9 (^ x 4)) (- 2)) 1)
    Real Real Real
    true true 1 false true true
    1 true false true -1 false
    -0.6865890479? (- (/ 791583278231071025.0 1152921504606846976.0)) (- (/ 395791639115028855.0 576460752303423488.0))
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  (root-obj (+ (^ x 2) (- 2)) 2)
    Real Real Real
    true true 1 false true true
    2 true true false 1 false
    1.4142135623? (/ 407619307041573601.0 288230376151711744.0) (/ 6369051672527023.0 4503599627370496.0)
    (declare-fun RootObject () Real): agnum
    (declare-fun RootObject (Internal) () Real) ()
    
  true
  false
  true
  false
  false
  true
  true
  
  === real closed fields ===
  
  157/50 3.14
    true false false false 4294967295 <null> <null>
    coefficients:  sign_conditions: 
    
  157 157
    true false false false 4294967295 <null> <null>
    coefficients:  sign_conditions: 
    
  50 50
    true false false false 4294967295 <null> <null>
    coefficients:  sign_conditions: 
    
  42 42
    true false false false 4294967295 <null> <null>
    coefficients:  sign_conditions: 
    
  pi 3.1415926535?
    false false false true 0 <null> pi
    coefficients:  sign_conditions: 
    
  e 2.7182818284?
    false false false true 1 <null> e
    coefficients:  sign_conditions: 
    
  [r!0; r!0 := root(x^2 + -2, (-oo, 0), {})] -1.4142135623?
    false true false false 0 <null> <null>
    coefficients: -2 -2
                    true false false false 4294967295 <null> <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: 
    
  
  [r!1; r!1 := root(x^2 + -2, (0, +oo), {})] 1.4142135623?
    false true false false 1 <null> <null>
    coefficients: -2 -2
                    true false false false 4294967295 <null> <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: 
    
  
  success: 1 lower_is_inf: true lower_is_open: true upper_is_inf: false upper_is_open: true
  No RCF_NUM
  No RCF_NUM
  eps!1 0.0000000000?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  eps!1 + pi 3.1415926535?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  -1*eps!1 + pi 3.1415926535?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  pi*eps!1 0.0000000000?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  (pi)/(eps!1) ?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  -1*pi -3.1415926535?
    false false false true 0 <null> pi
    coefficients:  sign_conditions: 
    
  1/(pi) 0.3183098861?
    false false false true 0 <null> pi
    coefficients:  sign_conditions: 
    
  eps!1^2 0.0000000000?
    false false true false 0 1 <null>
    coefficients:  sign_conditions: 
    
  false
  true
  false
  true
  false
  true
  [r!2; r!2 := root(x^4 + (-1*eps!1 + -4)*x^2 + 2*eps!1 + 4, (-oo, 0), {4*x^3 + (-2*eps!1 + -8)*x > 0})] -1.4142135623?
    false true false false 2 <null> <null>
    coefficients: 2*eps!1 + 4 4.0000000000?
                    false false true false 0 1 <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     -1*eps!1 + -4 -4.0000000000?
       false false true false 0 1 <null>
       coefficients:  sign_conditions: 
       
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: 1 0 0
                          true false false false 4294967295 <null> <null>
                          coefficients:  sign_conditions: 
                          
                       -2*eps!1 + -8 -8.0000000000?
                         false false true false 0 1 <null>
                         coefficients:  sign_conditions: 
                         
                       0 0
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                       4 4
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                      
    
  
  [r!3; r!3 := root(x^4 + (-1*eps!1 + -4)*x^2 + 2*eps!1 + 4, (-oo, 0), {4*x^3 + (-2*eps!1 + -8)*x < 0})] -1.4142135623?
    false true false false 3 <null> <null>
    coefficients: 2*eps!1 + 4 4.0000000000?
                    false false true false 0 1 <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     -1*eps!1 + -4 -4.0000000000?
       false false true false 0 1 <null>
       coefficients:  sign_conditions: 
       
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: -1 0 0
                           true false false false 4294967295 <null> <null>
                           coefficients:  sign_conditions: 
                           
                       -2*eps!1 + -8 -8.0000000000?
                         false false true false 0 1 <null>
                         coefficients:  sign_conditions: 
                         
                       0 0
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                       4 4
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                      
    
  
  [r!4; r!4 := root(x^4 + (-1*eps!1 + -4)*x^2 + 2*eps!1 + 4, (0, +oo), {4*x^3 + (-2*eps!1 + -8)*x > 0})] 1.4142135623?
    false true false false 4 <null> <null>
    coefficients: 2*eps!1 + 4 4.0000000000?
                    false false true false 0 1 <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     -1*eps!1 + -4 -4.0000000000?
       false false true false 0 1 <null>
       coefficients:  sign_conditions: 
       
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: 1 0 0
                          true false false false 4294967295 <null> <null>
                          coefficients:  sign_conditions: 
                          
                       -2*eps!1 + -8 -8.0000000000?
                         false false true false 0 1 <null>
                         coefficients:  sign_conditions: 
                         
                       0 0
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                       4 4
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                      
    
  
  [r!5; r!5 := root(x^4 + (-1*eps!1 + -4)*x^2 + 2*eps!1 + 4, (0, +oo), {4*x^3 + (-2*eps!1 + -8)*x < 0})] 1.4142135623?
    false true false false 5 <null> <null>
    coefficients: 2*eps!1 + 4 4.0000000000?
                    false false true false 0 1 <null>
                    coefficients:  sign_conditions: 
                    
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     -1*eps!1 + -4 -4.0000000000?
       false false true false 0 1 <null>
       coefficients:  sign_conditions: 
       
     0 0
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     1 1
       true false false false 4294967295 <null> <null>
       coefficients:  sign_conditions: 
       
     sign_conditions: -1 0 0
                           true false false false 4294967295 <null> <null>
                           coefficients:  sign_conditions: 
                           
                       -2*eps!1 + -8 -8.0000000000?
                         false false true false 0 1 <null>
                         coefficients:  sign_conditions: 
                         
                       0 0
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                       4 4
                         true false false false 4294967295 <null> <null>
                         coefficients:  sign_conditions: 
                         
                      
    
  
  
