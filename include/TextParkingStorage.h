#pragma once

#include <iostream>
#include <string>

using namespace std;

class TextParkingStorage : public IParkingStorage {
public:
    explicit TextParkingStorage(const string path);
    ParkingSnapshot load() override;
    void save(const ParkingSnapshot& snapshot) override;

private:
    string filePath;
};