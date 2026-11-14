#ifndef PARKING_CSVTICKETSTORAGE_H
#define PARKING_CSVTICKETSTORAGE_H

#include <string>
#include <vector>
#include "ITicketStorage.h"

// Định dạng: ticketId,plate,vehicleType,slotId,entrySec,exitSec,hourlyRate
// (thời gian là số giây từ epoch UTC; vehicleType: 0=Motorbike,1=Car,2=Truck).
class CsvTicketStorage : public ITicketStorage {
private:
    std::string filePath;

public:
    explicit CsvTicketStorage(std::string path);
    std::vector<Ticket> load() override;
    void save(const std::vector<Ticket>& completed) override;
};

#endif // PARKING_CSVTICKETSTORAGE_H
