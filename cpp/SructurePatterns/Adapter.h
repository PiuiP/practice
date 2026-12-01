#pragma once
#include <sstream>
#include <string>


class GasBalloon {
protected:
    double Volume;
    double Mass; 
    double Molar;
public:
    GasBalloon(double volume, double mass, double molar) : Volume(volume), Mass(mass), Molar(molar) {}

    double GetPressure(int T) const { return AmountOfMatter() * 8.31 * T / Volume; }
    double AmountOfMatter() const { return Mass / Molar; }

    std::string ToString() const {
        std::ostringstream os;
        os << "Balloon: V=" << Volume << " m3, m=" << Mass << " kg, M=" << Molar << " kg/mol";
        return os.str();
    }
};

class IBalloon {
public:
    virtual void ModifVolume(double dV) = 0;
    virtual double GetDp(int T0, int T1) const = 0;
    virtual std::string Passport() const = 0;
    virtual ~IBalloon() = default;
};

class BalloonAdapter : public IBalloon, private GasBalloon {
public:
    BalloonAdapter(double volume, double mass, double molar) : GasBalloon(volume, mass, molar) {}

    void ModifVolume(double dV) override { Volume += dV; }
    double GetDp(int T0, int T1) const override { return GetPressure(T1) - GetPressure(T0); }
    std::string Passport() const override { return ToString(); }
};