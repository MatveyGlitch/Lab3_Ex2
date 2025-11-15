#pragma once
#include <string>

class BasePlane
{
protected:
    std::string model_;
    std::string airline_;
    int year_;

public:
    BasePlane();
    BasePlane(const std::string& model,
        const std::string& airline,
        int year);

    virtual ~BasePlane();

    // Виртуальный метод для вывода информации
    virtual void printInfo() const;

    // Методы сериализации / десериализации
    virtual void serialize(const std::string& filename) const;
    virtual void deserialize(const std::string& filename);
};
