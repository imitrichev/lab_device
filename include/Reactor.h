/**
 * @file Reactor.h
 * @brief Заголовочный файл для класса Reactor (Химический реактор)
 */

#ifndef REACTOR_H
#define REACTOR_H

#include <vector>
#include <stdexcept>
#include <string>

class Reactor {
private:
    double inputFlow;
    double outputFlow1;
    double outputFlow2;
    double temperature;
    double pressure;
    bool dualOutputMode;
    double splitRatio;

public:
    Reactor(double initialTemp = 25.0, double initialPressure = 1.0);
    ~Reactor();

    void setInputFlow(double flow);
    double getInputFlow() const;

    void setDualOutputMode(bool enabled);
    void setSplitRatio(double ratio);
    bool isDualOutputMode() const;

    void process();
    void getOutputFlows(double& flow1, double& flow2) const;
    double getTotalOutputFlow() const;

    void setTemperature(double temp);
    void setPressure(double press);
    std::string getStatus() const;

    void reset();
    bool isSteadyState(double tolerance = 0.01) const;
};

#endif