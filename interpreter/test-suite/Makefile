CXX = g++
CXXFLAGS = -std=c++17 -I..

# Colors
GREEN := $(shell tput -Txterm setaf 2 2>/dev/null || echo "")
RED := $(shell tput -Txterm setaf 1 2>/dev/null || echo "")
BOLD := $(shell tput -Txterm bold 2>/dev/null || echo "")
RESET := $(shell tput -Txterm sgr0 2>/dev/null || echo "")

# Helper to print a banner
define print_banner
	@echo ""
	@echo "${BOLD}${GREEN}=== $(1) ===${RESET}"
endef

.PHONY: all parser lexer interpreter clean

# Run everything
all: clean_results lexer parser interpreter
	@echo ""
	@passed=$$(grep "__TEST_SUMMARY__" test_results.log | awk '{s+=$$2} END {print s}'); \
	total=$$(grep "__TEST_SUMMARY__" test_results.log | awk '{s+=$$3} END {print s}'); \
	if [ -z "$$passed" ]; then passed=0; fi; \
	if [ -z "$$total" ]; then total=0; fi; \
	if [ "$$passed" -eq "$$total" ] && [ "$$total" -gt 0 ]; then \
		echo "${BOLD}${GREEN}ALL TEST CASES PASSED SUCCESSFULLY [$$passed/$$total]${RESET}"; \
	else \
		echo "${BOLD}${RED}TEST SUITE FAILED [$$passed/$$total]${RESET}"; \
		exit 1; \
	fi
	@rm -f test_results.log

# Initialize/Clear the log file
clean_results:
	@rm -f test_results.log
	@touch test_results.log

# Run interpreter tests
interpreter: interpreter-tests.cpp ../parser.cpp ../lexer.cpp ../interpreter.cpp ../environment.cpp ../callable.cpp ../memory.cpp ../api.cpp ../native.cpp
	$(call print_banner,Building Interpreter Tests)
	@$(CXX) $(CXXFLAGS) -o run_interpreter interpreter-tests.cpp ../parser.cpp ../lexer.cpp ../interpreter.cpp ../environment.cpp ../callable.cpp ../memory.cpp ../api.cpp ../native.cpp
	@./run_interpreter

# Run parser tests
parser: parser-tests.cpp ast-visitor.cpp ../parser.cpp ../lexer.cpp ../interpreter.cpp ../environment.cpp ../callable.cpp ../memory.cpp ../api.cpp ../native.cpp
	$(call print_banner,Building Parser Tests)
	@$(CXX) $(CXXFLAGS) -o run_parser parser-tests.cpp ast-visitor.cpp ../parser.cpp ../lexer.cpp ../interpreter.cpp ../environment.cpp ../callable.cpp ../memory.cpp ../api.cpp ../native.cpp
	@./run_parser

# Run lexer tests
lexer: lexer-tests.cpp ../lexer.cpp
	$(call print_banner,Building Lexer Tests)
	@$(CXX) $(CXXFLAGS) -o run_lexer lexer-tests.cpp ../lexer.cpp
	@./run_lexer

clean:
	@rm -f run_parser run_lexer run_interpreter test_results.log