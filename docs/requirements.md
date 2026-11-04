Dưới đây là **bản chốt nghiệp vụ và thiết kế đề xuất** để nhóm dùng chung khi viết `.hpp` và `.cpp`. Bản này giữ phạm vi đã chọn: quản lý chỗ đỗ, xe vào/ra, tính phí, lịch sử, thống kê và lưu file; không có thẻ thành viên hay danh sách đen.

**1. Quy tắc tính phí**

| Nội dung | Quy định |
|---|---|
| Xe máy — `Motorbike` | 5.000 đồng/giờ |
| Ô tô — `Car` | 15.000 đồng/giờ |
| Xe tải — `Truck` | 25.000 đồng/giờ |
| Làm tròn | Làm tròn thời gian gửi lên theo giờ |
| Thời gian tối thiểu tính tiền | 1 giờ |
| Gửi qua đêm | Tính liên tục, không chia lại theo ngày |
| Giờ ra trước giờ vào | Từ chối thao tác |
| Thay đổi đơn giá | Vé đã tạo vẫn dùng đơn giá được lưu khi xe vào |

Với thời gian gửi tính bằng số giây nguyên:

```text
Số giờ tính phí = max(1, sốGiây / 3600 + (sốGiây % 3600 != 0))
Tiền gửi = Số giờ tính phí × Đơn giá trên vé
```

Ví dụ với ô tô:

| Thời gian gửi | Số giờ tính phí | Thành tiền |
|---|---:|---:|
| 10 phút | 1 | 15.000 đồng |
| Đúng 60 phút | 1 | 15.000 đồng |
| 60 phút 1 giây | 2 | 30.000 đồng |
| 2 giờ 30 phút | 3 | 45.000 đồng |

`previewFee()` và `checkOut()` dùng **cùng thời điểm ra đã chọn** để tiền xem trước khớp tiền thực thu.

**2. Thông tin xe và chuẩn hóa biển số**

| Nội dung | Quy định |
|---|---|
| Loại xe | Chỉ nhận `Motorbike`, `Car`, `Truck` |
| Biển số | Bỏ khoảng trắng, dấu `-`, dấu `.`, chuyển chữ cái thành chữ hoa |
| Kiểm tra sau chuẩn hóa | Không rỗng, chỉ gồm chữ cái Latin `A–Z` và chữ số `0–9` |
| Tên chủ xe | Bỏ khoảng trắng đầu/cuối, không được rỗng |
| Xe đang gửi | Mỗi biển số chỉ có tối đa một xe trong bãi |
| Xe đã ra | Được check-in lại và nhận vé mới |
| Sửa thông tin xe đang gửi | Không hỗ trợ đổi biển số hoặc loại xe |

Ví dụ `30a-123.45` và `30A12345` được coi là cùng một biển số. Nhóm dùng **một hàm chuẩn hóa chung** cho check-in, tìm kiếm và đọc dữ liệu từ file.

Trong phạm vi bài tập, không kiểm tra đầy đủ mọi mẫu biển số ngoài thực tế.

**3. Quản lý chỗ đỗ**

- Mã chỗ được bỏ khoảng trắng đầu/cuối, chuyển thành chữ hoa và không được rỗng.
- Mỗi chỗ chỉ nhận **một loại xe đã cấu hình** và chứa tối đa một xe.
- Chỗ có thể nhận xe khi `enabled == true` và `currentVehicle == nullptr`.
- Tự động chọn **chỗ phù hợp đầu tiên theo thứ tự đăng ký**.
- Chỉ được đổi loại, tạm ngừng hoặc xóa chỗ khi chỗ chưa có xe.
- Không dùng lại mã chỗ đã xóa, để tránh nhầm với lịch sử cũ; `usedSlotIds` lưu các mã đã sử dụng.

Phân biệt rõ: **chỗ không có xe nhưng đang tạm ngừng không được tính là chỗ trống có thể nhận xe**.

**4. Quy trình xe vào và xe ra**

| Check-in | Check-out |
|---|---|
| Chuẩn hóa và kiểm tra thông tin | Tìm vé theo mã vé |
| Kiểm tra biển số chưa có trong bãi | Kiểm tra vé đang `Active` |
| Tìm chỗ trống đúng loại | Kiểm tra giờ ra hợp lệ |
| Tạo xe và vé, lưu đơn giá lúc vào | Tính phí theo đơn giá trên vé |
| Gán xe vào chỗ | Ghi giờ ra, tiền thu và đóng vé |
| Trả mã vé | Gỡ xe khỏi chỗ và danh sách xe đang gửi |
|  | Giữ lại vé để tra cứu lịch sử |

**Sau một thao tác thành công, mỗi xe đang gửi phải có đúng một chỗ và một vé `Active`.** Nếu thao tác thất bại, dữ liệu phải trở về trạng thái trước thao tác.

**5. Trạng thái và thông tin vé**

| Trạng thái | `exitTime` | `paidAmount` |
|---|---|---|
| `Active` — đang gửi | Chưa có | Chưa có |
| `Completed` — đã ra | Có | Có |

Chốt các quy tắc:

- Mã vé tự sinh, không trùng, chẳng hạn `T1`, `T2`, `T3`.
- `nextTicketId` được lưu cùng dữ liệu.
- Không đóng vé lần thứ hai.
- Vé hoàn tất không được sửa hoặc xóa bằng menu.
- Vé giữ biển số, loại xe, mã chỗ, giờ vào/ra, đơn giá và tiền thu.
- Lịch sử chưa yêu cầu tên chủ xe, nên không bổ sung tên chủ vào `Ticket`.
- Vé liên kết xe và chỗ **bằng thông tin định danh**, không giữ con trỏ tới đối tượng có thể bị hủy.

**6. Lịch sử, tìm kiếm và thống kê**

| Chức năng | Quy định |
|---|---|
| Tìm xe đang gửi | Theo biển số đã chuẩn hóa |
| Tìm vé | Theo mã vé |
| Lọc lịch sử | Theo biển số, loại xe, trạng thái, khoảng giờ vào |
| Kết hợp bộ lọc | Phải thỏa mãn tất cả điều kiện được chọn |
| Không chọn điều kiện | Trả về tất cả vé |
| Sắp xếp mặc định | Giờ vào giảm dần |
| Sắp xếp theo tiền | Tiền thu giảm dần; vé chưa hoàn tất nằm cuối |
| Khi bằng nhau | Dùng mã vé làm tiêu chí phụ để kết quả ổn định |
| Doanh thu | Tổng `paidAmount` của vé hoàn tất có giờ ra trong khoảng chọn |
| Đếm xe vào | Theo giờ vào của vé |
| Đếm xe ra | Theo giờ ra của vé hoàn tất |

Mọi khoảng thời gian dùng **`[from, to)`**, nghĩa là lấy từ `from` nhưng không lấy đúng `to`. Ví dụ thống kê ngày 04/11: từ 00:00 ngày 04/11 đến trước 00:00 ngày 05/11.

**7. Kiểu dữ liệu chung và thời gian**

Đặt trong `Types.hpp`:

```cpp
using Money = long long;
using TimePoint = std::chrono::sys_seconds;

enum class VehicleType {
    Motorbike,
    Car,
    Truck
};

enum class TicketStatus {
    Active,
    Completed
};

enum class HistorySort {
    EntryTimeDescending,
    PaidAmountDescending
};
```

- `Money` dùng đơn vị **đồng**, không dùng số thực.
- Thời gian lưu trong file là số giây kể từ Unix epoch.
- Thời gian nhập và hiển thị trên console dùng **UTC+7**.
- Khi check-in/check-out thông thường, ứng dụng lấy giờ hiện tại.
- Khi kiểm thử, truyền thời điểm cố định vào hàm để kiểm tra chính xác.
- Khi người dùng nhập thời gian lọc, dùng định dạng `YYYY-MM-DD HH:MM:SS`.

**8. Lưu và đọc dữ liệu**

Chốt dùng **một file văn bản UTF-8 `parking_data.txt`**, với các phần theo thứ tự:

| Phần | Dữ liệu |
|---|---|
| Đầu file | Dấu nhận dạng và phiên bản định dạng |
| Bộ đếm | `nextTicketId` |
| Mã chỗ đã dùng | `usedSlotIds` |
| Chỗ đỗ | Mã chỗ, loại xe, trạng thái hoạt động |
| Xe đang gửi | Biển số, tên chủ, loại xe |
| Vé | Toàn bộ thông tin của vé |

Quy ước kỹ thuật:

- Mỗi danh sách có số lượng bản ghi ở đầu.
- Chuỗi được ghi/đọc bằng `std::quoted` để xử lý khoảng trắng và dấu nháy.
- Dữ liệu `optional` có cờ cho biết có giá trị hay chưa.
- Không ghi địa chỉ con trỏ vào file.
- `TextParkingStorage` chỉ chuyển đổi giữa file và `ParkingSnapshot`.
- `ParkingApp` dựng trạng thái tạm, kiểm tra rồi mới thay trạng thái hiện tại.
- Vé `Active` phải nối được với đúng xe và chỗ; vé hoàn tất có thể chứa mã chỗ đã xóa.

Giữ cơ chế tự lưu hiện có trong thiết kế: **sau thao tác thay đổi dữ liệu, thử lưu; nếu thất bại thì giữ dữ liệu trong bộ nhớ và `dirty = true`, thông báo để người dùng thử lưu lại**. Chỉ báo lưu thành công sau khi ghi hoàn tất.

Khi chưa có file ở lần chạy đầu, khởi tạo bãi rỗng. Nếu file tồn tại nhưng hỏng, báo lỗi và không tự ghi đè.

**9. Quyền sở hữu và cách báo lỗi**

| Đối tượng | Chủ sở hữu |
|---|---|
| `ParkingSlot` | `ParkingApp` qua `unique_ptr` |
| `ParkingLot` | `ParkingApp` qua `unique_ptr` |
| Xe đang gửi | `ParkingLot` qua `unique_ptr` |
| Vé | `ParkingLot` lưu theo giá trị |
| Bộ lưu trữ | `ParkingApp` qua `unique_ptr<IParkingStorage>` |

`ParkingLot` chỉ tham chiếu chỗ đỗ; `ParkingSlot` chỉ tham chiếu xe. Hai nơi này **không được `delete` con trỏ tham chiếu**.

Quy tắc lỗi:

- Hàm tìm kiếm không thấy đối tượng: trả `nullptr`.
- Thao tác nghiệp vụ không hợp lệ: ném `InvalidDataError` kèm thông báo cụ thể.
- Không mở/đọc/ghi được file: ném `FileAccessError`.
- `ParkingApp` bắt lỗi và yêu cầu `ConsoleUI` hiển thị; các lớp nghiệp vụ không tự dùng `cin`, `cout`.

**10. Những bổ sung cần đưa vào header và UML**

Có hai bổ sung về phương thức cần thực hiện trước khi chia code:

| Bổ sung | Mục đích |
|---|---|
| `Ticket::restore(...)` — hàm tĩnh nhận đầy đủ dữ liệu vé đã lưu | Khôi phục cả vé đang gửi và vé hoàn tất; kiểm tra giờ, trạng thái và tiền thu trước khi tạo |
| `operator<<(std::ostream&, const Ticket&)` | Xuất thông tin vé ra luồng, đáp ứng yêu cầu nạp chồng toán tử |

`restore()` phải giữ nguyên tiền đã thu từ file sau khi kiểm tra hợp lệ; không tính lại bằng đơn giá hiện tại.

Về sơ đồ, bổ sung cách thể hiện vé tham chiếu biển số/mã chỗ và snapshot chứa **bản sao vé**. Đây là làm rõ thiết kế, không thêm chức năng mới.

**Bản chốt này là cơ sở để viết bộ `.hpp` chung.** Các mức phí là mức đề xuất cho bài tập; nếu nhóm đổi số tiền, chỉ cần cập nhật bảng phí và kết quả kiểm thử tương ứng, không cần đổi cấu trúc lớp.
