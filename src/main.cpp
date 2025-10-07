#include <iostream>
#include "Reactor.h"

using namespace std;

int main() {
    cout << "=== Демонстрация работы химического реактора ===" << endl;

    Reactor reactor(150.0, 5.0);
    reactor.setInputFlow(100.0);
    reactor.process();

    cout << "Режим с одним выходом:" << endl;
    cout << reactor.getStatus() << endl;

    reactor.setDualOutputMode(true);
    reactor.setSplitRatio(0.7);
    reactor.process();

    cout << "Режим с двумя выходами:" << endl;
    cout << reactor.getStatus() << endl;

    if (reactor.isSteadyState()) {
        cout << "Реактор в установившемся режиме" << endl;
    }

    return 0;
}