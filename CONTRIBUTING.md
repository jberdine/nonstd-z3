# Contributing

The development workflow uses make targets rather than invoking dune directly. The Makefile handles dune file generation for tests and build context selection, and supports dune-vendoring this project into a subdirectory of another dune project.

Requires bash, GNU realpath, and GNU Make. Set `REALPATH` if needed, e.g. `make REALPATH=grealpath test`.

Uses the `default` dune build context. Set `CONTEXT` if needed, e.g. `make CONTEXT=custom test`.

## Running Tests

```bash
make test         # Run all tests (auto-promotes output changes)
make watch-test   # Run tests in watch mode
```

## Adding a New Test

```bash
make new-test-<name>   # Creates test/test_<name>.ml and test/test_<name>.t
```

Edit `test/test_<name>.ml` to add test code, then run `make test`.

## Test Coverage

```bash
make api-coverage
```

Reports functions declared in `z3.mli` that are not exercised in any test file. Fails if any functions are uncovered.

## Editor Support

`gen_z3_idl.ml` contains embedded C, IDL, and OCaml code in delimited regions (`{c|...|c}`, `{idl|...|idl}`, `{ml|...|ml}`). Emacs polymode can provide syntax highlighting, etc. for each region by defining innermodes that switch to c-mode, idl-mode, or tuareg-mode based on the delimiters.

```elisp
(define-hostmode poly-ocaml-hostmode :mode 'tuareg-mode)

(define-innermode poly-ocaml-c-innermode
  :mode 'c-mode :head-matcher "{c|" :tail-matcher "|c}"
  :head-mode 'host :tail-mode 'host)

(define-innermode poly-ocaml-idl-innermode
  :mode 'idl-mode :head-matcher "{idl|" :tail-matcher "|idl}"
  :head-mode 'host :tail-mode 'host)

(define-innermode poly-ocaml-ml-innermode
  :mode 'tuareg-mode :head-matcher "{ml|" :tail-matcher "|ml}"
  :head-mode 'host :tail-mode 'host)

(define-polymode poly-ocaml-mode
  :hostmode 'poly-ocaml-hostmode
  :innermodes '(poly-ocaml-c-innermode poly-ocaml-idl-innermode poly-ocaml-ml-innermode))
```
