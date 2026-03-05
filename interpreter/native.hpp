#pragma once
#include "callable.hpp"
#include "expr.hpp"
#include <vector>
#include <variant>

class Interpreter;

// Declare WASM imports that Godot will provide
extern "C" {
    int host_mine(int target_id);
    int host_scan(int target_type, float radius);
}

// Defines ship function mine(Asteroid asteroid);
class NativeMineFunction : public Callable {
    public:
        int arity() override { return 1; } // Expected 1 argument: target_id

        CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override {
            int targetID = std::get<int>(args[0]); // Extract integer argument from CValue

            return host_mine(targetID); // Call Godot and return result to script
        }
};

// Defines ship function scan(Ship ship, float radius);
class NativeScanFunction : public Callable {
    public:
        int arity() override { return 2; } // Expected 2 arguments: type and radius

        CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override {
            int type = std::get<int>(args[0]); // get values from CValue
            float radius = std::get<float>(args[1]);

            return host_scan(type, radius); // Return WASM function
        }
};

// HOW TO IMPLEMENT CUSTOM FUNCTIONS
// 1. Define the WASM function host_{fn} for example host_mine or host_scan
// You do not have to provide an implementation here, they just need to be declared for WASM.
// 2. Define a Native{fn}Function class. This is what will be used when the function is converted into a Callable.
// Ensure the function inherits from public Callable as shown above.
// 3. Define function arity. Arity is the number of arguments the function expects.
// 4. Implement call() method. The call() signature must match exactly as shown:
// CValue call(Interpreter& interpreter, const std::vector<CValue>& args) override { /* your implementation */ }
// In the call method you should get<> the arguments from the CValue passed, and call your WASM function defined in step 1.
// 5. Go to environment.hpp and add your function name to the global constructor.
// Add: define("{fn}", std::make_shared<Native{fn}Function>());
// 6. Implement function in C#

// WASM notes:
// WASM (Web Assembly) will be used to host communication between the interpreter and Godot.
// WASM only understands primitive C types, like int/float/char etc. so we cannot pass structs (like ships)
// Therefore, each ship or entity will have a number attached, or ID (hence targetID in mine() function)
// So, we could say Asteroids = 1, Planets = 2, Friendly ships = 3, Enemy ships = 4 (example) 
// Then, when we see a 1 we know the player wants to mine an Asteroid.

// Function notes:
// There will be two functions defined in Godot, main() and tick()
// main() will run once when the player presses the "run" button
// tick() will run every ingame tick (like a while loop) like many other games do it.
// Native ship functions must be provided here so the interpreter recognizes them and knows C# will have an implementation.
// User defined functions will work regularly.

// Any questions shoot me a txt.