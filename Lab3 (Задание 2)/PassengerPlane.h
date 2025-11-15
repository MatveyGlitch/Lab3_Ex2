#pragma once
#include "BasePlane.h"
#include "ILoadable.h"

class PassengerPlane : public BasePlane, public ILoadable
{
private:
    int capacity_;
    int passengers_;

public:
    PassengerPlane();
    PassengerPlane(const std::string& model,
        const std::string& airline,
        int year,
        int capacity);

    // Реализация интерфейса ILoadable
    void setLoad(double value) override;
    double getLoad() const override;
    double getMaxLoad() const override;
    double getLoadPercent() const override;

    // Собственные методы
    void simulateFlights(int flightCount = 3);

    void printInfo() const override;

    void serialize(const std::string& filename) const override;
    void deserialize(const std::string& filename) override;
};
