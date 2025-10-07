#include <iostream>
#include <cassert>
#include "../include/Reactor.h"

using namespace std;

void testSingleOutputMode() {
    cout << "Тест 1: Режим с одним выходом" << endl;
    Reactor reactor;
    reactor.setInputFlow(100.0);
    reactor.process();

    double out1, out2;
    reactor.getOutputFlows(out1, out2);

    assert(out1 == 100.0);
    assert(out2 == 0.0);
    assert(reactor.isSteadyState());
    cout << "? Тест пройден: один выход работает корректно" << endl;
}

void testDualOutputMode() {
    cout << "Тест 2: Режим с двумя выходами" << endl;
    Reactor reactor;
    reactor.setDualOutputMode(true);
    reactor.setSplitRatio(0.6);
    reactor.setInputFlow(100.0);
    reactor.process();

    double out1, out2;
    reactor.getOutputFlows(out1, out2);

    assert(out1 == 60.0);
    assert(out2 == 40.0);
    assert(reactor.isSteadyState());
    cout << "? Тест пройден: два выхода работают корректно" << endl;
}

void testInputValidation() {
    cout << "Тест 3: Проверка валидации входных данных" << endl;
    Reactor reactor;

    try {
        reactor.setInputFlow(-10.0);
        assert(false); // Не должно дойти сюда
    }
    catch (const std::invalid_argument& e) {
        cout << "? Тест пройден: отрицательный поток отклонен" << endl;
    }

    try {
        reactor.setTemperature(600.0);
        assert(false);
    }
    catch (const std::invalid_argument& e) {
        cout << "? Тест пройден: высокая температура отклонена" << endl;
    }
}

void testResetFunctionality() {
    cout << "Тест 4: Проверка сброса реактора" << endl;
    Reactor reactor(100.0, 10.0);
    reactor.setInputFlow(50.0);
    reactor.setDualOutputMode(true);
    reactor.process();

    reactor.reset();

    assert(reactor.getInputFlow() == 0.0);
    assert(!reactor.isDualOutputMode());
    assert(reactor.isSteadyState());
    cout << "? Тест пройден: сброс работает корректно" << endl;
}

void testSteadyStateDetection() {
    cout << "Тест 5: Проверка определения установившегося режима" << endl;
    Reactor reactor;
    reactor.setInputFlow(100.0);
    reactor.process();

    assert(reactor.isSteadyState());

    // Имитируем небольшой дисбаланс
    Reactor reactor2;
    reactor2.setInputFlow(100.0);
    // Не вызываем process(), поэтому выходы остались 0

    assert(!reactor2.isSteadyState());
    cout << "? Тест пройден: определение режима работает корректно" << endl;
}

void runAllTests() {
    cout << "=== Запуск всех тестов ===" << endl;
    testSingleOutputMode();
    testDualOutputMode();
    testInputValidation();
    testResetFunctionality();
    testSteadyStateDetection();
    cout << "=== Все тесты успешно пройдены! ===" << endl;
}

int main() {
    runAllTests();
    return 0;
}