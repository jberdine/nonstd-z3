.PHONY: default
default: test

# dune build context
CONTEXT := default

# GNU realpath
REALPATH := realpath

SHELL := /bin/bash
.SHELLFLAGS := -ec

# use opam-installed tools
export PATH := $(shell opam var bin):$(PATH)

# find build dir, whether vendored build or not
BUILD_DIR :=								\
  $(shell dune describe workspace --no-print-directory --format=csexp	\
            --context=$(CONTEXT)					\
          | csexp-query '(cat (field root) (field build_context))'	\
          | { read root; read ctx;					\
              $(REALPATH) --relative-to=. "$$root/$$ctx"; })

# generate test/dune to automatically detect test files
test/dune: test/dune.in $(wildcard test/test_*.ml)
	names=$$(ls test/test_*.ml | xargs -n1 basename -s .ml | xargs);	\
	deps=$${names// /.exe }$${names:+.exe};					\
	sed -e "s/@TEST_NAMES@/$$names/" -e "s/@TEST_DEPS@/$$deps/" $< > $@

# run all tests
.PHONY: test
test: test/dune
	dune build @$(BUILD_DIR)/runtest --display=quiet --auto-promote

# run all tests, wait for file change, rerun
.PHONY: watch-test
watch-test: test/dune
	dune build --watch @$(BUILD_DIR)/runtest			\
	  --display=quiet --terminal-persistence=clear-on-rebuild

# report functions in z3.mli that do not appear in tests
.PHONY: api-coverage
api-coverage:
	dune build @api-coverage

# create an empty test from the template
new-test-%:
	@sed 's/@NAME@/$*/g' test/template.ml.in > test/test_$*.ml
	@sed 's/@NAME@/$*/g' test/template.t.in > test/test_$*.t
	@echo "Created test/test_$*.ml and test/test_$*.t"

# remove generated files
.PHONY: clean
clean:
	dune clean
	rm -f test/dune

# print any variable for Makefile debugging
print-%:
	@printf '$*='; printf '$($*)'; printf '\n'
