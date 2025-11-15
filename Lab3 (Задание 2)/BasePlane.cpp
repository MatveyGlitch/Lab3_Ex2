#include "BasePlane.h"
#include <iostream>
#include <fstream>

// Конструктор по умолчанию
BasePlane::BasePlane()
    : model_("Unknown"), airline_("Unknown"), year_(0)
{
}

// Конструктор с параметрами
BasePlane::BasePlane(const std::string& model,
                     const std::string& airline,
                     int year)
    : model_(model), airline_(airline), year_(year)
{
}

// Виртуальный деструктор
BasePlane::~BasePlane() {}

// Вывод информации
void BasePlane::printInfo() const
{
    std::cout << "Модель: " << model_
              << ", Авиалинии: " << airline_
              << ", Год выпуска: " << year_;
}

// Сериализация
void BasePlane::serialize(const std::string& filename) const
{
    std::ofstream fout(filename, std::ios::app); // append
    if (!fout) {
        std::cout << "Ошибка открытия файла: " << filename << "\n";
        return;
    }

    fout << model_ << "\n";
    fout << airline_ << "\n";
    fout << year_ << "\n";
    fout << "-------------------------\n";

    fout.close();
}

// Десериализация
void BasePlane::deserialize(const std::string& filename)
{
    std::ifstream fin(filename);
    if (!fin) {
        std::cout << "Ошибка чтения файла: " << filename << "\n";
        return;
    }

    std::string line;
    BasePlane temp;
    while (std::getline(fin, line)) {
        if (line.empty() || line == "-------------------------")
            continue;

        temp.model_ = line;
        std::getline(fin, temp.airline_);
        fin >> temp.year_;
        fin.ignore();

        *this = temp;
    }

    fin.close();
}