# Hệ thống Quản lý Bãi đỗ xe (C++20 OOP)

Đồ án môn học **Lập trình hướng đối tượng (C++)** — **Học viện Kỹ thuật Quân sự (MTA)**  
**Mã học phần:** `12522151` · **Đề tài 15:** Hệ thống Quản lý Bãi đỗ xe (Parking Lot Management System) · **Nhóm:** 4 thành viên

## 1. Tổng quan & Phạm vi hệ thống

Chương trình là ứng dụng Console viết bằng **C++20**, mô hình hóa nghiệp vụ thực tế của một bãi đỗ xe đa phương tiện (bản chốt **không tích hợp phần cứng camera**, dùng định danh tiếng Việt không dấu):

- **3 loại phương tiện & biểu giá giờ mặc định:** Mô tô (`MoTo`: 5.000 đ/giờ), Ô tô (`OTo`: 20.000 đ/giờ), Xe tải (`XeTai`: 40.000 đ/giờ) cùng đơn giá vé tháng tương ứng; chuẩn hóa biển số tự động (`PhuongTien::chuanHoaBienSo`).
- **2 hình thức gửi xe song song:**
  - **Vé lượt (`VeGuiXe`):** Tính phí linh hoạt theo Strategy Pattern (`TinhPhiTheoGio` hoặc `TinhPhiCoTranNgay` với mức trần mặc định `10` giờ/ngày), hỗ trợ trả xe mất vé (`traXeMatVe`) và hủy vé nhập nhầm (`huyVe`).
  - **Vé tháng (`DangKyVeThang`):** Đăng ký, gia hạn, kiểm tra hiệu lực, cảnh báo sắp hết hạn (`<= 3` ngày) và cho phép khách hàng tra cứu thông tin vé tháng của xe mình (`xemThongTinVeThang`). Xe có vé tháng khi vào bãi vẫn tạo `VeGuiXe` với `dungVeThang = true` và `phiGuiXe = 0` để lưu lịch sử.
- **2 vai trò người dùng (`NguoiDung`):** `NhanVienQuanLy` (toàn quyền thao tác nghiệp vụ và thống kê) và `KhachHang` (chỉ được xem lịch sử và vé tháng của biển số thuộc sở hữu qua `duocXemBienSo`). Khách vãng lai không cần tài khoản.
- **Lưu trữ CSV tự động:** Tự động gọi `luuDuLieuCSV()` ngay sau mỗi giao dịch (`tiepNhanXe`, `traXe`, `traXeMatVe`, `huyVe`, `dangKyVeThang`, `giaHanVeThang`) và khôi phục trạng thái bằng `docDuLieuCSV()`.
- **Quy ước nghiệp vụ chốt:** Lược bỏ bước kiểm tra `gioRa < gioVao` theo thống nhất của nhóm.

## 2. Điểm nổi bật về kỹ thuật OOP & C++20

- **Cây lớp & Đa hình:** 14 lớp nghiệp vụ với 3 lớp cơ sở trừu tượng có `virtual ~...() = default` (`PhuongTien`, `NguoiDung`, `IChienLuocTinhPhi`).
- **RAII & An toàn bộ nhớ:** Quản lý tài nguyên động hoàn toàn bằng `std::unique_ptr` (`xeDangGui`, `chienLuocTinhPhiGio`), không rải rác `new`/`delete`; `ViTriDo` chỉ giữ con trỏ không sở hữu `PhuongTien*`.
- **Ngoại lệ tùy biến (`NgoaiLe.h`):** 4 lớp kế thừa `std::runtime_error` gồm `LoiHetCho`, `LoiVeKhongHopLe`, `LoiKhongDuQuyen`, `LoiDuLieuKhongHopLe`.
- **STL & Lambda:** Dùng `std::vector`, `std::unordered_map` kết hợp `<algorithm>`, `<numeric>` và lambda cho tra cứu lịch sử (`xemLichSuXe`) và thống kê doanh thu (`thongKeDoanhThu` theo ngày/tháng/năm, gộp vé lượt + vé tháng).
- **Design Pattern & SOLID:** Áp dụng **Strategy Pattern** (`IChienLuocTinhPhi`) đảm bảo OCP/DIP; tách riêng `DangKyVeThang` khỏi `VeGuiXe` để tuân thủ LSP.

## 3. Cấu trúc thư mục dự án

```text
QuanLyBaiDoXe/
├── CMakeLists.txt
├── README.md
├── main.cpp                      # TV 4: Diem vao chuong trinh & menu console
├── include/                      # 16 tep tieu de (.h)
│   ├── KieuDuLieu.h              # Header-only: TienTe, MocThoiGian, 3 enum
│   ├── NgoaiLe.h                 # Header-only: 4 lop ngoai le runtime_error
│   ├── IChienLuocTinhPhi.h       # Header-only: Strategy interface
│   ├── PhuongTien.h, OTo.h, XeTai.h, MoTo.h
│   ├── NguoiDung.h, NhanVienQuanLy.h, KhachHang.h
│   ├── ViTriDo.h, VeGuiXe.h, DangKyVeThang.h
│   ├── TinhPhiTheoGio.h, TinhPhiCoTranNgay.h
│   └── BaiDoXe.h                 # Giao dien dung chung cho 4 thanh vien
├── src/                          # 16 tep cai dat (.cpp)
│   ├── ViTriDo.cpp, VeGuiXe.cpp
│   ├── PhuongTien.cpp, OTo.cpp, XeTai.cpp, MoTo.cpp
│   ├── NguoiDung.cpp, NhanVienQuanLy.cpp, KhachHang.cpp, DangKyVeThang.cpp
│   ├── TinhPhiTheoGio.cpp, TinhPhiCoTranNgay.cpp
│   ├── BaiDoXe_VaoRa.cpp         # TV 1: themViTri, tiepNhanXe, traXe, huyVe
│   ├── BaiDoXe_TinhPhi.cpp       # TV 2: datChienLuocTinhPhiGio, traXeMatVe
│   ├── BaiDoXe_VeThang.cpp       # TV 3: dangKy/giaHan/kiemTra/xemThongTinVeThang
│   └── BaiDoXe_ThongKeCSV.cpp    # TV 4: xemLichSuXe, thongKeDoanhThu, luu/doc CSV
├── data/                         # Du lieu mau & tep CSV luu tru
├── tests/                        # Kich ban kiem thu
└── docs/                         # Bao cao, UML, bang phan cong, khai bao AI
    ├── Bao_Cao_Do_An_OOP.docx
    ├── Bao_Cao_Do_An_OOP.pdf
    ├── SoDoUML_BaiDoXe_ThucTe.puml
    ├── SoDoUML_BaiDoXe_ThucTe.png
    ├── Bang_Phan_Cong_Va_Tu_Danh_Gia.docx
    └── Khai_Bao_Su_Dung_AI.md
```

## 4. Yêu cầu môi trường & Hướng dẫn Build / Chạy

### Yêu cầu
- **CMake:** phiên bản `>= 3.16`
- **Trình biên dịch hỗ trợ C++20:** GCC `>= 10`, Clang `>= 12`, hoặc MSVC (Visual Studio 2019/2022)

### Biên dịch và chạy trên Linux / macOS
```bash
cmake -S . -B build
cmake --build build
./build/QuanLyBaiDoXe
```

### Biên dịch và chạy trên Windows (PowerShell / MinGW / MSVC)
```powershell
cmake -S . -B build
cmake --build build
.\build\QuanLyBaiDoXe.exe
```
*(Nếu dùng Visual Studio generator, tệp thực thi nằm tại `.\build\Debug\QuanLyBaiDoXe.exe`.)*

## 5. Kịch bản Demo nhanh (8–12 phút)

1. **Khởi tạo & Luồng Vào – Ra – Hủy vé (TV 1):** Đăng nhập `NhanVienQuanLy`, thêm các ô đỗ `O_TO`, `XE_TAI`, `MO_TO`; tiếp nhận 3 loại xe (thể hiện đa hình `PhuongTien`), kiểm thử hủy vé nhập nhầm (`huyVe`) và trả xe bình thường (`traXe`).
2. **Đổi chiến lược tính phí & Xử lý mất vé (TV 2):** Đổi chiến lược tại thời điểm chạy từ `TinhPhiTheoGio` sang `TinhPhiCoTranNgay` (trần 10 giờ/ngày) qua `datChienLuocTinhPhiGio`; chạy luồng trả xe mất vé (`traXeMatVe`).
3. **Vé tháng & Kiểm soát phân quyền (TV 3):** Đăng ký vé tháng (`dangKyVeThang`), cho xe vé tháng vào bãi để kiểm tra `dungVeThang = true`, `phiGuiXe = 0`; chuyển sang tài khoản `KhachHang` để tra cứu vé tháng của chính mình (`xemThongTinVeThang`) và thử truy cập biển số người khác để chứng minh hệ thống ném `LoiKhongDuQuyen`.
4. **Ngoại lệ hết chỗ:** Tiếp nhận thêm xe khi đã hết ô đỗ phù hợp để kiểm chứng ném `LoiHetCho` mà không làm hỏng dữ liệu bãi.
5. **Thống kê doanh thu & Tự động lưu CSV (TV 4):** Gọi `thongKeDoanhThu` (`THEO_NGAY`, `THEO_THANG`, `THEO_NAM`) kiểm tra tổng gộp vé lượt + vé tháng; tắt và khởi động lại chương trình để xác nhận `docDuLieuCSV()` khôi phục đầy đủ dữ liệu.

## 6. Phân công nhóm 4 thành viên (25% × 4)

| Thành viên | Họ và tên | Phân hệ phụ trách (~25%) | Tệp `BaiDoXe` đảm nhận |
| :--- | :--- | :--- | :--- |
| **TV 1 (Nhóm trưởng)** | Quang Minh Trí | Quản lý bãi, vị trí & Luồng Vào – Ra – Hủy vé; khung build & UML | `src/BaiDoXe_VaoRa.cpp` |
| **TV 2** | Đặng Hoàng Tân | Phương tiện, Biểu giá & Tính phí lượt / mất vé | `src/BaiDoXe_TinhPhi.cpp` |
| **TV 3** | Nguyễn Hữu Nam | Quản lý Vé tháng & Phân quyền người dùng | `src/BaiDoXe_VeThang.cpp` |
| **TV 4** | Lê Nguyễn Gia Bảo | Tra cứu lịch sử, Thống kê doanh thu & Lưu trữ CSV; `main.cpp` | `src/BaiDoXe_ThongKeCSV.cpp` |
