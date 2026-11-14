# Quy ước viết code – Đồ án Quản lý bãi đỗ xe (C++20)

> Mục tiêu: code của 4 người đọc như **một người** viết. Không chắc thì làm theo file này.

## 1. Cấu trúc thư mục

```
project/
├── include/   ← chỉ file .h (mỗi lớp 1 file, tên = tên lớp)
├── src/       ← file .cpp tương ứng
├── data/      ← dữ liệu mẫu (slots.txt, history.csv)
├── docs/      ← UML, báo cáo, file này
├── main.cpp
└── CMakeLists.txt
```

## 2. Kiến trúc phân tầng – ai được gọi ai

```
ConsoleUI  ←  ParkingApp  →  ParkingLot  →  ParkingSlot / Vehicle / Ticket
(nhập/xuất)   (điều phối)    (nghiệp vụ)       (đối tượng)
                  ↓
        IParkingStorage / ITicketStorage  (đọc/ghi file)
```

| Tầng | Được làm | **Không** được làm |
|---|---|---|
| `ConsoleUI` | `cin`/`cout`, kiểm tra định dạng nhập | Chứa nghiệp vụ, đọc/ghi file |
| `ParkingApp` | Gọi UI + Lot + Storage, bắt exception | Tính phí, duyệt danh sách chỗ |
| `ParkingLot` | Nghiệp vụ vào/ra, thống kê | `cout`/`cin`, đọc/ghi file |
| `*Storage` | Đọc/ghi file | Nghiệp vụ, `cout` |

## 3. Đặt tên

| Loại | Quy tắc | Ví dụ |
|---|---|---|
| Lớp, struct, enum | `PascalCase` | `ParkingLot`, `VehicleType` |
| Interface | Tiền tố `I` | `IParkingStorage` |
| Hàm, biến | `camelCase` | `checkIn`, `licensePlate` |
| Getter / bool | `getX()` / `isX()`, `canX()` | `getSlotId()`, `isAvailable()` |
| Hằng | `kPascalCase` | `kHourlyRate` |
| Giá trị enum | `PascalCase` | `VehicleType::Car` |
| File | Trùng tên lớp | `ParkingSlot.h` / `.cpp` |
| Include guard | `PARKING_<TÊN>_H` | `PARKING_TICKET_H` |

Tên phải đọc là hiểu: ✅ `countAvailableSlots` ❌ `cnt`, `tmp`, `data2`.

## 4. Định dạng

- Thụt lề **4 dấu cách** (không dùng Tab), dòng tối đa **100 ký tự**.
- Dấu `{` cùng dòng với khai báo. Luôn có `{}` kể cả `if` một dòng.
- File lưu **UTF-8**, xuống dòng LF.
- Thứ tự `#include`: header của chính nó → thư viện chuẩn → header dự án.
- Không `using namespace std;`. Trong header tuyệt đối không có `using namespace`.

```cpp
✅ if (slot == nullptr) {
       throw LotFullError("Bãi đã hết chỗ");
   }
❌ if(slot==nullptr) throw LotFullError("Bãi đã hết chỗ");
```

## 5. Quy tắc OOP và C++ (bị hỏi khi bảo vệ)

| Quy tắc | Vì sao |
|---|---|
| Lớp cơ sở đa hình có `virtual ~X() = default;` | Tránh rò rỉ khi `delete` qua con trỏ cơ sở |
| Hàm ghi đè luôn có `override` | Compiler bắt lỗi sai chữ ký |
| Dữ liệu `private`; sửa qua phương thức có kiểm tra | Bảo vệ invariant |
| Hàm không đổi trạng thái → `const` | Rõ ý định, gọi được trên đối tượng `const` |
| Tham số lớn truyền `const T&` | Tránh copy |
| **Không** `new`/`delete` thủ công | Dùng `std::make_unique` (RAII) |
| Phải chọn: `unique_ptr` = **sở hữu**, `T*`/`T&` = **chỉ tham chiếu** | Ownership rõ ràng |
| Dùng `nullptr`, `enum class`, `{}` khởi tạo | Modern C++ |

## 6. Ngoại lệ

- Dùng lớp của dự án: `InvalidDataError`, `FileAccessError`, `LotFullError`, `InvalidTicketError`.
- **Ném theo giá trị, bắt theo `const&`**: `catch (const std::exception& e)`.
- Chỉ bắt ở `ParkingApp::run()` và `main()`; tầng dưới chỉ ném.
- Không dùng exception cho luồng bình thường (ví dụ "không tìm thấy" → trả `nullptr`).
- **Kiểm tra xong rồi mới thay đổi** trạng thái. Nếu đã đổi tạm mà lỗi → hoàn tác.

```cpp
✅ const Money fee = ticket.calculateFee(exit);  // có thể ném, chưa đổi gì
   ticket.close(exit);                           // chỉ chạm trạng thái sau đó
❌ ticket.close(exit);                            // đổi trước...
   validate(exit);                               // ...rồi mới kiểm tra
```

## 7. STL

- Ưu tiên `<algorithm>` thay cho vòng lặp tự viết: `find_if`, `count_if`, `copy_if`, `accumulate`.
- Lambda ngắn (≤ 5 dòng); dài hơn thì tách thành hàm trong `namespace {}`.
- Chọn container có lý do: `vector` (giữ thứ tự), `unordered_map` (tra theo khóa), `set` (chống trùng).

## 8. Chất lượng

- Một hàm làm **một việc**, dài ≤ ~30 dòng. Lặp code 2 lần trở lên → tách hàm.
- Không biến toàn cục. Không "số ma thuật": đặt `constexpr` có tên.
- Mỗi lớp một trách nhiệm; lớp phình to → tách.
- Comment tiếng Việt, giải thích **vì sao**, không lặp lại code làm gì.
  Trong `.h`, ghi rõ invariant và ngoại lệ có thể ném.
- Build phải **không có cảnh báo** với `-Wall -Wextra`.

## 9. Làm việc với Git

| Việc | Quy tắc |
|---|---|
| Nhánh | `feature/<tên-việc>`, không commit thẳng `main` |
| Commit | Tài khoản cá nhân, mẫu: `feat: thêm importHistory` / `fix: ...` / `docs: ...` |
| Kích thước | Commit nhỏ, một ý; build được trước khi commit |
| Merge | Có ít nhất 1 người xem lại; build sạch |
| Không commit | `build/`, file `.exe`/binary, `*.tmp`, `data/history.csv` đang chạy thử |

## 10. Checklist trước khi tạo Pull Request

- [ ] Build sạch: `cmake -S . -B build && cmake --build build`
- [ ] Không còn `new`/`delete`, không `using namespace` trong header
- [ ] Hàm mới có `const`/`override`/`noexcept` đúng chỗ
- [ ] Đã thêm exception cho trường hợp lỗi, kiểm tra trước khi đổi trạng thái
- [ ] Sửa lớp/quan hệ → **đã cập nhật `docs/ParkingLot_UML.puml`**
- [ ] Chạy thử: luồng đúng, dữ liệu biên, trường hợp lỗi
- [ ] Hiểu và giải thích được từng dòng mình viết (kể cả phần AI gợi ý — phải ghi vào mục khai báo AI)
