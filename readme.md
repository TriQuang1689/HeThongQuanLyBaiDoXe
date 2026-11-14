# Hệ Thống Quản Lý Bãi Đỗ Xe (Parking Lot Management System)

Đồ án môn học **Lập trình hướng đối tượng (C++)** — Mã học phần: **12522151** (Học viện Kỹ thuật Quân sự).  
Đề tài 15: Mô phỏng và quản lý nghiệp vụ bãi đỗ xe trên giao diện console sử dụng chuẩn **Modern C++20**.

## 1. Giới thiệu tổng quan

Hệ thống quản lý bãi đỗ xe hỗ trợ quản lý danh sách chỗ đỗ (`ParkingSlot`), tiếp nhận phương tiện vào bãi (check-in), giải phóng chỗ và tính phí khi xe rời bãi (check-out), tra cứu lịch sử vé theo nhiều tiêu chí kết hợp và thống kê tình trạng bãi/doanh thu.

Các đặc trưng kỹ thuật nổi bật trong dự án:

* **Mô hình kế thừa & Đa hình:** Lớp cơ sở trừu tượng `Vehicle` với hàm hủy ảo và các phương thức thuần ảo `getType()`, `getHourlyRate()`, được kế thừa bởi 3 lớp dẫn xuất `Motorbike` (`5.000 VND/giờ`), `Car` (`20.000 VND/giờ`) và `Truck` (`40.000 VND/giờ`). Hai giao diện lưu trữ độc lập `IParkingStorage` và `ITicketStorage` được hiện thực bởi `TextParkingStorage` và `CsvTicketStorage`.
* **Quản lý tài nguyên (RAII & Rule of Zero):** Toàn bộ đối tượng cấp phát động được quản lý qua `std::unique_ptr`, tuyệt đối không sử dụng `new`/`delete` thủ công. Thứ tự khai báo thành viên trong `ParkingApp` đảm bảo `parkingLot` luôn được hủy trước `ownedSlots`, ngăn chặn triệt để lỗi con trỏ treo (dangling pointer).
* **Design Pattern & Nguyên lý SOLID:**
  * **Factory Pattern (`VehicleFactory`):** Đóng gói logic khởi tạo đa hình các đối tượng `Vehicle` theo `VehicleType`.
  * **Strategy / Repository Pattern & DIP (`IParkingStorage`, `ITicketStorage`):** Tách biệt tầng nghiệp vụ/điều phối (`ParkingApp`) khỏi cơ chế lưu trữ vật lý thông qua Dependency Injection ở hàm tạo.
  * **ISP & SRP:** Tách riêng lưu trữ cấu hình chỗ đỗ (`data/slots.txt`) và lịch sử vé hoàn tất (`data/history.csv`); tách riêng giao diện nhập/xuất (`ConsoleUI`) khỏi lõi nghiệp vụ (`ParkingLot`).
* **An toàn ngoại lệ (Strong Exception Guarantee):** Định nghĩa 4 lớp ngoại lệ kế thừa `std::runtime_error` (`InvalidDataError`, `FileAccessError`, `LotFullError`, `InvalidTicketError`). Các thao tác nhạy cảm (`checkIn`, `checkOut`, `addSlot`, `loadConfig`, `importHistory`) đều kiểm tra toàn bộ điều kiện trước khi thay đổi trạng thái hoặc có cơ chế hoàn tác (`try/catch` rollback), kết hợp ghi file nguyên tử qua file tạm `.tmp` (`AtomicFile`).
* **Thư viện chuẩn STL & C++20:** Sử dụng `std::vector`, `std::unordered_map` (container đa hình tra cứu biển số $O(1)$ với `contains`), `std::set`, `std::optional`, `<chrono>` (`std::chrono::sys_seconds`, `year_month_day`), `<charconv>` (`std::from_chars`), `<filesystem>` cùng các thuật toán `<algorithm>` và `<numeric>` (`std::find_if`, `std::count_if`, `std::copy_if`, `std::remove_if`, `std::all_of`, `std::any_of`, `std::accumulate`).

## 2. Cấu trúc thư mục

Các file header (`.h`) và cài đặt (`.cpp`) được sắp xếp theo phân tầng kiến trúc (từ kiểu dữ liệu cơ sở, mô hình phương tiện, lõi nghiệp vụ bãi đỗ, lưu trữ I/O đến giao diện & điều phối ứng dụng):

```text
ParkingLot/
├── CMakeLists.txt                  # Cấu hình build CMake (chuẩn C++20)
├── README.md                       # Tài liệu hướng dẫn build, chạy và kịch bản demo
├── main.cpp                        # Điểm vào chương trình, cấu hình UTF-8 và khởi tạo DI
├── include/                        # Toàn bộ 19 file header (.h) phân theo nhóm kiến trúc
│   │
│   │   # [1] Kiểu dữ liệu cơ bản, Ngoại lệ & Bộ lọc
│   ├── Types.h                     # Định nghĩa VehicleType, TicketStatus, Money, TimePoint
│   ├── Exceptions.h                # 4 lớp ngoại lệ nghiệp vụ và I/O tự định nghĩa
│   ├── HistoryFilter.h             # Cấu trúc tiêu chí lọc lịch sử vé (std::optional)
│   │
│   │   # [2] Phân cấp Phương tiện & Factory
│   ├── Vehicle.h                   # Lớp cơ sở trừu tượng cho mọi phương tiện
│   ├── Motorbike.h                 # Lớp xe máy (kế thừa Vehicle)
│   ├── Car.h                       # Lớp xe ô tô (kế thừa Vehicle)
│   ├── Truck.h                     # Lớp xe tải (kế thừa Vehicle)
│   ├── VehicleFactory.h            # Factory khởi tạo đối tượng Vehicle
│   │
│   │   # [3] Lõi nghiệp vụ Bãi đỗ xe
│   ├── ParkingSlot.h               # Lớp biểu diễn một vị trí đỗ xe
│   ├── Ticket.h                    # Lớp vé gửi xe và tính phí theo thời gian
│   ├── ParkingLot.h                # Lớp lõi nghiệp vụ quản lý bãi đỗ xe (Manager)
│   │
│   │   # [4] Tầng Lưu trữ & I/O (Storage)
│   ├── ParkingSlotRecord.h         # DTO biểu diễn bản ghi cấu hình chỗ đỗ
│   ├── IParkingStorage.h           # Interface lưu trữ cấu hình chỗ đỗ
│   ├── TextParkingStorage.h        # Lưu/đọc cấu hình chỗ đỗ định dạng text
│   ├── ITicketStorage.h            # Interface lưu trữ lịch sử vé
│   ├── CsvTicketStorage.h          # Lưu/đọc lịch sử vé Completed định dạng CSV
│   ├── AtomicFile.h                # Tiện ích ghi file nguyên tử qua file tạm (.tmp)
│   │
│   │   # [5] Giao diện Console & Điều phối ứng dụng
│   ├── ConsoleUI.h                 # Lớp giao diện nhập/xuất trên console
│   └── ParkingApp.h                # Lớp điều phối ứng dụng và vòng đời tài nguyên
│
├── src/                            # Toàn bộ 12 file cài đặt (.cpp) tương ứng
│   ├── Vehicle.cpp
│   ├── Motorbike.cpp
│   ├── Car.cpp
│   ├── Truck.cpp
│   ├── VehicleFactory.cpp
│   ├── ParkingSlot.cpp
│   ├── Ticket.cpp
│   ├── ParkingLot.cpp
│   ├── TextParkingStorage.cpp
│   ├── CsvTicketStorage.cpp
│   ├── AtomicFile.cpp
│   ├── ConsoleUI.cpp
│   └── ParkingApp.cpp
│
├── data/                           # Dữ liệu mẫu và trạng thái lưu trữ
│   ├── slots.txt                   # Cấu hình danh sách chỗ đỗ ban đầu
│   └── history.csv                 # Lịch sử các vé đã hoàn tất thanh toán (Completed)
└── docs/                           # Sơ đồ lớp UML và báo cáo đồ án
    └── ParkingLot_UML.puml         # File nguồn sơ đồ lớp PlantUML khớp mã nguồn
```

## 3. Yêu cầu hệ thống & Hướng dẫn Build

### 3.1. Yêu cầu môi trường

* **Trình biên dịch hỗ trợ C++20:**
  * GCC / MinGW-w64 `>= 10` (khuyến nghị GCC `>= 11` để hỗ trợ đầy đủ `<chrono>` và `<charconv>`)
  * Clang `>= 12`
  * MSVC (Visual Studio 2019 16.10+ hoặc Visual Studio 2022)
* **Công cụ build:** CMake `>= 3.16` (hoặc biên dịch trực tiếp bằng dòng lệnh `g++`).

### 3.2. Cách 1: Build bằng CMake (Khuyến nghị)

`CMakeLists.txt` đã được cấu hình sẵn cờ kiểm tra cảnh báo nghiêm ngặt (`-Wall -Wextra` trên GCC/Clang, `/W4 /utf-8` trên MSVC) và tự động sao chép thư mục `data/` sang cạnh file thực thi sau khi build.

* **Trên Windows (MinGW Makefiles):**
  ```bash
  cmake -S . -B build -G "MinGW Makefiles"
  cmake --build build
  cd build
  parking.exe
  ```

* **Trên Windows (Visual Studio / MSVC):**
  ```bash
  cmake -S . -B build
  cmake --build build --config Release
  cd build\Release
  parking.exe
  ```

* **Trên Linux / macOS:**
  ```bash
  cmake -S . -B build
  cmake --build build
  cd build
  ./parking
  ```

* **Tùy chọn kiểm tra bộ nhớ với AddressSanitizer & UBSan (GCC/Clang trên Linux/macOS):**
  ```bash
  cmake -S . -B build -DPARKING_SANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
  cmake --build build
  cd build && ./parking
  ```

### 3.3. Cách 2: Biên dịch trực tiếp bằng `g++` (Không cần CMake)

Chạy lệnh sau tại thư mục gốc của dự án (nơi chứa thư mục `data/`):

```bash
g++ -std=c++20 -Wall -Wextra -Iinclude main.cpp src/*.cpp -o parking
./parking
```

## 4. Định dạng tệp dữ liệu (`data/`)

### 4.1. Cấu hình chỗ đỗ (`data/slots.txt`)

* Mỗi dòng gồm 3 cột cách nhau bởi khoảng trắng: `<slotId> <Motorbike|Car|Truck> <0|1>` (`1` là đang bật, `0` là tạm tắt).
* Các dòng trống hoặc bắt đầu bằng ký tự `#` được bỏ qua.
* Dữ liệu mẫu mặc định:
  ```text
  # slotId allowedType enabled
  M01 Motorbike 1
  M02 Motorbike 1
  C01 Car 1
  C02 Car 1
  T01 Truck 1
  ```

### 4.2. Lịch sử vé đã thanh toán (`data/history.csv`)

* Chỉ lưu các vé có trạng thái `Completed` khi chọn **Lưu và thoát** (các xe đang đỗ trong phiên `Active` chỉ tồn tại trong bộ nhớ phiên chạy).
* Nếu file chưa tồn tại ở lần chạy đầu tiên, hệ thống tự động khởi tạo danh sách lịch sử rỗng và tạo file mới khi lưu.
* Định dạng 7 cột cố định (thời gian lưu bằng số giây từ mốc Epoch UTC; loại xe: `0 = Motorbike`, `1 = Car`, `2 = Truck`):
  ```csv
  ticketId,plate,vehicleType,slotId,entrySec,exitSec,hourlyRate
  ```

## 5. Kịch bản Demo bảo vệ (8–12 phút)

Dưới đây là trình tự các kịch bản vận hành cốt lõi giúp kiểm tra toàn diện tính năng OOP, đa hình, Design Pattern, STL và xử lý ngoại lệ:

### 5.1. Kịch bản 1: Quản lý chỗ đỗ & Kiểm tra cấu hình nạp từ file

1. Khởi chạy chương trình, chọn **`1. Quản lý chỗ đỗ`** -> **`1. Danh sách`** để kiểm tra 5 chỗ đỗ nạp từ `data/slots.txt` (`M01`, `M02`, `C01`, `C02`, `T01`).
2. Chọn **`2. Thêm`** -> nhập mã chỗ `C03`, loại xe `2` (Ô tô) -> kiểm tra lại danh sách.
3. **Kiểm tra ngoại lệ dữ liệu (`InvalidDataError`):** Thử thêm lại mã chỗ `C01` (báo lỗi trùng mã chỗ) hoặc nhập mã chỗ có khoảng trắng/dấu phẩy như `C 04` (báo lỗi định dạng mã chỗ). Chọn **`0. Quay lại`**.

### 5.2. Kịch bản 2: Tiếp nhận xe vào bãi (Check-in) & Xử lý ngoại lệ hết chỗ / trùng biển số

1. Chọn **`2. Xe vào bãi (check-in)`**:
   * Nhập loại xe: `2` (Ô tô)
   * Biển số: `30A-123.45`
   * Chủ xe: `Nguyen Van A`
   * Giờ vào: `2026-11-14 08:00:00`
   * **Kết quả:** Hệ thống dùng `VehicleFactory` tạo đối tượng `Car`, tự động cấp chỗ trống đầu tiên phù hợp (`C01`) và phát hành vé `T000001` với đơn giá `20.000 VND/giờ`.
2. Tiếp nhận thêm 1 xe tải (`3`, biển số `29C-888.88`, chủ xe `Tran Van B`, giờ vào `2026-11-14 08:15:00`) vào chỗ `T01` -> nhận vé `T000002` (`40.000 VND/giờ`).
3. **Kiểm tra ngoại lệ trùng xe (`InvalidDataError`):** Chọn **`2. Xe vào bãi`**, nhập lại biển số `30A-123.45` -> hệ thống từ chối ngay vì xe đang ở trong bãi.
4. **Kiểm tra ngoại lệ hết chỗ (`LotFullError`):** Chọn **`2. Xe vào bãi`**, nhập loại xe `3` (Xe tải, hiện chỉ có 1 chỗ `T01` đã có xe `29C-888.88`), biển số `29C-999.99`, chủ xe `Le Van C`, giờ vào `2026-11-14 08:30:00` -> hệ thống ném `LotFullError` và giữ nguyên trạng thái bãi.

### 5.3. Kịch bản 3: Đa hình thực sự & Thống kê bãi xe

1. Chọn **`5. Thống kê`**:
   * Quan sát số lượng xe đang gửi và chỗ trống theo từng loại (`countActiveVehicles` và `countAvailableSlots` dùng `std::count_if`).
   * Tại mục **Tra cứu xe theo biển số**, nhập `30A-123.45`: hệ thống tìm `const Vehicle*` trong container đa hình `activeVehicles` và truyền vào `ConsoleUI::showVehicle(const Vehicle&)` để gọi đa hình `getType()` và `getHourlyRate()`.
   * Bấm `n` ở mục xem doanh thu để quay lại menu chính.

### 5.4. Kịch bản 4: Ràng buộc an toàn trên chỗ đang có xe & Xe ra bãi (Check-out)

1. Chọn **`1. Quản lý chỗ đỗ`** -> thử **Xóa (`3`)**, **Đổi loại (`4`)** hoặc **Tắt (`5`)** chỗ `C01` (đang có xe `30A-123.45`) -> hệ thống chặn thao tác và báo `InvalidDataError`. Quay lại menu chính (`0`).
2. **Kiểm tra ngoại lệ giờ ra không hợp lệ (`InvalidDataError` & Strong Guarantee):**
   * Chọn **`3. Xe ra bãi (check-out)`**, nhập mã vé `T000001`, giờ ra `2026-11-14 07:30:00` (trước giờ vào `08:00:00`) -> hệ thống báo lỗi, vé `T000001` vẫn ở trạng thái `Đang gửi` và xe vẫn nằm ở chỗ `C01`.
3. **Check-out hợp lệ (tính phí làm tròn lên theo giờ):**
   * Chọn **`3. Xe ra bãi (check-out)`**, nhập mã vé `T000001`, giờ ra `2026-11-14 10:15:00` (2 giờ 15 phút -> làm tròn thành 3 giờ).
   * **Kết quả:** Hệ thống thông báo phí gửi xe `60.000 VND`, đóng vé sang trạng thái `Đã thanh toán`, giải phóng chỗ `C01` và xóa xe khỏi `activeVehicles`.
4. **Kiểm tra ngoại lệ đóng vé hai lần (`InvalidTicketError`):** Thử check-out lại mã vé `T000001` -> hệ thống báo lỗi vé đã được thanh toán.

### 5.5. Kịch bản 5: Lọc lịch sử vé (STL) & Lưu trữ nguyên tử khi thoát

1. Chọn **`4. Lịch sử vé`**:
   * Nhấn `Enter` qua tất cả các tiêu chí để xem toàn bộ vé (`T000001` đã thanh toán, `T000002` đang gửi).
   * Chạy lại **`4. Lịch sử vé`**, lọc theo trạng thái `2` (Đã thanh toán) hoặc khoảng giờ vào từ `2026-11-14 08:00:00` đến `2026-11-14 08:10:00` để kiểm tra thuật toán `std::copy_if` với `HistoryFilter`.
2. Chọn **`5. Thống kê`** -> xác nhận `y` xem doanh thu từ `2026-11-14 08:00:00` đến `2026-11-14 12:00:00` -> kết quả `60.000 VND` (tính bằng `std::accumulate`).
3. Chọn **`0. Lưu và thoát`** -> nhập `y`:
   * Cấu hình chỗ đỗ (bao gồm chỗ `C03` mới thêm) được ghi an toàn vào `data/slots.txt`.
   * Vé đã hoàn tất `T000001` được ghi vào `data/history.csv`. Khi khởi động lại chương trình ở lần chạy tiếp theo, vé `T000001` được nạp lại đầy đủ và vé mới sẽ tự động bắt đầu từ `T000002`.

## 6. Bảng đối chiếu tiêu chí kỹ thuật của học phần

| Tiêu chí đánh giá | Hiện thực cụ thể trong dự án |
| :--- | :--- |
| **Cây kế thừa & Đa hình** | `Vehicle` (abstract, virtual destructor) -> `Motorbike`, `Car`, `Truck`; `IParkingStorage` -> `TextParkingStorage`; `ITicketStorage` -> `CsvTicketStorage`; `std::runtime_error` -> 4 lớp ngoại lệ. Đa hình động qua `activeVehicles` và `ConsoleUI::showVehicle(const Vehicle&)`. |
| **Đóng gói & Invariant** | Tất cả thuộc tính dữ liệu đều `private`. Ràng buộc được kiểm tra ngay tại hàm tạo và phương thức nghiệp vụ (`Vehicle`, `ParkingSlot`, `Ticket`, `ParkingLot`). |
| **Modern C++ & RAII** | Chuẩn C++20, quản lý sở hữu bằng `std::unique_ptr`, xóa copy/move ở `ParkingApp` và `ParkingLot`, dùng `std::ifstream`/`std::ofstream` RAII và ghi file nguyên tử qua `AtomicFile`. |
| **Ngoại lệ & An toàn trạng thái** | 4 lớp ngoại lệ trong `Exceptions.h`; ném theo giá trị, bắt theo `const&`; đảm bảo Strong Exception Guarantee tại `checkIn`, `checkOut`, `addSlot`, `loadConfig`, `importHistory`. |
| **STL & Thuật toán** | Kết hợp `std::vector`, `std::unordered_map`, `std::set`, `std::array`, `std::optional` cùng `std::find_if`, `std::count_if`, `std::copy_if`, `std::remove_if`, `std::all_of`, `std::any_of`, `std::accumulate` và biểu thức lambda. |
| **Design Pattern & SOLID** | **Factory Pattern** (`VehicleFactory`), **Strategy/Repository Pattern** (`IParkingStorage`, `ITicketStorage`); tuân thủ đầy đủ 5 nguyên lý **SRP, OCP, LSP, ISP, DIP**. |
