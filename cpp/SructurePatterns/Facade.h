#pragma once
#include <map>
#include <stdexcept>
#include <string>

enum class MealPlan { TwoMeals, ThreeMeals, AllInclusive };

class Hotel {
public:
    double DailyPrice(int stars) const { return 20.0 * stars; }
};

class Meals {
public:
    double DailyPrice(MealPlan plan) const {
        if (plan == MealPlan::TwoMeals) return 15;
        if (plan == MealPlan::ThreeMeals) return 25;
        return 45;
    }
};

class Country {
    std::map<std::string, double> coefficients;
public:
    Country() : coefficients({{"Turkey", 1.0}, {"Egypt", 0.9}, {"Italy", 1.3}}) {}

    double Coefficient(const std::string& name) const {
        auto it = coefficients.find(name);
        if (it == coefficients.end()) throw std::invalid_argument("unknown country");
        return it->second;
    }
};

// Классы подсистемы сами считают стоимость, фасад только перенаправляет вызов
class Tour {
public:
    virtual ~Tour() = default;
    virtual double DailyPrice() const = 0;

    double Cost(const Hotel& hotel, const Meals& meals, const Country& country,
                const std::string& c, int days, int stars, MealPlan m) const {
        return (DailyPrice() + hotel.DailyPrice(stars) + meals.DailyPrice(m)) * days * country.Coefficient(c);
    }
};

class BeachTour : public Tour {
public:
    double DailyPrice() const override { return 50; }
};

class ExcursionTour : public Tour {
public:
    double DailyPrice() const override { return 70; }
};

class SkiTour : public Tour {
public:
    double DailyPrice() const override { return 100; }
};

class TravelFacade {
    BeachTour beach;
    ExcursionTour excursion;
    SkiTour ski;
    Hotel hotel;
    Meals meals;
    Country country;

public:
    TravelFacade() = default;

    double BeachCost(const std::string& c, int days, int stars, MealPlan m) const {
        return beach.Cost(hotel, meals, country, c, days, stars, m);
    }
    double ExcursionCost(const std::string& c, int days, int stars, MealPlan m) const {
        return excursion.Cost(hotel, meals, country, c, days, stars, m);
    }
    double SkiCost(const std::string& c, int days, int stars, MealPlan m) const {
        return ski.Cost(hotel, meals, country, c, days, stars, m);
    }
};