#include <cmath>
#include <iostream>
#include "Adapter.h"
#include "Facade.h"

int failed = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << std::endl;
    if (!ok) failed++;
}

bool equal(double a, double b) { return std::fabs(a - b) < 1e-6; }

int main() {
    // Адаптер классов: клиент работает через InterfaceForClassAdapter
    GasAdapter adapter(0.05, 1.4, 0.028);   // n = 50 моль, p = 8310 * T Па
    InterfaceForClassAdapter& balloon = adapter;
    std::cout << balloon.Passport() << std::endl;
    std::cout << "dP (300 K -> 350 K) = " << balloon.GetDp(300, 350) << " Pa" << std::endl;
    balloon.ModifVolume(0.05);
    std::cout << balloon.Passport() << std::endl;
    std::cout << "dP (300 K -> 350 K) = " << balloon.GetDp(300, 350) << " Pa" << std::endl;

    // Фасад: клиент работает только с TravelFacade, подсистема скрыта
    TravelFacade facade;
    std::cout << "Beach, Turkey, 7 days, 3 stars, AllInclusive: "
              << facade.BeachCost("Turkey", 7, 3, MealPlan::AllInclusive) << std::endl;
    std::cout << "Excursion, Egypt, 4 days, 4 stars, ThreeMeals: "
              << facade.ExcursionCost("Egypt", 4, 4, MealPlan::ThreeMeals) << std::endl;
    std::cout << "Ski, Italy, 5 days, 6 stars, TwoMeals: "
              << facade.SkiCost("Italy", 5, 6, MealPlan::TwoMeals) << std::endl;

    // Тесты
    std::cout << "\nTests:" << std::endl;
    GasAdapter b(0.05, 1.4, 0.028);
    check(equal(b.GetDp(300, 350), 415500), "adapter: GetDp");
    b.ModifVolume(0.05);
    check(equal(b.GetDp(300, 350), 207750), "adapter: ModifVolume halves dP");
    check(b.Passport().find("V=0.1 m3") != std::string::npos, "adapter: Passport");

    // Суточные суммы разные: 50+60+45=155, 70+80+25=175, 100+120+15=235
    check(equal(facade.BeachCost("Turkey", 7, 3, MealPlan::AllInclusive), 155 * 7 * 1.0), "facade: beach");
    check(equal(facade.ExcursionCost("Egypt", 4, 4, MealPlan::ThreeMeals), 175 * 4 * 0.9), "facade: excursion");
    check(equal(facade.SkiCost("Italy", 5, 6, MealPlan::TwoMeals), 235 * 5 * 1.3), "facade: ski");

    bool thrown = false;
    try { facade.BeachCost("Mars", 7, 3, MealPlan::TwoMeals); } catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "facade: unknown country");

    return failed;
}