#pragma once
#include <iostream>
#include <random>
#include <string>

class FreightElevator;

// Интерфейс состояния
class IElevatorState {
public:
    virtual ~IElevatorState() = default;
    virtual std::string Name() const = 0;

    virtual void CallToFloor(FreightElevator& lift, int targetFloor) = 0;
    virtual void Load(FreightElevator& lift, double weight) = 0;
    virtual void Unload(FreightElevator& lift, double weight) = 0;
    virtual void RestorePower(FreightElevator& lift) = 0;
};

// Конкретные состояния
class IdleState : public IElevatorState {
public:
    std::string Name() const override { return "Покой"; }
    void CallToFloor(FreightElevator& lift, int targetFloor) override;
    void Load(FreightElevator& lift, double weight) override;
    void Unload(FreightElevator& lift, double weight) override;
    void RestorePower(FreightElevator& lift) override;
};

class MovingState : public IElevatorState {
public:
    std::string Name() const override { return "Движение"; }
    void CallToFloor(FreightElevator& lift, int targetFloor) override;
    void Load(FreightElevator& lift, double weight) override;
    void Unload(FreightElevator& lift, double weight) override;
    void RestorePower(FreightElevator& lift) override;
};

class OverloadedState : public IElevatorState {
public:
    std::string Name() const override { return "Перегружен"; }
    void CallToFloor(FreightElevator& lift, int targetFloor) override;
    void Load(FreightElevator& lift, double weight) override;
    void Unload(FreightElevator& lift, double weight) override;
    void RestorePower(FreightElevator& lift) override;
};

class NoPowerState : public IElevatorState {
public:
    std::string Name() const override { return "Нет питания"; }
    void CallToFloor(FreightElevator& lift, int targetFloor) override;
    void Load(FreightElevator& lift, double weight) override;
    void Unload(FreightElevator& lift, double weight) override;
    void RestorePower(FreightElevator& lift) override;
};

class EmergencyState : public IElevatorState {
public:
    std::string Name() const override { return "Авария"; }
    void CallToFloor(FreightElevator& lift, int targetFloor) override;
    void Load(FreightElevator& lift, double weight) override;
    void Unload(FreightElevator& lift, double weight) override;
    void RestorePower(FreightElevator& lift) override;
};

// Класс конечного автомата (Грузовой лифт)
class FreightElevator {
    int currentFloor = 1;
    double maxCapacity;       // грузоподъёмность, кг
    double currentLoad = 0.0; // текущий вес груза, кг
    double powerOutageProb;   // вероятность отключения электроэнергии [0.0 .. 1.0]
    bool emergencyLocked = false;

    IdleState idleState;
    MovingState movingState;
    OverloadedState overloadedState;
    NoPowerState noPowerState;
    EmergencyState emergencyState;

    IElevatorState* state = &idleState;
    mutable std::mt19937 rng{std::random_device{}()};
    bool forcePowerOutageOnNextMove = false; // удобно для детерминированных тестов

public:
    FreightElevator(double capacity, double outageProbability, int startFloor = 1)
        : maxCapacity(capacity), powerOutageProb(outageProbability), currentFloor(startFloor) {}

    void SetState(IElevatorState& nextState) { state = &nextState; }

    IElevatorState& Idle() { return idleState; }
    IElevatorState& Moving() { return movingState; }
    IElevatorState& Overloaded() { return overloadedState; }
    IElevatorState& NoPower() { return noPowerState; }
    IElevatorState& Emergency() { return emergencyState; }

    int CurrentFloor() const { return currentFloor; }
    void SetFloor(int floor) { currentFloor = floor; }

    double MaxCapacity() const { return maxCapacity; }
    double CurrentLoad() const { return currentLoad; }
    void AddLoad(double weight) { currentLoad += weight; }
    void RemoveLoad(double weight) {
        currentLoad -= weight;
        if (currentLoad < 0.0) currentLoad = 0.0;
    }

    bool IsEmergencyLocked() const { return emergencyLocked; }
    void SetEmergencyLocked(bool locked) { emergencyLocked = locked; }

    void ForcePowerOutageNextMove(bool flag) { forcePowerOutageOnNextMove = flag; }

    bool RollPowerOutage() {
        if (forcePowerOutageOnNextMove) {
            forcePowerOutageOnNextMove = false;
            return true;
        }
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(rng) < powerOutageProb;
    }

    std::string StateName() const { return state->Name(); }

    // Операции, делегируемые текущему состоянию
    void CallToFloor(int targetFloor) { state->CallToFloor(*this, targetFloor); }
    void Load(double weight) { state->Load(*this, weight); }
    void Unload(double weight) { state->Unload(*this, weight); }
    void RestorePower() { state->RestorePower(*this); }
};

// Реализация методов состояний
inline void IdleState::CallToFloor(FreightElevator& lift, int targetFloor) {
    if (targetFloor == lift.CurrentFloor()) {
        std::cout << "Лифт уже на этаже " << targetFloor << ".\n";
        return;
    }
    lift.SetState(lift.Moving());
    std::cout << "Движение с этажа " << lift.CurrentFloor() << " на этаж " << targetFloor << "...\n";
    if (lift.RollPowerOutage()) {
        lift.SetState(lift.NoPower());
        std::cout << "Пропало питание во время движения! Остановка.\n";
        return;
    }
    lift.SetFloor(targetFloor);
    lift.SetState(lift.Idle());
    std::cout << "Лифт прибыл на этаж " << lift.CurrentFloor() << ".\n";
}

inline void IdleState::Load(FreightElevator& lift, double weight) {
    if (weight <= 0) return;
    lift.AddLoad(weight);
    if (lift.CurrentLoad() > lift.MaxCapacity()) {
        lift.SetState(lift.Overloaded());
        std::cout << "Перегруз! Текущий вес: " << lift.CurrentLoad()
                  << " / " << lift.MaxCapacity() << " кг.\n";
    } else {
        std::cout << "Загружено " << weight << " кг. Текущий вес: " << lift.CurrentLoad() << " кг.\n";
    }
}

inline void IdleState::Unload(FreightElevator& lift, double weight) {
    if (weight <= 0) return;
    lift.RemoveLoad(weight);
    std::cout << "Разгружено " << weight << " кг. Текущий вес: " << lift.CurrentLoad() << " кг.\n";
}

inline void IdleState::RestorePower(FreightElevator& lift) {
    std::cout << "Питание уже в норме (состояние: " << lift.StateName() << ").\n";
}

inline void MovingState::CallToFloor(FreightElevator& lift, int targetFloor) {
    std::cout << "Лифт уже в движении, вызов на этаж " << targetFloor << " поставлен в очередь.\n";
}

inline void MovingState::Load(FreightElevator& lift, double) {
    std::cout << "Нельзя загружать лифт во время движения.\n";
}

inline void MovingState::Unload(FreightElevator& lift, double) {
    std::cout << "Нельзя разгружать лифт во время движения.\n";
}

inline void MovingState::RestorePower(FreightElevator& lift) {
    std::cout << "Питание подаётся в штатном режиме.\n";
}

inline void OverloadedState::CallToFloor(FreightElevator&, int targetFloor) {
    std::cout << "Движение на этаж " << targetFloor << " заблокировано: лифт перегружен!\n";
}

inline void OverloadedState::Load(FreightElevator& lift, double weight) {
    if (weight > 0) lift.AddLoad(weight);
    std::cout << "Лифт всё ещё перегружен (" << lift.CurrentLoad()
              << " / " << lift.MaxCapacity() << " кг).\n";
}

inline void OverloadedState::Unload(FreightElevator& lift, double weight) {
    if (weight <= 0) return;
    lift.RemoveLoad(weight);
    if (lift.CurrentLoad() <= lift.MaxCapacity()) {
        lift.SetState(lift.Idle());
        std::cout << "Перегруз снят (" << lift.CurrentLoad() << " кг). Лифт в состоянии Покой.\n";
    } else {
        std::cout << "Частично разгружено, но перегруз сохраняется (" << lift.CurrentLoad() << " кг).\n";
    }
}

inline void OverloadedState::RestorePower(FreightElevator&) {
    std::cout << "Питание есть, но требуется разгрузка.\n";
}

inline void NoPowerState::CallToFloor(FreightElevator&, int) {
    std::cout << "Нет питания: вызов невозможен.\n";
}

inline void NoPowerState::Load(FreightElevator& lift, double weight) {
    if (weight > 0) lift.AddLoad(weight);
    std::cout << "Груз добавлен при отсутствии питания (" << lift.CurrentLoad() << " кг).\n";
}

inline void NoPowerState::Unload(FreightElevator& lift, double weight) {
    if (weight <= 0) return;
    lift.RemoveLoad(weight);
    std::cout << "Груз снят при отсутствии питания (" << lift.CurrentLoad() << " кг).\n";
}

inline void NoPowerState::RestorePower(FreightElevator& lift) {
    if (lift.IsEmergencyLocked()) {
        lift.SetState(lift.Emergency());
        std::cout << "Питание восстановлено, но зафиксирована авария!\n";
        return;
    }
    if (lift.CurrentLoad() > lift.MaxCapacity()) {
        lift.SetState(lift.Overloaded());
        std::cout << "Питание восстановлено, но лифт перегружен.\n";
    } else {
        lift.SetState(lift.Idle());
        std::cout << "Питание восстановлено. Лифт в состоянии Покой.\n";
    }
}

inline void EmergencyState::CallToFloor(FreightElevator&, int) {
    std::cout << "Авария: движение запрещено.\n";
}

inline void EmergencyState::Load(FreightElevator&, double) {
    std::cout << "Авария: погрузка запрещена.\n";
}

inline void EmergencyState::Unload(FreightElevator& lift, double weight) {
    if (weight > 0) lift.RemoveLoad(weight);
    if (lift.CurrentLoad() == 0.0) {
        lift.SetEmergencyLocked(false);
        lift.SetState(lift.Idle());
        std::cout << "Груз полностью снят, авария сброшена. Лифт в состоянии Покой.\n";
    } else {
        std::cout << "Авария активна, остаток груза: " << lift.CurrentLoad() << " кг.\n";
    }
}

inline void EmergencyState::RestorePower(FreightElevator& lift) {
    std::cout << "Питание подано, но лифт остаётся в состоянии Авария до разгрузки.\n";
}