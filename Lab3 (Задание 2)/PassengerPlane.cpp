#include "PassengerPlane.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

PassengerPlane::PassengerPlane()
    : BasePlane(), capacity_(100), passengers_(0)
{
}

PassengerPlane::PassengerPlane(const std::string& model,
    const std::string& airline,
    int year,
    int capacity)
    : BasePlane(model, airline, year),
    capacity_(capacity), passengers_(0)
{
}

// ILoadable реализация
void PassengerPlane::setLoad(double value)
{
    passengers_ = (value > capacity_) ? capacity_ : static_cast<int>(value);
}

double PassengerPlane::getLoad() const
{
    return passengers_;
}

double PassengerPlane::getMaxLoad() const
{
    return capacity_;
}

double PassengerPlane::getLoadPercent() const
{
    return (double)passengers_ / capacity_ * 100.0;
}

// Имитация рейсов
void PassengerPlane::simulateFlights(int flightCount)
{
    srand(time(nullptr) + rand());
    cout << "Рейсы для пассажирского самолёта " << model_ << ":\n";

    for (int i = 0; i < flightCount; i++)
    {
        passengers_ = rand() % (capacity_ + 1);
        cout << "  Рейс " << i + 1 << ": "
            << passengers_
            << " пассажиров (" << getLoadPercent() << "%)\n";
    }
}

// Вывод информации
void PassengerPlane::printInfo() const
{
    cout << "[Пассажирский] ";
    BasePlane::printInfo();
    cout << ", Мест: " << capacity_
        << ", Пассажиров: " << passengers_
        << ", Загруженность: " << fixed << setprecision(1)
        << getLoadPercent() << "%\n";
}

// Сериализация
void PassengerPlane::serialize(const std::string& filename) const
{
    ofstream fout(filename);

    fout << "Passenger\n";
    fout << model_ << "\n";
    fout << airline_ << "\n";
    fout << year_ << "\n";
    fout << capacity_ << "\n";
    fout << passengers_ << "\n";

    fout.close();
}

// Десериализация
void PassengerPlane::deserialize(const std::string& filename)
{
    ifstream fin(filename);

    string type;
    fin >> type;
    fin.ignore();

    getline(fin, model_);
    getline(fin, airline_);
    fin >> year_;
    fin >> capacity_;
    fin >> passengers_;

    fin.close();
}

