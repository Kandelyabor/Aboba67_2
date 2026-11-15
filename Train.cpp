#include "Train.h"
#include "Exception.h"
#include <iomanip>

TRAIN::TRAIN() : destination("Неизвестно"), trainNumber(0), hours(0), minutes(0) {
    std::cout << "[LOG] TRAIN: Вызван конструктор без параметров для поезда #" << trainNumber << "\n";
}

TRAIN::TRAIN(const std::string& dest, int num, int h, int m) {
    if (num <= 0) throw CustomException("Номер поезда должен быть положительным числом!");
    if (h < 0 || h > 23 || m < 0 || m > 59) throw CustomException("Некорректное время отправления!");

    destination = dest;
    trainNumber = num;
    hours = h;
    minutes = m;
    std::cout << "[LOG] TRAIN: Вызван конструктор с параметрами для поезда #" << trainNumber << " (" << destination << ")\n";
}

TRAIN::TRAIN(const TRAIN& other)
    : destination(other.destination), trainNumber(other.trainNumber), hours(other.hours), minutes(other.minutes) {
    std::cout << "[LOG] TRAIN: Вызван конструктор копирования для поезда #" << trainNumber << "\n";
}

TRAIN::~TRAIN() {
    std::cout << "[LOG] TRAIN: Вызван деструктор для поезда #" << trainNumber << " (" << destination << ")\n";
}

TRAIN& TRAIN::operator=(const TRAIN& other) {
    if (this != &other) {
        destination = other.destination;
        trainNumber = other.trainNumber;
        hours = other.hours;
        minutes = other.minutes;
    }
    return *this;
}

bool TRAIN::operator<(const TRAIN& other) const {
    if (hours != other.hours) {
        return hours < other.hours;
    }
    return minutes < other.minutes;
}

std::string TRAIN::getDestination() const { return destination; }
int TRAIN::getTrainNumber() const { return trainNumber; }
int TRAIN::getHours() const { return hours; }
int TRAIN::getMinutes() const { return minutes; }

void TRAIN::setDestination(const std::string& dest) {
    if (dest.empty()) throw CustomException("Пункт назначения не может быть пустым!");
    destination = dest;
}

void TRAIN::setTrainNumber(int num) {
    if (num <= 0) throw CustomException("Номер поезда должен быть положительным числом!");
    trainNumber = num;
}

void TRAIN::setTime(int h, int m) {
    if (h < 0 || h > 23 || m < 0 || m > 59) throw CustomException("Некорректное значение часов или минут!");
    hours = h;
    minutes = m;
}

std::ostream& operator<<(std::ostream& os, const TRAIN& t) {
    os << "Поезд #" << t.trainNumber 
       << " | Направление: " << t.destination 
       << " | Отправление: " 
       << std::setfill('0') << std::setw(2) << t.hours << ":" 
       << std::setfill('0') << std::setw(2) << t.minutes;
    return os;
}

std::istream& operator>>(std::istream& is, TRAIN& t) {
    std::cout << "Введите пункт назначения: ";
    std::string dest;
    std::getline(is >> std::ws, dest);

    std::cout << "Введите номер поезда: ";
    int num;
    if (!(is >> num)) {
        throw CustomException("Ошибка считывания номера поезда!");
    }

    std::cout << "Введите часы отправления (0-23): ";
    int h;
    if (!(is >> h)) {
        throw CustomException("Ошибка считывания часов!");
    }

    std::cout << "Введите минуты отправления (0-59): ";
    int m;
    if (!(is >> m)) {
        throw CustomException("Ошибка считывания минут!");
    }

    t.setDestination(dest);
    t.setTrainNumber(num);
    t.setTime(h, m);
    return is;
}
