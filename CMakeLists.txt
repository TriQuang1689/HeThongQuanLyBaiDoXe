# đây là file hướng dẫn cmake cách để build dự án

cmake_minimum_required( VERSION 3.16 ) # chinh dinh dang chuan cua cmake
project (ParkingLot CXX)

set(CMAKE_CXX_STANDARD 20) # yeu cau trinh bien dich ho tro c++ 20
set(CMAKE_CXX_STANDARD_REQUIRED ON) # nt
set(CMAKE_CXX_EXTENSIONS OFF) # dung che do chuan, tắt phần mở rộng riêng của trình biên dịch

# khai báo danh sách file .cpp dùng chung cho chương trình và kiểm thử
set(PARKING_CORE_SOURCES 
    # src/Vehicle.cpp
    # src/Car.cpp
    # src/Motorbike.cpp
    # src/VehicleFactory.cpp
    # src/ParkingSlot.cpp
    # src/Ticket.cpp
    # src/MemberCard.cpp
    # src/BlacklistEntry.cpp    
    # src/ParkingLot.cpp
    # src/TextParkingStorage.cpp
)

# Tạo chương trình chính từ src/main.cpp và các file dùng chung.
add_executable(parking_lot 
    src/main.cpp
    ${PARKING_CORE_SOURCES}
    # src/ParkingApp.cpp
    # src/ConsoleUI.cpp
)
# Cho phép dùng #include "Vehicle.hpp" khi file nằm trong include/.
target_include_directories(parking_lot PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

# chọn trình duyệt tương thích cho từng thành viên
if(MSVC)
    set(PARKING_WARNINGS /W4)
elseif ( CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$" ) # GCC và Clang dùng các cờ dạng -W.
        set(PARKING_WARNINGS -Wall -Wextra -Wpedantic)
endif()

target_compile_options(parking_lot PRIVATE ${PARKING_WARNINGS})

# Bật hỗ trợ CTest và tạo tùy chọn BUILD_TESTING.
include(CTest)

# Chỉ tạo chương trình kiểm thử khi đã có file test_main.cpp
# và tùy chọn BUILD_TESTING đang bật.
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")
    # Chương trình kiểm thử có hàm main() riêng trong tests/test_main.cpp.
    add_executable(parking_tests
        tests/test_main.cpp
        ${PARKING_CORE_SOURCES}
    )

    # Cho phép các file kiểm thử tìm header trong include/.
    target_include_directories(parking_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )

    # Dùng cùng bộ cảnh báo với chương trình chính.
    target_compile_options(parking_tests PRIVATE ${PARKING_WARNINGS})

    # Đăng ký parking_tests để lệnh ctest có thể chạy nó.
    add_test(NAME parking_tests COMMAND parking_tests)
endif()
