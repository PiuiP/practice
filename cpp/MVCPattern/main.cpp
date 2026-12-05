#include <cmath>
#include <iostream>
#include <string>
#include "ElevatorMvc.h"

int failed = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << "\n";
    if (!ok) failed++;
}

bool nearEq(double a, double b) { return std::fabs(a - b) < 1e-6; }

int main() {
    std::cout << "=== Демонстрация MVC: Грузовой лифт ===\n";
    FreightElevatorModel demoModel(800.0, 1);
    CompactElevatorView compact(&demoModel);
    DetailedElevatorView detailed(&demoModel);
    ElevatorController controller(&demoModel);

    controller.addCargo(350.0);
    controller.requestFloor(4);
    controller.addCargo(500.0); // перегруз: 850 > 800
    controller.removeCargo(150.0); // 700 <= 800
    controller.requestFloor(1);

    std::cout << "\n=== Тесты ===\n";
    FreightElevatorModel model(500.0, 1);
    int notifications = 0;
    struct CounterObserver : IObserver {
        int& count;
        explicit CounterObserver(int& c) : count(c) {}
        void update() override { ++count; }
    } counter(notifications);

    model.addObserver(&counter);
    ElevatorController ctrl(&model);

    check(ctrl.addCargo(300.0) && model.getState() == "Покой" && notifications == 1,
          "load within capacity updates model and notifies observer");
    check(ctrl.requestFloor(3) && model.getFloor() == 3 && notifications == 2,
          "callToFloor moves lift and notifies observer");

    ctrl.addCargo(250.0); // 550 > 500
    check(model.getState() == "Перегружен" && !ctrl.requestFloor(5) && model.getFloor() == 3,
          "overload blocks movement");

    ctrl.removeCargo(100.0); // 450 <= 500
    check(model.getState() == "Покой" && nearEq(model.getCurrentLoad(), 450.0),
          "unload restores normal state");

    ctrl.powerOff();
    check(model.getState() == "Нет питания" && !ctrl.requestFloor(2),
          "powerOff blocks movement");
    ctrl.powerOn();
    check(model.getState() == "Покой" && ctrl.requestFloor(2),
          "powerOn restores movement");

    ctrl.emergencyStop();
    check(model.getState() == "Авария" && !ctrl.addCargo(50.0),
          "emergency blocks loading");
    ctrl.removeCargo(450.0);
    check(model.getState() == "Покой" && !model.isEmergency(),
          "full unload clears emergency");

    return failed;
}