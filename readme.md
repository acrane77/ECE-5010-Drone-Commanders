# Compiling the Interpreter

## Windows
g++ -shared -o c_interpreter.dll api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp -O3 -std=c++17

## Linux
g++ -shared -fPIC -o c_interpreter.so api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp -O3 -std=c++17

## Mac
g++ -dynamiclib -fPIC -o c_interpreter.dylib api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp -O3 -std=c++17

### Make sure you are in the ../interpreter directory when you run the cli command
### Put the compiled file into the project root (i.e same path as project.godot)