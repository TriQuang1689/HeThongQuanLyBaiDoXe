#pragma once

#include <iostream>
#include <string>

#include "IParkingStorage.h"
using namespace std;

class TextParkingStorage : public IParkingStorage {
public:
    explicit TextParkingStorage(const string path);
    ParkingSnapshot load() override;
    void save(const ParkingSnapshot& snapshot) override;

private:
    string filePath;
};