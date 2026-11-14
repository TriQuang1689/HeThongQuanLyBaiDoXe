#ifndef PARKING_TYPES_H
#define PARKING_TYPES_H

#include <chrono>

enum class VehicleType { Motorbike, Car, Truck };
enum class TicketStatus { Active, Completed };

// Tiền nguyên, đơn vị đồng.
using Money = long long;
// Mốc thời gian chính xác tới giây; do UI nhập, không tự lấy giờ thực.
using TimePoint = std::chrono::sys_seconds;

#endif // PARKING_TYPES_H
