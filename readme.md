# Compiling the Interpreter

## Windows
cd interpreter

g++ -shared -o c_interpreter.dll api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17

mv c_interpreter.dll ../

## Linux
cd interpreter

g++ -shared -fPIC -o c_interpreter.so api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17

mv c_interpreter.so ../

## Mac
cd interpreter

g++ -dynamiclib -fPIC -o c_interpreter.dylib api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17

mv c_interpreter.dylib ../
