#ifndef PARKING_HISTORYFILTER_H
#define PARKING_HISTORYFILTER_H

#include <optional>
#include <string>
#include "Types.h"

// optional không có giá trị nghĩa là không áp dụng điều kiện đó.
// Các điều kiện kết hợp AND; khoảng giờ vào [entryFrom, entryTo).
struct HistoryFilter {
    std::optional<std::string> licensePlate;
    std::optional<VehicleType> vehicleType;
    std::optional<TicketStatus> status;
    std::optional<TimePoint> entryFrom;
    std::optional<TimePoint> entryTo;
};

#endif // PARKING_HISTORYFILTER_H
