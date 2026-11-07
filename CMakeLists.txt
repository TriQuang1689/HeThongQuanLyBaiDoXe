# Yêu cầu phiên bản CMake tối thiểu.
cmake_minimum_required(VERSION 3.16)

# Khai báo dự án sử dụng C++.
project(ParkingLot LANGUAGES CXX)

# Thống nhất chuẩn C++20.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Các file triển khai dùng chung cho ứng dụng và kiểm thử.
# Không đưa file có hàm main() vào danh sách này.
set(PARKING_CORE_SOURCES
    # src/Vehicle.cpp
    # src/Car.cpp
    # src/Motorbike.cpp
    # src/Truck.cpp
    # src/VehicleFactory.cpp
    # src/ParkingSlot.cpp
    # src/Ticket.cpp
    # src/ParkingLot.cpp
    # src/TextParkingStorage.cpp
    # src/ConsoleUI.cpp
    # src/ParkingApp.cpp
)

# Chọn các tùy chọn cảnh báo theo trình biên dịch.
set(PARKING_WARNINGS)

if(MSVC)
    list(APPEND PARKING_WARNINGS /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    list(APPEND PARKING_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -Wnon-virtual-dtor
    )
endif()

# Dùng chung cấu hình include và cảnh báo cho các target.
function(configure_parking_target target_name)
    target_include_directories(${target_name} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )

    target_compile_options(${target_name} PRIVATE
        ${PARKING_WARNINGS}
    )

    # Đọc mã nguồn và chuỗi ký tự theo UTF-8 khi dùng MSVC.
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /utf-8)
    endif()
endfunction()

# Tạo chương trình chính.
add_executable(parking_lot
    src/main.cpp
    ${PARKING_CORE_SOURCES}
)

configure_parking_target(parking_lot)

# Bật CTest và tạo tùy chọn BUILD_TESTING.
include(CTest)

# Chỉ tạo chương trình kiểm thử khi có file test_main.cpp.
if(BUILD_TESTING AND
   EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")

    add_executable(parking_tests
        tests/test_main.cpp
        ${PARKING_CORE_SOURCES}
    )

    configure_parking_target(parking_tests)

    # Đăng ký chương trình kiểm thử với CTest.
    add_test(
        NAME parking_tests
        COMMAND parking_tests
    )
endif()
