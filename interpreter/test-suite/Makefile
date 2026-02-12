CXX = g++
CXXFLAGS = -std=c++17 -I..
.PHONY: parser lexer clean

# `make parser`: run parser tests
parser: parser-tests.cpp ast-visitor.cpp ../parser.cpp ../lexer.cpp
	$(CXX) $(CXXFLAGS) -o run_parser parser-tests.cpp ast-visitor.cpp ../parser.cpp ../lexer.cpp
	./run_parser

# `make lexer`: run lexer tests
lexer: lexer-tests.cpp ../lexer.cpp
	$(CXX) $(CXXFLAGS) -o run_lexer lexer-tests.cpp ../lexer.cpp
	./run_lexer

# `make clean`: delete test executables
clean:
	rm -f run_parser run_lexer