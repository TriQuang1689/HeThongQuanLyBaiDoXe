#ifndef HISTORY_FILTER_H
#define HISTORY_FILTER_H

#include <optional>
#include <string>

#include "Types.h"

struct HistoryFilter {
    std::optional<std::string> licensePlate;
    std::optional<VehicleType> vehicleType;
    std::optional<TicketStatus> status;
    std::optional<TimePoint> entryFrom;
    std::optional<TimePoint> entryTo;
};

#endif