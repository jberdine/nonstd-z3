Test Z3 user propagator API

  $ ./test_user_propagator.exe
  
  === user_propagator (simple) ===
  
  registering p and q
  fixed: q!1 := true
  fixed: p!0 := false
  final
  result: true
  
  === user propagator ===
  
  SortInt: [SortK, SortKItem, SortExp, SortInt];
  SortK: [SortK];
  SortKItem: [SortK, SortKItem];
  SortExp: [SortK, SortKItem, SortExp];
  SortKLabel: [SortKLabel]
  
  SortInt: [SortK, SortKItem, SortExp, SortInt];
  SortK: [SortK];
  SortKItem: [SortK, SortKItem];
  SortExp: [SortK, SortKItem, SortExp];
  SortKLabel: [SortKLabel]
  
  assert: SortKItem <=Sort SortK
  assert: SortKItem <=SortSyntax SortK
  assert: SortExp <=Sort SortKItem
  assert: SortExp <=SortSyntax SortKItem
  assert: SortInt <=Sort SortExp
  assert: SortInt <=SortSyntax SortExp
  register ctor: SortExp
  register ctor: SortInt
  register ctor: SortKItem
  register ctor: SortKLabel
  register ctor: SortK
  created: (<=Sort SortKItem SortK)
  created: (<=SortSyntax SortKItem SortK)
  created: (<=Sort SortExp SortKItem)
  created: (<=SortSyntax SortExp SortKItem)
  created: (<=Sort SortInt SortExp)
  created: (<=SortSyntax SortInt SortExp)
  created: (<=Sort SortExp |FreshVarSort_6_8_6_36_#KRewrite|)
  created: (<=Sort VarC SortExp)
  created: (<=Sort VarB SortExp)
  created: (<=Sort VarA SortExp)
  created: (<=Sort SortExp SortExp)
  created: (<=Sort SortInt |FreshVarSort_6_8_6_36_#KRewrite|)
  created: (<=Sort SortInt SortInt)
  created: (<=Sort VarA SortInt)
  created: (<=Sort VarB SortInt)
  created: (<=Sort VarC SortInt)
  fixed: (<=Sort SortKItem SortK) := true
  fixed: (<=SortSyntax SortKItem SortK) := true
  fixed: (<=Sort SortExp SortKItem) := true
  fixed: (<=SortSyntax SortExp SortKItem) := true
  fixed: (<=Sort SortInt SortExp) := true
  fixed: (<=SortSyntax SortInt SortExp) := true
  fixed: (<=Sort SortExp |FreshVarSort_6_8_6_36_#KRewrite|) := true
  fixed: (<=Sort VarC SortExp) := true
  fixed: (<=Sort VarB SortExp) := true
  fixed: (<=Sort VarA SortExp) := true
  fixed: (<=Sort SortExp SortExp) := true
  fixed: (<=Sort SortInt |FreshVarSort_6_8_6_36_#KRewrite|) := true
  fixed: (<=Sort SortInt SortInt) := true
  fixed: (<=Sort VarA SortInt) := true
  fixed: (<=Sort VarB SortInt) := true
  fixed: (<=Sort VarC SortInt) := true
  eq: SortK = |FreshVarSort_6_8_6_36_#KRewrite|
  diseq: |FreshVarSort_6_8_6_36_#KRewrite| != SortKLabel
  diseq: |FreshVarSort_6_8_6_36_#KRewrite| != SortKLabel
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortKItem) VarB), idx = 0, phase = true
  eq: SortKItem = VarB
  push:
  decide: t = ((_ is SortKItem) VarC), idx = 0, phase = true
  eq: SortKItem = VarC
  push:
  decide: t = ((_ is SortKItem) |FreshVarSort_6_8_6_36_#KRewrite|), idx = 0, phase = true
  pop: 4
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortKItem) VarB), idx = 0, phase = true
  eq: SortKItem = VarB
  push:
  decide: t = ((_ is SortKItem) VarC), idx = 0, phase = true
  eq: SortKItem = VarC
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarC SortInt) true VarC SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortKItem) VarB), idx = 0, phase = true
  eq: SortKItem = VarB
  push:
  decide: t = ((_ is SortExp) VarC), idx = 0, phase = true
  eq: SortExp = VarC
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarC SortInt) true VarC SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortKItem) VarB), idx = 0, phase = true
  eq: SortKItem = VarB
  push:
  decide: t = ((_ is SortInt) VarC), idx = 0, phase = true
  eq: SortInt = VarC
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarB SortInt) true VarB SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortInt) VarC), idx = 0, phase = true
  eq: SortInt = VarC
  push:
  decide: t = ((_ is SortExp) VarB), idx = 0, phase = true
  eq: SortExp = VarB
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarB SortInt) true VarB SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) VarA), idx = 0, phase = true
  eq: SortKItem = VarA
  push:
  decide: t = ((_ is SortInt) VarC), idx = 0, phase = true
  eq: SortInt = VarC
  push:
  decide: t = ((_ is SortInt) VarB), idx = 0, phase = true
  eq: SortInt = VarB
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarA SortInt) true VarA SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortInt) VarB), idx = 0, phase = true
  eq: SortInt = VarB
  push:
  decide: t = ((_ is SortInt) VarC), idx = 0, phase = true
  eq: SortInt = VarC
  push:
  decide: t = ((_ is SortExp) VarA), idx = 0, phase = true
  eq: SortExp = VarA
  final:
  Conflict: asserted relation should be included in TC: (<=Sort VarA SortInt) true VarA SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortInt) VarB), idx = 0, phase = true
  eq: SortInt = VarB
  push:
  decide: t = ((_ is SortInt) VarC), idx = 0, phase = true
  eq: SortInt = VarC
  push:
  decide: t = ((_ is SortInt) VarA), idx = 0, phase = true
  eq: SortInt = VarA
  final:
  fresh:
  push:
  register ctor: SortExp
  register ctor: SortInt
  register ctor: SortKItem
  register ctor: SortKLabel
  register ctor: SortK
  created: (<=Sort SortExp SortExp)
  created: (<=Sort SortInt SortInt)
  created: (<=Sort SortExp SortK)
  created: (<=Sort SortInt SortK)
  created: (<=Sort (Sol_VarA k!1) SortExp)
  created: (<=Sort (Sol_VarB k!1) SortExp)
  created: (<=Sort (Sol_VarC k!1) SortExp)
  created: (<=Sort (Sol_VarA k!1) SortInt)
  created: (<=Sort (Sol_VarB k!1) SortInt)
  created: (<=Sort (Sol_VarC k!1) SortInt)
  created: (<=SortSyntax SortInt (Sol_VarC k!1))
  created: (<=SortSyntax SortInt (Sol_VarA k!1))
  created: (<=SortSyntax SortInt (Sol_VarB k!1))
  fixed: (<=Sort SortExp SortExp) := true
  fixed: (<=Sort SortInt SortInt) := true
  fixed: (<=Sort SortExp SortK) := true
  fixed: (<=Sort SortInt SortK) := true
  fixed: (<=Sort (Sol_VarA k!1) SortExp) := true
  fixed: (<=Sort (Sol_VarB k!1) SortExp) := true
  fixed: (<=Sort (Sol_VarC k!1) SortExp) := true
  fixed: (<=Sort (Sol_VarA k!1) SortInt) := true
  fixed: (<=Sort (Sol_VarB k!1) SortInt) := true
  fixed: (<=Sort (Sol_VarC k!1) SortInt) := true
  fixed: (<=SortSyntax SortInt (Sol_VarC k!1)) := true
  fixed: (<=SortSyntax SortInt (Sol_VarA k!1)) := true
  fixed: (<=SortSyntax SortInt (Sol_VarB k!1)) := true
  push:
  push:
  decide: t = ((_ is SortKItem) (Sol_VarB (SolVars SortInt SortInt SortInt))), idx = 0, phase = true
  pop: 1
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarB (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarC (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarC k!1)
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarA (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarA k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarC k!1) SortInt) true (Sol_VarC k!1) SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortKItem = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarB (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortExp) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortExp = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarC k!1) SortInt) true (Sol_VarC k!1) SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortKItem = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortKItem) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortKItem = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarB k!1) SortInt) true (Sol_VarB k!1) SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarA (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortExp) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortExp = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarB k!1) SortInt) true (Sol_VarB k!1) SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortKItem)
    (Sol_VarA (SolVars (Sol_VarA k!1) (Sol_VarB k!1) (Sol_VarC k!1)))), idx = 0, phase = true
  eq: SortKItem = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarA k!1) SortInt) true (Sol_VarA k!1) SortKItem SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortExp) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortExp = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarA k!1) SortInt) true (Sol_VarA k!1) SortExp SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarC k!1)), idx = 0, phase = true
  pop: 1
  push:
  decide: t = ((_ is SortKLabel) (Sol_VarC k!1)), idx = 0, phase = true
  eq: SortKLabel = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarC k!1) SortInt) true (Sol_VarC k!1) SortKLabel SortInt SortInt
  pop: 3
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarA k!1)
  eq: SortK = (Sol_VarC k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarC k!1) SortInt) true (Sol_VarC k!1) SortK SortInt SortInt
  pop: 2
  eq: SortInt = (Sol_VarC k!1)
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  push:
  decide: t = ((_ is SortKLabel) (Sol_VarA k!1)), idx = 0, phase = true
  eq: SortKLabel = (Sol_VarA k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarA k!1) SortInt) true (Sol_VarA k!1) SortKLabel SortInt SortInt
  pop: 2
  push:
  decide: t = ((_ is SortInt) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortInt = (Sol_VarB k!1)
  eq: SortK = (Sol_VarA k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarA k!1) SortInt) true (Sol_VarA k!1) SortK SortInt SortInt
  pop: 1
  eq: SortInt = (Sol_VarA k!1)
  push:
  decide: t = ((_ is SortKLabel) (Sol_VarB k!1)), idx = 0, phase = true
  eq: SortKLabel = (Sol_VarB k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarB k!1) SortInt) true (Sol_VarB k!1) SortKLabel SortInt SortInt
  pop: 1
  eq: SortK = (Sol_VarB k!1)
  final:
  Conflict: asserted relation should be included in TC: (<=Sort (Sol_VarB k!1) SortInt) true (Sol_VarB k!1) SortK SortInt SortInt
  pop: 1
  pop: 1
  true
  






