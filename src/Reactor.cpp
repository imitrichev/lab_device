#include "Reactor.h"
#include <cmath>
#include <sstream>

using namespace std;

Reactor::Reactor(double initialTemp, double initialPressure)
    : inputFlow(0.0), outputFlow1(0.0), outputFlow2(0.0),
    temperature(initialTemp), pressure(initialPressure),
    dualOutputMode(false), splitRatio(0.5) {}

Reactor::~Reactor() {}

void Reactor::setInputFlow(double flow) {
    if (flow < 0) throw std::invalid_argument("Поток не может быть отрицательным");
    inputFlow = flow;
}

double Reactor::getInputFlow() const {
    return inputFlow;
}

void Reactor::setDualOutputMode(bool enabled) {
    dualOutputMode = enabled;
    if (!enabled) outputFlow2 = 0.0;
}

void Reactor::setSplitRatio(double ratio) {
    if (ratio < 0.0 || ratio > 1.0) {
        throw std::invalid_argument("Коэффициент разделения должен быть между 0.0 и 1.0");
    }
    splitRatio = ratio;
}

bool Reactor::isDualOutputMode() const {
    return dualOutputMode;
}

void Reactor::process() {
    if (dualOutputMode) {
        outputFlow1 = inputFlow * splitRatio;
        outputFlow2 = inputFlow * (1.0 - splitRatio);
    }
    else {
        outputFlow1 = inputFlow;
        outputFlow2 = 0.0;
    }
}

void Reactor::getOutputFlows(double& flow1, double& flow2) const {
    flow1 = outputFlow1;
    flow2 = outputFlow2;
}

double Reactor::getTotalOutputFlow() const {
    return outputFlow1 + outputFlow2;
}

void Reactor::setTemperature(double temp) {
    if (temp < 0 || temp > 500) {
        throw std::invalid_argument("Температура должна быть в диапазоне от 0 до 500°C");
    }
    temperature = temp;
}

void Reactor::setPressure(double press) {
    if (press < 0) {
        throw std::invalid_argument("Давление не может быть отрицательным");
    }
    pressure = press;
}

std::string Reactor::getStatus() const {
    stringstream ss;
    ss << "Реактор: вход=" << inputFlow << "кг/ч, выход1=" << outputFlow1
        << "кг/ч, выход2=" << outputFlow2 << "кг/ч, темп=" << temperature
        << "°C, давл=" << pressure << "бар";
    return ss.str();
}

void Reactor::reset() {
    inputFlow = 0.0;
    outputFlow1 = 0.0;
    outputFlow2 = 0.0;
    temperature = 25.0;
    pressure = 1.0;
    dualOutputMode = false;
    splitRatio = 0.5;
}

bool Reactor::isSteadyState(double tolerance) const {
    double totalOutput = getTotalOutputFlow();
    return abs(inputFlow - totalOutput) <= tolerance;
}