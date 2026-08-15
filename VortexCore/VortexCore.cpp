#include <algorithm>
#include <emscripten/bind.h>
#include <iostream>
#include <string>

//using namespace emscripten;//

// ==========================================
// 1. ABSTRACTION & INHERITANCE
// ==========================================

// Base class defining the interface (The Abstraction)
class FlowBehavior {
public:
    // Pure virtual functions forcing derived classes to implement them
    virtual float calculateStress(int inputLength, float deltaTime) = 0;
    virtual std::string getModeName() const = 0;
    virtual ~FlowBehavior() = default;
};

// Derived Class A: Danger Mode (Harsh penalties for stopping)
class DangerBehavior : public FlowBehavior {
public:
    float calculateStress(int inputLength, float deltaTime) override {
        if (inputLength == 0) {
            return 0.5f * deltaTime; // Stress builds rapidly 
        }
        return -0.2f; // actively relieves stress
    }
    std::string getModeName() const override { return "DANGER_PROTOCOL"; }
};

// Derived Class B: Zen Mode (Gentle, no harsh penalties)
class ZenBehavior : public FlowBehavior {
public:
    float calculateStress(int inputLength, float deltaTime) override {
        return 0.0f;
    }
    std::string getModeName() const override { return "ZEN_PROTOCOL"; }
};


class VortexEngine {
private:
    // Private data that JavaScript cannot directly alter (Encapsulation)
    float momentum;
    float stressLevel;

    // Pointers and instances for our polymorphic behaviors
    FlowBehavior* activeMode;
    DangerBehavior dangerMode;
    ZenBehavior zenMode;

public:
    VortexEngine() {
        momentum = 1.0f;
        stressLevel = 0.0f;
        activeMode = &dangerMode; // Default to Danger Mode
    }

    // ==========================================
    // 3. POLYMORPHISM IN ACTION
    // ==========================================
    // The engine calls the exact same function, but the behavior
    // changes dynamically based on what activeMode points to.
    void processInput(std::string input, float deltaTime) {
        int len = input.length();

        // Calculate stress using polymorphic behavior
        float stressDelta = activeMode->calculateStress(len, deltaTime);

        // Clamp stress strictly between 0.0 and 1.0
        stressLevel = std::max(0.0f, std::min(1.0f, stressLevel + stressDelta));

        // Adjust the master momentum gauge based on the current stress
        if (stressLevel > 0.5f) {
            momentum = std::max(0.0f, momentum - 0.05f); // Lose momentum
        }
        else if (len > 0) {
            momentum = std::min(1.0f, momentum + 0.02f); // Gain momentum
        }
    }

    // Method to swap behaviors at runtime
    void setMode(int modeId) {
        if (modeId == 0)
            activeMode = &dangerMode;
        else if (modeId == 1)
            activeMode = &zenMode;
    }

    std::string getCurrentMode() const { return activeMode->getModeName(); }

    // Getters to safely expose data to the UI
    float getMomentum() const { return momentum; }
    float getStress() const { return stressLevel; }
};

// ==========================================
// 4. EMSCRIPTEN BINDINGS (THE BRIDGE PREP)
// ==========================================
// This block tells the compiler exactly which C++ classes and
// functions to make available to our JavaScript front-end.
EMSCRIPTEN_BINDINGS(vortex_module) {
    class_<VortexEngine>("VortexEngine")
       .constructor<>()
       .function("processInput", &VortexEngine::processInput)
       .function("setMode", &VortexEngine::setMode)
       .function("getCurrentMode", &VortexEngine::getCurrentMode)
       .property("momentum", &VortexEngine::getMomentum)
        .property("stress", &VortexEngine::getStress);
 }
