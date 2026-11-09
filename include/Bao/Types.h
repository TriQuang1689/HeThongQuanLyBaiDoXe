// chi la file khai bao cac bien trang thai cua cac class, khong can viet .cpp
// dinh nghia kieu du lieu dung chung
#ifndef TYPES_H // chong khai bao lap
#define TYPES_H

#include <chrono> 

enum class VehicleType{
    Motorbike,
    Car,
    Truck
};
// trang thai ve 
enum class TicketStatus {
    Active, 
    Completed
};
// cach sap xep lich su 
enum class HistorySort {
    EntryTimeDescending,
    PaidAmountDescending
};
// kieu luu tien, don vi dong
using Money = long  long; 

// kieu bieu dien moc thoi gian voi do chinh xac sec
// khong tu hien thi or dinh dang thoi gian
using TimePoint = std::chrono::sys_seconds; 
#endif
