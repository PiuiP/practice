//Уровни совместимости: 
//1. одна возможность, дургое имя -> адаптер просто переименовывает
//2. одна возможность, другие типы/единицы  -> адаптер преобразовывает (рубли->копейки, 
//                                                                      `std::string`->`const char*`, 
//                                                                      Цельсии->Кельвины, 
//                                                                      код ошибки->исключение...)
//3. один метод клиента = несколько методов адаптируемого (например, у клиента просто reset(), а в адаптируемом классе
//                                                          эта логика разбита на несколько отдельных методов)  -> 
//                                                         -> адаптер преобразует запрос в один или несколько вызовов
//4. нужной возможности вообще нет, но она выводится из состояния -> адаптер может кобинировать резульататы вызовов для получения необходимого
# pragma once
# include <string>
# include <format>

//GasBaloon = Adaptee
class GasBaloon{
protected:
    double Volume{}; //m^3
    double Mass{}; //kg
    double Molar{}; //kg/mol

public:
    GasBaloon(double VolumeValue, double MassValue, double MolarValue) : Volume(VolumeValue), Mass(MassValue), Molar(MolarValue) {};
    virtual ~GasBaloon() = default;
    
    double GetPressure(int T) const {
        return AmountOfMatter() * 8.31 * T / Volume;
    }
    double AmountOfMatter() const {
        return Mass / Molar;
    }

    std::string ToString() const {
        return std::format("Balloon: V={} m3, m={} kg, M={} kg/mol", Volume, Mass, Molar); 
    }
};

//мой вариант: адаптер классов 
// ITarget - клиент видит только это, имплементируем адаптером
//                                    сложное слово(( тим набор методов, которые адаптер обязуется
//                                    реализовать, чтобы соединить несовметсимые компоненты
class InterfaceForClassAdapter{
    public:
    virtual ~InterfaceForClassAdapter() = default;

    virtual void ModifVolume(double dV) = 0; //valume+dV
    virtual double GetDp(int T0, int T1) const = 0; //pressure when temperature changes from T0 to T1
    virtual std::string Passport() const = 0; //object info

};

// Адаптер классов: два базовых, но наследуем их по-разному.
// private -> его public-методы становятся private и наружу не протекают, клиент не сможет вызвать старый API в обход ITarget;
// ! protected внутри адаптера по-прежнему доступны.
// public -> клиенту нужно преобразование GasAdapter& -> ITarget&.
class GasAdapter : private GasBaloon, public InterfaceForClassAdapter { //
    public:
    GasAdapter(double v, double m, double M) : GasBaloon(v, m, M) {}

    void ModifVolume (double dv) override { //преобразовываем 
        Volume += dv;
    }
    
    double GetDp(int T0, int T1) const override { //выводим из нексольких вызовов
        return GetPressure(T1) - GetPressure(T0);
    }

    std::string Passport() const override { //одна возможность, разные имена
        return ToString();
    }
};



//еще есть адаптер оъектов
//ITarget
class InterfaceForObjectAdapter{
    public:
    virtual ~InterfaceForObjectAdapter() = default;

    virtual double CalculateDp(int T0, int dT) const = 0; //pressure when t1 = t0 + dt
    virtual void ModifMass(double dm) = 0;//mass+dm
    virtual std::string GetData() const = 0;
};

class GasObjectAdapter : public InterfaceForObjectAdapter{ //реализуем только то, что ждет клиент
    private:
    GasBaloon& target; //а внутри уже держим адаптируемый объект
    public:
    GasObjectAdapter(GasBaloon& b) : target(b) {}

    double CalculateDp(int T0, int dt) const override{
        return target.GetPressure(T0 + dt) - target.GetPressure(T0);
    }
    void ModifMass(double dm) override {
        return; //Адапатеры объектов работают только с паблик-полями, при текущей реализации 
        //        адаптируемого класса не получится изменить занчение этого поля.
        //        Если перенесем масс в паблик, то просто target.Mass += dm;
    }
    std::string GetData() const override {
        return target.ToString();
    }
 
};
