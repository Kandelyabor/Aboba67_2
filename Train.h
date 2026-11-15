#pragma once
#include <iostream>
#include <string>

class TRAIN {
private:
    std::string destination; // Название пункта назначения
    int trainNumber;         // Номер поезда
    int hours;               // Время отправления (часы)
    int minutes;             // Время отправления (минуты)

public:
    // Конструкторы и деструктор
    TRAIN();
    TRAIN(const std::string& dest, int num, int h, int m);
    TRAIN(const TRAIN& other);
    ~TRAIN();

    // Операторы
    TRAIN& operator=(const TRAIN& other);
    bool operator<(const TRAIN& other) const;

    // Геттеры и сеттеры
    std::string getDestination() const;
    int getTrainNumber() const;
    int getHours() const;
    int getMinutes() const;

    void setDestination(const std::string& dest);
    void setTrainNumber(int num);
    void setTime(int h, int m);

    // Ввод/вывод
    friend std::ostream& operator<<(std::ostream& os, const TRAIN& t);
    friend std::istream& operator>>(std::istream& is, TRAIN& t);
};
