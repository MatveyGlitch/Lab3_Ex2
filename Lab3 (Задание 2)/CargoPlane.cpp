#include "CargoPlane.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

CargoPlane::CargoPlane()
    : BasePlane(), cargoCapacity_(50000), currentLoad_(0)
{
}

CargoPlane::CargoPlane(const std::string& model,
    const std::string& airline,
    int year,
    int cargoCapacity)
    : BasePlane(model, airline, year),
    cargoCapacity_(cargoCapacity), currentLoad_(0)
{
}

// ILoadable реализация
void CargoPlane::setLoad(double value)
{
    if (value + currentLoad_ > cargoCapacity_)
    {
        cout << "Ошибка: превышение грузовместимости!\n";
        return;
    }
    currentLoad_ += (int)value;
}

double CargoPlane::getLoad() const
{
    return currentLoad_;
}

double CargoPlane::getMaxLoad() const
{
    return cargoCapacity_;
}

double CargoPlane::getLoadPercent() const
{
    return (double)currentLoad_ / cargoCapacity_ * 100.0;
}

// Вывод информации
void CargoPlane::printInfo() const
{
    cout << "[Грузовой] ";
    BasePlane::printInfo();
    cout << ", Груз: " << currentLoad_
        << "/" << cargoCapacity_
        << " кг, Загруженность: " << fixed << setprecision(1)
        << getLoadPercent() << "%\n";
}

// Сериализация
void CargoPlane::serialize(const std::string& filename) const
{
    ofstream fout(filename);

    fout << "Cargo\n";
    fout << model_ << "\n";
    fout << airline_ << "\n";
    fout << year_ << "\n";
    fout << cargoCapacity_ << "\n";
    fout << currentLoad_ << "\n";

    fout.close();
}

// Десериализация
void CargoPlane::deserialize(const std::string& filename){
    ifstream fin(filename);

    string type;
    fin >> type;
    fin.ignore();

    getline(fin, model_);
    getline(fin, airline_);
    fin >> year_;
    fin >> cargoCapacity_;
    fin >> currentLoad_;

    fin.close();
}