#include <algorithm>
#include <emscripten/bind.h>
#include <iostream>
#include <string>

class FlowBehavior {
public:
    virtual float calculateStress(int inputLength, float deltaTime) = 0;
    virtual std::string getModeName() const = 0;
    virtual ~FlowBehavior() = default;
};
class DangerBehavior : public FlowBehavior {
public:
    float calculateStress(int inputLength, float deltaTime) override {
        if (inputLength == 0) {
            return 0.5f * deltaTime;  
        }
        return -0.2f;
    }
    std::string getModeName() const override { return "DANGER_PROTOCOL"; }
};
class ZenBehavior : public FlowBehavior {
public:
    float calculateStress(int inputLength, float deltaTime) override {
        return 0.0f;
    }
    std::string getModeName() const override { return "ZEN_PROTOCOL"; }
};


class VortexEngine {
private:
    float momentum;
    float stressLevel;

    FlowBehavior* activeMode;
    DangerBehavior dangerMode;
    ZenBehavior zenMode;

public:
    VortexEngine() {
        momentum = 1.0f;
        stressLevel = 0.0f;
        activeMode = &dangerMode; 
    }.
    void processInput(std::string input, float deltaTime) {
        int len = input.length();

        float stressDelta = activeMode->calculateStress(len, deltaTime);

        stressLevel = std::max(0.0f, std::min(1.0f, stressLevel + stressDelta));

        if (stressLevel > 0.5f) {
            momentum = std::max(0.0f, momentum - 0.05f);
        }
        else if (len > 0) {
            momentum = std::min(1.0f, momentum + 0.02f); 
        }
    }
    void setMode(int modeId) {
        if (modeId == 0)
            activeMode = &dangerMode;
        else if (modeId == 1)
            activeMode = &zenMode;
    }

    std::string getCurrentMode() const { return activeMode->getModeName(); }

    float getMomentum() const { return momentum; }
    float getStress() const { return stressLevel; }
};
EMSCRIPTEN_BINDINGS(vortex_module) {
    class_<VortexEngine>("VortexEngine")
       .constructor<>()
       .function("processInput", &VortexEngine::processInput)
       .function("setMode", &VortexEngine::setMode)
       .function("getCurrentMode", &VortexEngine::getCurrentMode)
       .property("momentum", &VortexEngine::getMomentum)
        .property("stress", &VortexEngine::getStress);
 }
