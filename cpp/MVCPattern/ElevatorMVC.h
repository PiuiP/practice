#pragma once
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update() = 0;
};

class Observable {
protected:
    std::vector<IObserver*> observers;

public:
    virtual ~Observable() = default;

    void addObserver(IObserver* obs) {
        if (!obs) return;
        if (std::find(observers.begin(), observers.end(), obs) == observers.end()) {
            observers.push_back(obs);
        }
    }

    void removeObserver(IObserver* obs) {
        observers.erase(std::remove(observers.begin(), observers.end(), obs), observers.end());
    }

    void notifyUpdate() {
        for (IObserver* obs : observers) {
            if (obs) obs->update();
        }
    }
};

// Model: состояние и доменная логика грузового лифта
class FreightElevatorModel : public Observable {
    int currentFloor = 1;
    double maxCapacity;
    double currentLoad = 0.0;
    bool hasPower = true;
    bool emergency = false;
    std::string state = "Покой";
    std::string lastMessage = "Готов к работе";

    void syncState() {
        if (emergency) {
            state = "Авария";
        } else if (!hasPower) {
            state = "Нет питания";
        } else if (currentLoad > maxCapacity) {
            state = "Перегружен";
        } else {
            state = "Покой";
        }
    }

public:
    explicit FreightElevatorModel(double capacity, int startFloor = 1)
        : currentFloor(startFloor), maxCapacity(capacity) {
        syncState();
    }

    int getFloor() const { return currentFloor; }
    double getMaxCapacity() const { return maxCapacity; }
    double getCurrentLoad() const { return currentLoad; }
    bool isPowered() const { return hasPower; }
    bool isEmergency() const { return emergency; }
    const std::string& getState() const { return state; }
    const std::string& getLastMessage() const { return lastMessage; }

    bool callToFloor(int targetFloor) {
        if (emergency) {
            lastMessage = "Отказ: авария";
            notifyUpdate();
            return false;
        }
        if (!hasPower) {
            lastMessage = "Отказ: нет питания";
            notifyUpdate();
            return false;
        }
        if (currentLoad > maxCapacity) {
            lastMessage = "Отказ: лифт перегружен";
            notifyUpdate();
            return false;
        }
        if (targetFloor == currentFloor) {
            lastMessage = "Уже на этаже " + std::to_string(targetFloor);
            notifyUpdate();
            return true;
        }
        state = "Движение";
        currentFloor = targetFloor;
        syncState();
        lastMessage = "Прибыл на этаж " + std::to_string(currentFloor);
        notifyUpdate();
        return true;
    }

    bool loadCargo(double weight) {
        if (weight <= 0.0) {
            lastMessage = "Некорректный вес груза";
            notifyUpdate();
            return false;
        }
        if (emergency) {
            lastMessage = "Отказ: погрузка запрещена при аварии";
            notifyUpdate();
            return false;
        }
        currentLoad += weight;
        syncState();
        lastMessage = (currentLoad > maxCapacity)
            ? "Перегруз (" + std::to_string(static_cast<int>(currentLoad)) + " кг)"
            : "Загружено " + std::to_string(static_cast<int>(weight)) + " кг";
        notifyUpdate();
        return true;
    }

    bool unloadCargo(double weight) {
        if (weight <= 0.0) {
            lastMessage = "Некорректный вес разгрузки";
            notifyUpdate();
            return false;
        }
        currentLoad = std::max(0.0, currentLoad - weight);
        if (emergency && currentLoad == 0.0) {
            emergency = false;
        }
        syncState();
        lastMessage = "Разгружено " + std::to_string(static_cast<int>(weight)) + " кг";
        notifyUpdate();
        return true;
    }

    void cutPower() {
        hasPower = false;
        syncState();
        lastMessage = "Отключено питание";
        notifyUpdate();
    }

    void restorePower() {
        hasPower = true;
        syncState();
        lastMessage = "Питание восстановлено";
        notifyUpdate();
    }

    void triggerEmergency() {
        emergency = true;
        syncState();
        lastMessage = "Зафиксирована авария";
        notifyUpdate();
    }
};

// View 1: компактная строковая панель
class CompactElevatorView : public IObserver {
    FreightElevatorModel* model;

public:
    explicit CompactElevatorView(FreightElevatorModel* m) : model(m) {
        if (model) model->addObserver(this);
    }

    ~CompactElevatorView() override {
        if (model) model->removeObserver(this);
    }

    void update() override {
        print();
    }

    void print() const {
        if (!model) return;
        std::cout << "[CompactView] Этаж: " << model->getFloor()
                  << " | Груз: " << model->getCurrentLoad() << "/" << model->getMaxCapacity()
                  << " кг | Состояние: " << model->getState()
                  << " (" << model->getLastMessage() << ")\n";
    }
};

// View 2: расширенная карточка состояния
class DetailedElevatorView : public IObserver {
    FreightElevatorModel* model;

public:
    explicit DetailedElevatorView(FreightElevatorModel* m) : model(m) {
        if (model) model->addObserver(this);
    }

    ~DetailedElevatorView() override {
        if (model) model->removeObserver(this);
    }

    void update() override {
        std::cout << "--- DetailedView update ---\n";
        print();
    }

    void print() const {
        if (!model) return;
        std::cout << "  Текущий этаж : " << model->getFloor() << "\n"
                  << "  Нагрузка     : " << model->getCurrentLoad() << " / " << model->getMaxCapacity() << " кг\n"
                  << "  Питание      : " << (model->isPowered() ? "да" : "нет") << "\n"
                  << "  Авария       : " << (model->isEmergency() ? "да" : "нет") << "\n"
                  << "  Статус       : " << model->getState() << "\n"
                  << "  Событие      : " << model->getLastMessage() << "\n\n";
    }
};

// Controller: принимает команды и меняет Model
class ElevatorController {
    FreightElevatorModel* model;

public:
    explicit ElevatorController(FreightElevatorModel* m) : model(m) {}

    bool requestFloor(int floor) {
        return model ? model->callToFloor(floor) : false;
    }

    bool addCargo(double weight) {
        return model ? model->loadCargo(weight) : false;
    }

    bool removeCargo(double weight) {
        return model ? model->unloadCargo(weight) : false;
    }

    void powerOff() {
        if (model) model->cutPower();
    }

    void powerOn() {
        if (model) model->restorePower();
    }

    void emergencyStop() {
        if (model) model->triggerEmergency();
    }
};