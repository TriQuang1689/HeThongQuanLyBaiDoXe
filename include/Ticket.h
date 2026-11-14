#ifndef PARKING_TICKET_H
#define PARKING_TICKET_H

#include <optional>
#include <string>
#include "Types.h"

class Ticket {
private:
    std::string ticketId;
    std::string licensePlate;
    VehicleType vehicleType;
    std::string slotId;
    TimePoint entryTime;
    std::optional<TimePoint> exitTime;
    Money hourlyRate;
    std::optional<Money> paidAmount;
    TicketStatus status{TicketStatus::Active};

public:
    // Không có constructor mặc định: một vé cần đủ thông tin lúc tạo.
    Ticket(std::string id, std::string plate, VehicleType type,
           std::string slot, TimePoint entry, Money rate);

    std::string getTicketId() const;
    std::string getLicensePlate() const;
    VehicleType getVehicleType() const;
    std::string getSlotId() const;
    TimePoint getEntryTime() const;
    std::optional<TimePoint> getExitTime() const;
    Money getHourlyRate() const;
    std::optional<Money> getPaidAmount() const;
    TicketStatus getStatus() const;

    // Làm tròn lên theo giờ, tối thiểu 1 giờ; kiểm tra giờ và tràn tiền.
    Money calculateFee(TimePoint exit) const;
    // Tính/kiểm tra xong mới cập nhật; không được đóng vé lần hai.
    void close(TimePoint exit);
};

#endif // PARKING_TICKET_H
