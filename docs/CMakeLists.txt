cmake_minimum_required(VERSION 3.16)
project(ParkingLotManagement VERSION 1.0 LANGUAGES CXX)

# ---- Chuẩn ngôn ngữ: C++20 (sys_seconds, <=>, contains, ...) ----
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Mặc định build Release nếu người dùng không chọn.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Loại build" FORCE)
endif()

# ---- Mã nguồn: main.cpp (gốc hoặc src/) + toàn bộ src/*.cpp ----
file(GLOB PARKING_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/main.cpp
    ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(parking ${PARKING_SOURCES})
target_include_directories(parking PRIVATE ${CMAKE_SOURCE_DIR}/include)

# ---- Cảnh báo: -Wall -Wextra (GCC/Clang), /W4 (MSVC); file nguồn là UTF-8 ----
if(MSVC)
    target_compile_options(parking PRIVATE /W4 /utf-8)
else()
    target_compile_options(parking PRIVATE -Wall -Wextra)
endif()

# ---- Tùy chọn: bật kiểm tra bộ nhớ khi debug (GCC/Clang) ----
option(PARKING_SANITIZE "Bật AddressSanitizer + UBSan" OFF)
if(PARKING_SANITIZE AND NOT MSVC)
    target_compile_options(parking PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(parking PRIVATE -fsanitize=address,undefined)
endif()

# ---- Chép data/ cạnh file chạy để chạy được từ thư mục build ----
# (Chương trình đọc "data/slots.txt" và "data/history.csv" theo thư mục hiện hành.)
add_custom_command(TARGET parking POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:parking>/data
    COMMENT "Chép thư mục data/")

# ---- Lệnh dùng ----
#   cmake -S . -B build
#   cmake --build build
#   cd build && ./parking            (Windows: cd build\Debug && parking.exe)
# Bật sanitizer:  cmake -S . -B build -DPARKING_SANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
