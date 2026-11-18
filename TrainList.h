#pragma once
#include "Train.h"

class TrainList {
private:
    TRAIN* data;
    size_t size;
    size_t capacity;

    void resize(size_t newCap);

public:
    TrainList();
    TrainList(const TrainList& other);
    ~TrainList();

    TrainList& operator=(const TrainList& other);

    size_t getSize() const;
    TRAIN& get(size_t index);
    const TRAIN& get(size_t index) const;

    void insert(size_t index, const TRAIN& item);
    void push_back(const TRAIN& item);
    void remove(size_t index);
    void edit(size_t index, const TRAIN& item);

    void sortByTime();
    void searchByDestination(const std::string& dest) const;
    void printAll() const;
};
