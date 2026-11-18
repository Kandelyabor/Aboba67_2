#include "TrainList.h"
#include "Exception.h"
#include <iostream>

void TrainList::resize(size_t newCap) {
    TRAIN* newData = new TRAIN[newCap];
    for (size_t i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCap;
}

TrainList::TrainList() : data(nullptr), size(0), capacity(0) {
    std::cout << "[LOG] TrainList: Создан пустой динамический контейнер\n";
}

TrainList::TrainList(const TrainList& other) : size(other.size), capacity(other.capacity) {
    if (capacity > 0) {
        data = new TRAIN[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    } else {
        data = nullptr;
    }
    std::cout << "[LOG] TrainList: Вызван конструктор копирования контейнера\n";
}

TrainList::~TrainList() {
    delete[] data;
    std::cout << "[LOG] TrainList: Очищен динамический массив поездов\n";
}

TrainList& TrainList::operator=(const TrainList& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        if (capacity > 0) {
            data = new TRAIN[capacity];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }
    return *this;
}

size_t TrainList::getSize() const { return size; }

TRAIN& TrainList::get(size_t index) {
    if (index >= size) throw CustomException("Индекс выходит за границы массива!");
    return data[index];
}

const TRAIN& TrainList::get(size_t index) const {
    if (index >= size) throw CustomException("Индекс выходит за границы массива!");
    return data[index];
}

void TrainList::insert(size_t index, const TRAIN& item) {
    if (index > size) throw CustomException("Недопустимая позиция для вставки элемента!");
    if (size == capacity) {
        resize(capacity == 0 ? 2 : capacity * 2);
    }
    for (size_t i = size; i > index; --i) {
        data[i] = data[i - 1];
    }
    data[index] = item;
    ++size;
}

void TrainList::push_back(const TRAIN& item) {
    insert(size, item);
}

void TrainList::remove(size_t index) {
    if (index >= size) throw CustomException("Попытка удаления по несуществующему индексу!");
    for (size_t i = index; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    --size;
}

void TrainList::edit(size_t index, const TRAIN& item) {
    if (index >= size) throw CustomException("Попытка редактирования по несуществующему индексу!");
    data[index] = item;
}

void TrainList::sortByTime() {
    for (size_t i = 0; i + 1 < size; ++i) {
        for (size_t j = 0; j + 1 < size - i; ++j) {
            if (data[j + 1] < data[j]) {
                TRAIN tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
        }
    }
}

void TrainList::searchByDestination(const std::string& dest) const {
    bool found = false;
    for (size_t i = 0; i < size; ++i) {
        if (data[i].getDestination() == dest) {
            std::cout << data[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Поездов, направляющихся в пункт \"" << dest << "\", не найдено.\n";
    }
}

void TrainList::printAll() const {
    if (size == 0) {
        std::cout << "Список поездов пуст.\n";
        return;
    }
    for (size_t i = 0; i < size; ++i) {
        std::cout << "[" << i << "] " << data[i] << "\n";
    }
}
