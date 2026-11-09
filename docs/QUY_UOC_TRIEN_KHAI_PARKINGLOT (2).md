# QUY ƯỚC NGHIỆP VỤ VÀ TRIỂN KHAI CHƯƠNG TRÌNH QUẢN LÝ BÃI ĐỖ XE

**Ngôn ngữ:** C++20  
**Giao diện:** Console  
**Hệ thống build:** CMake  
**Phạm vi áp dụng:** Header, phần triển khai `.cpp`, sơ đồ UML và kiểm thử.

Tài liệu này là cơ sở chung để các thành viên triển khai và tích hợp chương trình. Các thay đổi ảnh hưởng đến giao diện dùng chung, nghiệp vụ hoặc định dạng lưu trữ phải được nhóm trưởng thống nhất trước khi thực hiện.

## Hướng dẫn nhanh: file nào cần triển khai `.cpp`?

Theo thiết kế hiện tại, **5 file không cần `.cpp` riêng**:

| File | Lý do |
|---|---|
| `Types.h` | Chỉ định nghĩa `enum class` và bí danh kiểu bằng `using`. |
| `HistoryFilter.h` | Chỉ chứa `struct` gồm các điều kiện lọc. |
| `ParkingSnapshot.h` | Chỉ chứa các struct dữ liệu: `ParkingSnapshot`, `VehicleRecord`, `ParkingSlotRecord`. |
| `IParkingStorage.h` | Hai hàm thuần ảo được triển khai trong lớp dẫn xuất; destructor đã có `= default`. |
| `Exceptions.h` | Constructor của `FileAccessError`, `InvalidDataError` đã được định nghĩa ngay trong class. |

Các file còn lại cần `.cpp` để triển khai những hàm đã khai báo:

```text
Vehicle.cpp
Car.cpp
Motorbike.cpp
Truck.cpp
VehicleFactory.cpp
ParkingSlot.cpp
Ticket.cpp
ParkingLot.cpp
ConsoleUI.cpp
ParkingApp.cpp
TextParkingStorage.cpp
```

Ngoài ra, có **`main.cpp`** làm điểm bắt đầu chương trình; không cần `main.h`.

**Nguyên tắc:** không phải mỗi `.h` bắt buộc có một `.cpp`; chỉ cần `.cpp` khi có phần định nghĩa hàm được tách khỏi header.

---

## 1. Phạm vi chức năng

Chương trình thực hiện:

1. Quản lý chỗ đỗ: thêm, tìm kiếm, đổi loại, bật/tắt và xóa.
2. Tiếp nhận xe vào bãi, tự tìm chỗ phù hợp.
3. Xem trước phí và cho xe ra.
4. Tra cứu, lọc và sắp xếp lịch sử.
5. Thống kê xe đang gửi, chỗ khả dụng, lượt vào/ra và doanh thu.
6. Lưu và khôi phục dữ liệu từ file.

Không triển khai thẻ thành viên, danh sách đen, camera, đặt chỗ, thanh toán trực tuyến, vé tháng hoặc đăng nhập phân quyền.

## 2. Quy định về tổ chức code

### 2.1. Quy định chung

| Nội dung | Quy định |
|---|---|
| Chuẩn ngôn ngữ | C++20 |
| Tên header | Thống nhất đuôi `.h` theo các file mới nhất của nhóm |
| Tên file triển khai | Trùng tên class, ví dụ `Ticket.h` và `Ticket.cpp` |
| Include | `.cpp` include header của chính nó trước |
| Khai báo và định nghĩa | Khớp tên hàm, tham số, kiểu trả về, `const`, `static`, `override` |
| Namespace | Viết rõ `std::`; không dùng `using namespace std;` trong header |
| Con trỏ rỗng | Dùng `nullptr` |
| Định nghĩa hàm | Mỗi hàm có một định nghĩa thật; không include `.cpp` |
| Trạng thái dùng chung | Không tự thêm biến toàn cục |
| Phụ thuộc ngoài | Không tự thêm thư viện ngoài khi chưa được thống nhất |

Các file sau hiện không cần `.cpp` riêng:

- `Types.h`
- `HistoryFilter.h`
- `ParkingSnapshot.h`
- `IParkingStorage.h`
- `Exceptions.h`

### 2.2. Những việc cần thông qua nhóm trưởng

| Nội dung thay đổi | Yêu cầu |
|---|---|
| Header dùng chung | Thông qua trước khi đổi tên hàm, tham số, kiểu trả về hoặc thêm/xóa phương thức |
| Quy tắc nghiệp vụ | Thông qua khi đổi phí, làm tròn, điều kiện nhận xe hoặc thống kê |
| Quyền sở hữu | Thông qua khi đổi nơi quản lý vòng đời đối tượng hoặc loại con trỏ |
| Định dạng file | Thông qua khi đổi trường dữ liệu, thứ tự, phiên bản hoặc cách mã hóa |
| Phạm vi chức năng | Không tự thêm hoặc bỏ chức năng |
| File của thành viên khác | Trao đổi với người phụ trách và nhóm trưởng |
| CMake, thư viện ngoài | Thông qua nếu ảnh hưởng cách build của cả nhóm |
| Gộp vào `main` | Có review và kết quả kiểm tra phù hợp |

Thành viên được tự quyết cách tổ chức thuật toán, tên biến cục bộ và hàm hỗ trợ nội bộ trong `.cpp`, miễn giữ đúng giao diện và nghiệp vụ.

## 3. Trách nhiệm các lớp

| Thành phần | Trách nhiệm chính |
|---|---|
| `Vehicle` | Thông tin chung của xe, giao diện đa hình |
| `Car`, `Motorbike`, `Truck` | Loại xe và đơn giá tương ứng |
| `VehicleFactory` | Tạo đúng lớp xe từ `VehicleType` |
| `ParkingSlot` | Trạng thái một chỗ và tham chiếu xe đang đỗ |
| `Ticket` | Thông tin một lượt gửi, tính phí, đóng và khôi phục vé |
| `ParkingLot` | Quản lý xe/vé, tham chiếu chỗ, nghiệp vụ và thống kê |
| `ConsoleUI` | Nhập, kiểm tra định dạng, hiển thị dữ liệu |
| `ParkingApp` | Điều phối ứng dụng, sở hữu chỗ, lưu/tải và xử lý lỗi ở mức ứng dụng |
| `IParkingStorage` | Giao diện đọc/ghi snapshot |
| `TextParkingStorage` | Chuyển đổi giữa file văn bản và snapshot |
| `ParkingSnapshot` | Chứa bản sao dữ liệu để lưu và khôi phục |

**Nguyên tắc phân tách:**

- Các lớp nghiệp vụ không trực tiếp dùng `cin`, `cout`.
- `ConsoleUI` không tự tính phí hoặc thay đổi danh sách xe/vé.
- `Ticket` không tự mở file.
- `TextParkingStorage` không điều khiển menu hoặc check-in/check-out.
- Không viết lại cùng một công thức tính phí tại nhiều lớp.

## 4. Kiểu dữ liệu và chuẩn hóa đầu vào

### 4.1. Kiểu dữ liệu chung

Khai báo trong `Types.h`:

```cpp
using Money = long long;
using TimePoint = std::chrono::sys_seconds;
```

Các kiểu liệt kê:

| Kiểu | Giá trị hợp lệ |
|---|---|
| `VehicleType` | `Motorbike`, `Car`, `Truck` |
| `TicketStatus` | `Active`, `Completed` |
| `HistorySort` | `EntryTimeDescending`, `PaidAmountDescending` |

Không chấp nhận giá trị enum ngoài danh sách trên.

### 4.2. Quy tắc dữ liệu

| Dữ liệu | Quy định |
|---|---|
| Biển số | Bỏ khoảng trắng, dấu `-`, dấu `.`, chuyển chữ cái thành chữ hoa |
| Biển số sau chuẩn hóa | Không rỗng, chỉ gồm `A–Z` và `0–9` |
| Tên chủ xe | Bỏ khoảng trắng đầu/cuối, không rỗng; giữ nội dung bên trong |
| Mã chỗ | Bỏ khoảng trắng đầu/cuối, chuyển chữ hoa, không rỗng |
| Mã vé | Hệ thống sinh theo dạng `T1`, `T2`, `T3`… |
| Tiền | Số nguyên, đơn vị đồng |
| Giá trị chưa có | Dùng `std::nullopt` đối với các trường `optional` |

Nhóm dùng **một cách chuẩn hóa biển số chung** cho check-in, tìm kiếm và đọc dữ liệu. Vị trí hàm hỗ trợ phải được nhóm trưởng chốt, tránh mỗi thành viên tự viết một phiên bản.

Dữ liệu từ UI và file đều phải được kiểm tra. Kiểm tra tại UI không thay thế kiểm tra điều kiện hợp lệ trong nghiệp vụ.

## 5. Quy tắc thời gian

| Nội dung | Quy định |
|---|---|
| Độ chính xác | Giây |
| Lưu file | Số giây kể từ Unix epoch |
| Nhập và hiển thị | UTC+7 |
| Định dạng nhập | `YYYY-MM-DD HH:MM:SS` |
| Check-in/check-out thông thường | `ParkingApp` lấy giờ hiện tại và truyền vào nghiệp vụ |
| Kiểm thử | Truyền thời điểm cố định |
| Khoảng truy vấn | `[from, to)` |
| Hai mốc truy vấn cùng được cung cấp | Yêu cầu `from < to` |

Không tự lấy giờ hiện tại bên trong `Ticket::calculateFee()`. Hàm phải tính đúng theo tham số được truyền.

Ngày không tồn tại, giờ sai định dạng hoặc mốc thời gian ngoài khả năng hỗ trợ phải bị từ chối; không tự điều chỉnh thành ngày giờ khác.

## 6. Quy tắc tính phí

### 6.1. Bảng phí

| Loại xe | Đơn giá |
|---|---:|
| `Motorbike` | 5.000 đồng/giờ |
| `Car` | 15.000 đồng/giờ |
| `Truck` | 25.000 đồng/giờ |

### 6.2. Công thức và điều kiện

```text
Số giờ tính phí = max(1, sốGiây / 3600 + (sốGiây % 3600 != 0))
Tiền gửi = Số giờ tính phí × Đơn giá trên vé
```

- Giờ ra phải lớn hơn hoặc bằng giờ vào.
- Làm tròn lên theo giờ, tối thiểu một giờ.
- Gửi qua đêm tính liên tục, không chia lại theo ngày.
- Dùng đơn giá được lưu trên vé khi xe vào.
- Không dùng số thực để tính số giờ.
- Kiểm tra tràn số trong tính thời gian, nhân tiền và cộng doanh thu.

| Thời gian gửi ô tô | Phí |
|---|---:|
| 0 giây | 15.000 đồng |
| 10 phút | 15.000 đồng |
| Đúng 60 phút | 15.000 đồng |
| 60 phút 1 giây | 30.000 đồng |
| 2 giờ 30 phút | 45.000 đồng |
| Giờ ra trước giờ vào | Báo lỗi |

`previewFee()` và `checkOut()` dùng **cùng một thời điểm ra đã chọn** trong một thao tác xác nhận, tránh chênh lệch tiền khi vượt qua ranh giới giờ.

## 7. Quản lý chỗ đỗ

### 7.1. Quy tắc nghiệp vụ

- Một chỗ chỉ nhận loại xe đã cấu hình.
- Một chỗ chứa tối đa một xe.
- Chỗ khả dụng khi đang bật và không có xe.
- Chọn chỗ phù hợp đầu tiên theo thứ tự đăng ký.
- Chỉ đổi loại, tắt hoặc xóa chỗ khi không có xe.
- Không tái sử dụng mã chỗ đã xóa.
- `usedSlotIds` giữ các mã đã từng được sử dụng.

### 7.2. Yêu cầu đối với phương thức

| Hàm | Xử lý đúng | Sai sót cần tránh |
|---|---|---|
| Constructor | Khởi tạo mã, loại, `enabled = true`, `currentVehicle = nullptr` | Trạng thái hoặc con trỏ chưa khởi tạo |
| `isAvailable()` | Kiểm tra bật và trống | Chỉ kiểm tra không có xe |
| `canAccept()` | Kiểm tra khả dụng và đúng loại | Cho xe sai loại vào |
| `assignVehicle()` | Kiểm tra trước khi gán | Ghi đè xe đang đỗ |
| `releaseVehicle()` | Đặt con trỏ về `nullptr`; chỗ trống thì không làm gì | `delete` xe |
| `setEnabled(false)` | Từ chối nếu có xe | Làm chỗ đang chứa xe trở thành chỗ bị tắt |
| `changeAllowedType()` | Chỉ đổi khi trống và loại hợp lệ | Đổi loại khi xe vẫn đang đỗ |

## 8. Vé và lịch sử gửi xe

### 8.1. Trạng thái hợp lệ

| Trạng thái | `exitTime` | `paidAmount` |
|---|---|---|
| `Active` | Không có | Không có |
| `Completed` | Có | Có, không âm |

Vé phải có mã vé, biển số, loại xe, mã chỗ, giờ vào và đơn giá hợp lệ. Không tạo vé trống.

Vé hoàn tất không được sửa hoặc xóa bằng menu. Lịch sử hiện không yêu cầu tên chủ xe.

### 8.2. Hợp đồng phương thức

| Hàm | Quy định |
|---|---|
| Constructor | Tạo vé mới `Active`, chưa có giờ ra và tiền thu |
| `calculateFee(exitTime)` | Tính theo giờ được truyền, không thay đổi vé |
| `close(exitTime)` | Chỉ áp dụng cho `Active`; tính phí thành công rồi cập nhật giờ ra, tiền và trạng thái |
| `restore(...)` | Kiểm tra và khôi phục đúng dữ liệu đã lưu |
| Getter | Chỉ trả dữ liệu, không tự sửa trạng thái |

Không đóng vé lần thứ hai.

`ParkingLot::previewFee()` xử lý:

- Vé đang gửi: gọi `calculateFee()`.
- Vé hoàn tất: trả `paidAmount` đã lưu.
- Không tìm thấy vé: báo lỗi.

`restore()` không gọi lại quy trình check-out, không lấy giờ hiện tại và không tính lại tiền theo giá hiện hành. Nếu kiểm tra đối chiếu tiền đã thu với công thức, phải dựa trên phiên bản dữ liệu được hỗ trợ; không tự sửa số tiền.

### 8.3. Nạp chồng toán tử

Bổ sung vào `Ticket.h`:

```cpp
#include <iosfwd>
```

Khai báo trong class:

```cpp
friend std::ostream& operator<<(
    std::ostream& os,
    const Ticket& ticket
);
```

Yêu cầu triển khai:

- Xuất vào `os`, không cố định vào `std::cout`.
- Trả lại `os` để hỗ trợ nối nhiều phép xuất.
- Không thay đổi vé.
- Định dạng hiển thị không mặc nhiên được coi là định dạng lưu file.

Chữ ký này cần được nhóm trưởng chốt và cập nhật UML trước khi sử dụng.

## 9. Check-in và check-out

### 9.1. Điều kiện nhất quán

Sau mỗi thao tác thành công:

1. Một biển số có tối đa một xe đang gửi.
2. Mỗi xe đang gửi có đúng một vé `Active` và một chỗ.
3. Một chỗ chứa tối đa một xe.
4. Vé hoàn tất không giữ chỗ.
5. Mã vé không trùng.

### 9.2. Check-in

| Bước | Nội dung |
|---|---|
| 1 | Chuẩn hóa và kiểm tra thông tin |
| 2 | Kiểm tra xe chưa có trong bãi |
| 3 | Tìm chỗ phù hợp |
| 4 | Chuẩn bị xe, mã vé và vé |
| 5 | Cập nhật danh sách và liên kết |
| 6 | Trả mã vé khi hoàn tất |

Nếu thất bại, không để lại xe không có vé hoặc chỗ bị chiếm dở dang. Phải hoàn tác các thay đổi đã thực hiện.

Xe đã ra được check-in lại và nhận vé mới. Không hỗ trợ sửa biển số hoặc loại xe của xe đang gửi.

### 9.3. Check-out

| Bước | Nội dung |
|---|---|
| 1 | Tìm vé, kiểm tra `Active` |
| 2 | Xác định xe và chỗ tương ứng |
| 3 | Kiểm tra giờ ra và tính phí |
| 4 | Đóng vé và giải phóng liên kết chỗ |
| 5 | Xóa xe khỏi danh sách đang gửi |
| 6 | Giữ vé trong lịch sử và trả tiền thu |

Kiểm tra các điều kiện có thể gây lỗi trước khi thay đổi dữ liệu. Không hủy xe khi chỗ vẫn còn giữ con trỏ tới xe đó.

## 10. Quyền sở hữu và vòng đời đối tượng

| Đối tượng | Chủ sở hữu |
|---|---|
| Chỗ đỗ | `ParkingApp::ownedSlots` |
| Bãi | `ParkingApp::parkingLot` |
| Xe đang gửi | `ParkingLot::activeVehicles` |
| Vé nghiệp vụ | `ParkingLot::tickets` |
| Bộ lưu trữ | `ParkingApp::storage` |

Quy định:

- `ParkingLot::slots` và `ParkingSlot::currentVehicle` không sở hữu đối tượng được trỏ tới.
- Không `delete` các con trỏ tham chiếu.
- Bỏ đăng ký chỗ khỏi bãi trước khi hủy chỗ.
- Giữ thứ tự thành viên để bãi bị hủy trước các chỗ nó tham chiếu.
- Snapshot chứa bản sao dữ liệu, không chứa địa chỉ bộ nhớ.

Con trỏ vé trả về từ `findTicket()` và `findActiveTicket()` có thể mất hiệu lực khi `vector<Ticket>` cấp phát lại. Nơi gọi không giữ con trỏ qua thao tác thay đổi danh sách; nên lưu mã vé và tra cứu lại.

## 11. Lịch sử, lọc, sắp xếp và thống kê

| Chức năng | Quy định |
|---|---|
| Tìm xe | Theo biển số chuẩn hóa |
| Tìm vé | Theo mã vé |
| Lọc lịch sử | Biển số, loại xe, trạng thái, khoảng giờ vào |
| Kết hợp điều kiện | AND |
| Điều kiện `optional` rỗng | Bỏ qua điều kiện |
| Không có điều kiện | Trả tất cả vé |
| Sắp xếp mặc định | Giờ vào giảm dần |
| Sắp xếp tiền | Tiền giảm dần; vé chưa có tiền ở cuối |
| Bằng tiêu chí chính | Mã vé tăng dần theo thứ tự chuỗi |
| Đếm lượt vào | Theo giờ vào |
| Đếm lượt ra | Theo giờ ra của vé hoàn tất |
| Doanh thu | Tiền vé hoàn tất có giờ ra trong khoảng |
| Không có kết quả | Danh sách rỗng hoặc số 0, không phải lỗi |

Không đọc giá trị trong `optional` trước khi kiểm tra có giá trị.

Hàm so sánh khi sắp xếp phải dùng quan hệ thứ tự phù hợp; không thay `>` bằng `>=`.

## 12. Lưu trữ và khôi phục

### 12.1. Định dạng chung

Dùng một file văn bản UTF-8: **`parking_data.txt`**.

| Thứ tự | Phần dữ liệu |
|---:|---|
| 1 | Dấu nhận dạng và phiên bản |
| 2 | `nextTicketId` |
| 3 | `usedSlotIds` |
| 4 | Danh sách chỗ |
| 5 | Danh sách xe đang gửi |
| 6 | Danh sách toàn bộ vé |

Quy ước:

- Mỗi danh sách có số lượng bản ghi.
- Chuỗi dùng `std::quoted`.
- `optional` có cờ hiện diện riêng.
- Không ghi địa chỉ con trỏ.
- Kiểm tra số lượng bản ghi và giới hạn hợp lý trước khi cấp phát bộ nhớ.
- `formatVersion` thay đổi khi định dạng hoặc ý nghĩa dữ liệu thay đổi.

Người phụ trách lưu trữ phải cung cấp **file mẫu chính xác** được nhóm trưởng duyệt trước khi viết độc lập phần đọc và ghi.

### 12.2. Xử lý tình huống

| Tình huống | Hành vi |
|---|---|
| Lần chạy đầu, file chưa tồn tại | Khởi tạo bãi rỗng |
| File tồn tại nhưng không truy cập được | Báo lỗi truy cập, không coi là bãi rỗng |
| File tồn tại nhưng hỏng | Báo lỗi dữ liệu, không tự ghi đè |
| Phiên bản không hỗ trợ | Từ chối tải |
| Thiếu trường hoặc enum sai | Từ chối tải |
| Vé `Active` không nối được với xe/chỗ | Từ chối khôi phục |
| Vé hoàn tất có mã chỗ đã xóa | Được phép |
| Lưu thất bại | Giữ dữ liệu bộ nhớ và `dirty = true` |

**Phân biệt rõ file không tồn tại với file không đọc được.** `ParkingApp` xử lý trường hợp khởi tạo lần đầu; lỗi mở file của `load()` không được tự chuyển thành snapshot rỗng.

Nếu file hỏng lúc khởi động, ứng dụng phải ngăn việc tự lưu đè lên file đó. Chỉ tiếp tục với dữ liệu mới khi người dùng chủ động lựa chọn và dữ liệu cũ đã được bảo vệ.

### 12.3. Lưu an toàn

1. Ghi vào file tạm.
2. Kiểm tra kết quả ghi và đóng file.
3. Thay thế file chính bằng phương án an toàn phù hợp hệ điều hành.
4. Chỉ báo thành công sau khi hoàn tất.

Không xóa file chính trước khi biết bản mới có thể thay thế an toàn.

### 12.4. Khôi phục an toàn

| Thành phần | Trách nhiệm |
|---|---|
| `TextParkingStorage` | Đọc/kiểm tra cấu trúc file, tạo snapshot |
| `Ticket::restore()` | Kiểm tra tính hợp lệ của từng vé |
| `ParkingApp` | Dựng chỗ, quản lý mã chỗ đã dùng, điều phối trạng thái tạm |
| `ParkingLot::restoreData()` | Dựng xe, vé, bộ đếm và các liên kết trên chỗ đã đăng ký |

Kiểm tra mã trùng, bộ đếm, loại xe, trạng thái và liên kết trước khi chấp nhận.

Chỉ thay trạng thái đang chạy sau khi trạng thái tạm hoàn chỉnh. Khi hủy trạng thái cũ hoặc trạng thái tạm lỗi, vẫn phải bảo đảm đúng thứ tự vòng đời bãi và chỗ.

## 13. Xử lý lỗi và điều phối giao diện

| Tình huống | Cách báo |
|---|---|
| Tìm kiếm không có đối tượng | `nullptr` |
| Không có kết quả lịch sử | Vector rỗng |
| Dữ liệu hoặc thao tác nghiệp vụ không hợp lệ | `InvalidDataError` |
| Lỗi truy cập, đọc/ghi thiết bị lưu trữ | `FileAccessError` |
| Nội dung file sai cấu trúc | `InvalidDataError` |

Quy định:

- Ném ngoại lệ theo giá trị, bắt bằng `const ...&`.
- Không bắt rồi bỏ qua.
- Không trả `0` để che lỗi tính phí.
- Nếu bắt lỗi để hoàn tác, ném lại bằng `throw;`.
- `ParkingApp` điều phối thông báo qua `ConsoleUI`.
- Không chuyển mọi ngoại lệ thành lỗi dữ liệu.

Đối với `dirty`:

- Ban đầu `false`.
- Thay đổi dữ liệu thành công: `true`.
- Lưu thành công: `false`.
- Lưu thất bại: giữ `true`.

Nếu người dùng chọn lưu trước khi thoát/tải lại mà lưu thất bại, không tự tiếp tục bỏ dữ liệu.

## 14. Kiểm thử và làm việc khi thiếu phụ thuộc

### 14.1. Bộ kiểm thử tối thiểu

| Module | Tình huống |
|---|---|
| Xe/factory | Ba loại xe, chuẩn hóa biển số, loại sai |
| Chỗ | Trống, bận, tắt, sai loại, thay đổi khi bận |
| Vé | 0 giây, đúng một giờ, hơn một giờ một giây, giờ ra sai, đóng hai lần |
| Khôi phục vé | Hai trạng thái hợp lệ và các tổ hợp `optional` sai |
| Bãi | Xe trùng, hết chỗ, vé sai, check-out, giữ lịch sử |
| Lịch sử | Nhiều điều kiện, đúng biên thời gian, tiền rỗng, kết quả rỗng |
| Lưu trữ | Lưu–đọc giữ dữ liệu, chuỗi đặc biệt, thiếu trường, mã trùng |
| Ứng dụng | Tải/lưu thất bại, hủy thoát, giữ trạng thái cũ |

Dùng thời gian cố định trong test; không phụ thuộc thời điểm máy chạy.

Nếu dùng `assert`, chạy cấu hình không định nghĩa `NDEBUG` để các kiểm tra không bị loại bỏ.

### 14.2. Stub và tích hợp

- Stub phải đúng chữ ký header.
- Stub đặt riêng trong target kiểm thử.
- Không liên kết stub và implementation thật của cùng hàm.
- Không dùng kết quả chạy với stub để tuyên bố nghiệp vụ thật đã đúng.
- Khi có implementation thật, bỏ stub khỏi target và chạy lại test liên quan.

## 15. Điều kiện hoàn thành và bàn giao

Một phần được coi là hoàn thành khi:

1. Khớp header và sơ đồ đã chốt.
2. Biên dịch với C++20.
3. Không còn cảnh báo chưa được giải thích.
4. Qua các tình huống kiểm thử được giao.
5. CMake đã liên kết đúng các `.cpp`.
6. Không chứa stub trong chương trình thật.
7. Không sửa ngoài phạm vi mà chưa thống nhất.

Nội dung bàn giao gồm:

| Mục | Thông tin cần cung cấp |
|---|---|
| Phần đã làm | Class và hàm đã triển khai |
| Kiểm thử | Trường hợp, kết quả mong đợi và kết quả thực tế |
| Phụ thuộc | Những phần cần code của thành viên khác |
| Hạn chế | Phần chưa hoàn thành hoặc chưa kiểm tra |
| Thay đổi giao diện | Header/UML đã thay đổi và lý do |

**Không đánh dấu “đã đúng” chỉ vì viết đủ thân hàm.** Cần phân biệt rõ: đúng khai báo, build thành công, kiểm thử module thành công và kiểm thử tích hợp thành công.
