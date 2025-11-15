#include <iostream>
#include <vector>
#include "PassengerPlane.h"
#include "CargoPlane.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    // Создание самолетов
    vector<BasePlane*> planes;

    planes.push_back(new PassengerPlane("A320", "Aeroflot", 2018, 180));
    planes.push_back(new PassengerPlane("SSJ-100", "Azimuth", 2021, 98));

    planes.push_back(new CargoPlane("IL-76", "Volga-Dnepr", 2010, 48000));
    planes.push_back(new CargoPlane("AN-124", "Antonov", 2005, 120000));

    // Вывод информации о самолетах
    cout << "\n--- Информация о самолетах ---\n";
    for (auto p : planes) {
        p->printInfo();
    }

    // Демонстрация полиморфного load()
    cout << "\n--- Демонстрация полиморфного load() ---\n";
    for (auto p : planes) {
        ILoadable* loader = dynamic_cast<ILoadable*>(p);
        if (loader) {
            cout << "Попытка загрузить 1000 кг / пассажиров\n";
            loader->setLoad(1000); // для пассажирских — интерпретируем как «пассажиры», для грузовых — кг
        }
    }

    // RTTI: определяем тип самолета
    cout << "\n--- Определение типа самолета (RTTI) ---\n";
    for (auto p : planes) {
        if (dynamic_cast<PassengerPlane*>(p))
            cout << "[RTTI] " << "Пассажирский самолет: ";
        else if (dynamic_cast<CargoPlane*>(p))
            cout << "[RTTI] " << "Грузовой самолет: ";

        p->printInfo();
    }

    // Очистка памяти
    for (auto p : planes) {
        delete p;
    }

    return 0;
}