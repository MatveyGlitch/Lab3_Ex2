#pragma once
#include "BasePlane.h"
#include "ILoadable.h"

class CargoPlane : public BasePlane, public ILoadable
{
private:
    int cargoCapacity_;   // максимальная грузоподъемность (кг)
    int currentLoad_;     // текущий груз

public:
    CargoPlane();
    CargoPlane(const std::string& model,
        const std::string& airline,
        int year,
        int cargoCapacity);

    // Реализация ILoadable
    void setLoad(double value) override;
    double getLoad() const override;
    double getMaxLoad() const override;
    double getLoadPercent() const override;

    void printInfo() const override;

    void serialize(const std::string& filename) const override;
    void deserialize(const std::string& filename) override;
};
