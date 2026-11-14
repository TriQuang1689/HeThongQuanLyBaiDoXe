#ifndef PARKING_TEXTPARKINGSTORAGE_H
#define PARKING_TEXTPARKINGSTORAGE_H

#include <string>
#include <vector>
#include "IParkingStorage.h"

class TextParkingStorage : public IParkingStorage {
private:
    std::string filePath;

public:
    explicit TextParkingStorage(std::string path);
    std::vector<ParkingSlotRecord> load() override;
    void save(const std::vector<ParkingSlotRecord>& slots) override;
};

#endif // PARKING_TEXTPARKINGSTORAGE_H
