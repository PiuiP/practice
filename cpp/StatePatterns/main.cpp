#include <cmath>
#include <iostream>
#include <string>
#include "FreightElevator.h"

int failed = 0;

void check(bool ok, const std::string& testName) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << testName << "\n";
    if (!ok) failed++;
}

bool nearEq(double a, double b) { return std::fabs(a - b) < 1e-6; }

int main() {
    std::cout << "=== Демонстрация работы грузового лифта ===\n";
    FreightElevator demoLift(1000.0, 0.0, 1);
    demoLift.Load(400.0);
    demoLift.CallToFloor(5);
    demoLift.Unload(400.0);
    demoLift.CallToFloor(1);

    std::cout << "\n=== Тесты ===\n";

    //Покой -> загрузка до перегруза -> блокировка вызова -> разгрузка -> Покой
    FreightElevator lift1(500.0, 0.0, 2);
    check(lift1.StateName() == "Покой", "start in Idle");
    lift1.Load(300.0);
    check(nearEq(lift1.CurrentLoad(), 300.0) && lift1.StateName() == "Покой", "load within capacity");
    lift1.Load(250.0); // 550 > 500
    check(lift1.StateName() == "Перегружен", "overload transition");
    lift1.CallToFloor(4);
    check(lift1.CurrentFloor() == 2 && lift1.StateName() == "Перегружен", "call blocked while overloaded");
    lift1.Unload(100.0); // 450 <= 500
    check(lift1.StateName() == "Покой" && nearEq(lift1.CurrentLoad(), 450.0), "unload back to Idle");

    //Отключение питания при движении -> Нет питания -> восстановление питания
    FreightElevator lift2(1000.0, 0.0, 1);
    lift2.ForcePowerOutageNextMove(true);
    lift2.CallToFloor(6);
    check(lift2.StateName() == "Нет питания", "power outage -> NoPower");
    lift2.RestorePower();
    check(lift2.StateName() == "Покой", "restore power -> Idle");

    //Восстановление питания при перегрузе -> Перегружен
    FreightElevator lift3(300.0, 0.0, 1);
    lift3.Load(400.0); // Перегружен
    lift3.SetState(lift3.NoPower());
    lift3.RestorePower();
    check(lift3.StateName() == "Перегружен", "restore power while overloaded -> Overloaded");

    //Авария и выход из неё после полной разгрузки
    FreightElevator lift4(500.0, 0.0, 3);
    lift4.Load(200.0);
    lift4.SetEmergencyLocked(true);
    lift4.SetState(lift4.Emergency());
    lift4.CallToFloor(7);
    check(lift4.StateName() == "Авария" && lift4.CurrentFloor() == 3, "call blocked in Emergency");
    lift4.Unload(200.0);
    check(lift4.StateName() == "Покой" && !lift4.IsEmergencyLocked(), "full unload clears Emergency");

    return failed;
}