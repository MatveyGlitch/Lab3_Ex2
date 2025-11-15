#pragma once

class ILoadable
{
public:
    virtual ~ILoadable() = default;

    // Задать загрузку (пассажиры или груз)
    virtual void setLoad(double value) = 0;

    // Получить текущую загрузку
    virtual double getLoad() const = 0;

    // Получить максимальную загрузку
    virtual double getMaxLoad() const = 0;

    // Получить загрузку в %
    virtual double getLoadPercent() const = 0;
};
