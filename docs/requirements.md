# Yêu cầu nghiệp vụ — Hệ thống quản lý bãi đỗ xe

Phiên bản: 1.0 · Ngày: 03/11/2026 · Đề tài 15

Tài liệu thống nhất hành vi để nhóm thiết kế `.hpp`, triển khai `.cpp` và kiểm thử. Dựa trên phạm vi đã chốt trong nhóm; mức phí là dữ liệu mô phỏng của đồ án. Những chi tiết trước đây chưa xác định được quy định cụ thể trong bản này để có thể triển khai nhất quán. Đây không phải xác nhận phê duyệt của giảng viên.

## 1\. Phạm vi

* Chương trình console C++, quản lý một bãi, một người vận hành tại một thời điểm.
* Ba loại xe: Motorbike (xe máy), Car (ô tô), Truck (xe tải).
* Sáu nhóm nghiệp vụ: chỗ đỗ; xe vào; xe ra; thành viên; danh sách đen; lịch sử và thống kê.
* Lưu/đọc file là chức năng chung. Nhập biển số và thông tin xe trực tiếp trên console. Hệ thống chọn chỗ trống khi xe đến, tính phí theo từng lượt gửi và ghi nhận việc thu tiền sau khi nhân viên xác nhận. Thẻ thành viên có một mức ưu đãi chung là giảm 10% khi hợp lệ. Phiên bản đồ án không triển khai camera nhận diện biển số, đặt chỗ trước, thanh toán trực tuyến, vé tháng, phân hạng thành viên hoặc đăng nhập theo vai trò.
* Nhân viên xác nhận đã thu tiền; chương trình chỉ ghi nhận, không xử lý giao dịch ngân hàng.

## 2\. Quy tắc chung

|Mã|Quy tắc|
|-|-|
|BR01|Biển số được bỏ khoảng trắng, dấu `-`, dấu `.`, chuyển chữ ASCII thành chữ hoa trước khi lưu hoặc so sánh. Sau chuẩn hóa phải không rỗng, chỉ gồm A–Z và 0–9; chưa kiểm tra đầy đủ mẫu biển số pháp lý. Không tự loại bỏ ký tự khác để biến dữ liệu sai thành đúng.|
|BR02|Một biển số có tối đa một vé đang gửi và một xe đang gửi. Có thể có nhiều vé lịch sử.|
|BR03|Mỗi chỗ chỉ có tối đa một xe; xe đang gửi phải có đúng một chỗ đúng loại và một vé đang gửi tương ứng.|
|BR04|Mã chỗ do nhân viên nhập, chuẩn hóa chữ hoa và bỏ khoảng trắng đầu/cuối; chỉ dùng A–Z, 0–9, dấu gạch ngang. Mã không rỗng, duy nhất và không tái sử dụng sau khi xóa. Không sửa mã chỗ.|
|BR05|Mã vé và mã thẻ do hệ thống sinh, duy nhất, không tái sử dụng sau khi khởi động lại.|
|BR06|Thời điểm lưu thống nhất theo giây; hiển thị theo múi giờ Việt Nam (UTC+7). Luồng chính lấy giờ hệ thống, kiểm thử được truyền thời điểm xác định.|
|BR07|Tiền là số nguyên đồng, không âm. Kiểm tra tràn số trước phép tính; không chấp nhận kết quả sai hoặc âm do tràn.|
|BR08|Không đổi biển số hoặc loại xe đang gửi. Tên chủ xe/chủ thẻ không được chỉ chứa khoảng trắng.|

## 3\. Chỗ đỗ

* Mỗi chỗ có mã, loại xe được nhận, trạng thái hoạt động và xe đang đỗ nếu có.
* Các trạng thái hiển thị: trống, đang có xe, tạm ngừng sử dụng. Chỗ tạm ngừng không được có xe.
* Thêm chỗ: kiểm tra mã chưa từng dùng và loại hợp lệ; tạo chỗ trống đang hoạt động.
* Đổi loại, xóa hoặc tạm ngừng chỗ: chỉ khi không có xe. Không xóa hay sửa vé lịch sử liên quan.
* Mở lại chỗ tạm ngừng: chỗ trở thành trống, được tiếp nhận xe.
* Chọn tự động chỗ trống đúng loại có mã nhỏ nhất theo thứ tự chuỗi. Nên đặt mã có cùng độ dài như C001, C002, C010 để tránh hiểu nhầm thứ tự.
* Không cho xe nhỏ dùng chỗ xe lớn trong phiên bản này.

## 4\. Tiếp nhận xe vào

**Đầu vào:** biển số, loại xe, tên chủ xe; thời điểm vào do chương trình cung cấp.

1. Kiểm tra dữ liệu và chuẩn hóa biển số.
2. Từ chối nếu biển số đang bị chặn hoặc đã có xe trong bãi.
3. Tìm chỗ trống đang hoạt động đúng loại; không có thì từ chối.
4. Tra thẻ theo biển số, xác định tỷ lệ giảm tại thời điểm vào.
5. Tạo xe và vé, ghi đơn giá/tỷ lệ giảm áp dụng, gán xe vào chỗ.
6. Hoàn thành đồng thời các thay đổi; hiển thị mã vé, mã chỗ, giờ vào, ưu đãi và thực hiện lưu.

**Kết quả thành công:** đúng một xe mới, một vé đang gửi và một chỗ chuyển sang có xe. Không cho phép chỉ tạo vé hoặc chỉ chiếm chỗ khi phần còn lại thất bại. Từ chối nghiệp vụ phải giữ nguyên dữ liệu hiện tại. Quy tắc lỗi lưu file sau khi nghiệp vụ thành công nằm ở mục 10.

## 5\. Xe ra và tính phí

**Đầu vào:** mã vé hoặc biển số để tìm vé đang gửi.

1. Tìm vé; báo lỗi nếu không tồn tại hoặc đã hoàn tất.
2. Lấy thời điểm dự kiến ra và hiển thị phí. Xem phí không đổi dữ liệu.
3. Nhân viên hủy: giữ nguyên xe, vé, chỗ. Nhân viên xác nhận đã thu tiền: dùng đúng thời điểm và số tiền của lần xem phí đó để hoàn tất. Nếu muốn cập nhật giờ, phải tính và hiển thị lại trước khi xác nhận.
4. Ghi giờ ra, tiền đã thu; đóng vé; giải phóng chỗ; bỏ xe khỏi danh sách đang gửi; lưu dữ liệu.

### Bảng phí mô phỏng

|Loại xe|Đơn giá/giờ|
|-|-:|
|Motorbike|5.000 đồng|
|Car|15.000 đồng|
|Truck|25.000 đồng|

* Thời gian gửi = giờ ra − giờ vào, tính bằng giây. Âm thì báo lỗi và không đóng vé.
* Số giờ tính phí = max(1, làm tròn lên(thời gian gửi / 3600)). Tính cả khi thời gian gửi bằng 0.
* Phí gốc = số giờ × đơn giá đã lưu trên vé.
* Giảm = phần nguyên của (phí gốc × tỷ lệ giảm / 100); phải trả = phí gốc − giảm.
* Tỷ lệ giảm chỉ là 0% hoặc 10%. Với bảng phí hiện tại, tiền giảm luôn nguyên đồng.
* Tính liên tục khi qua đêm/nhiều ngày; không phụ thu và không giới hạn phí ngày.
* Không có chức năng sửa bảng giá trên menu v1. Nếu sau này thay cấu hình giá, vé cũ vẫn dùng giá đã ghi lúc vào.
* Sau khi hoàn tất, vé không được thu tiền lần hai hoặc sửa trực tiếp thời gian/tiền qua menu thông thường.

## 6\. Thẻ thành viên

* Một hồ sơ thẻ gắn cố định với một biển số; không chuyển biển số. Không xóa hồ sơ qua menu v1.
* Lưu mã thẻ, biển số, tên chủ thẻ, ngày bắt đầu, ngày hết hạn và trạng thái khóa.
* Ngày bắt đầu không sau ngày hết hạn. Hiệu lực từ đầu ngày bắt đầu đến hết ngày hết hạn theo UTC+7.
* Cấp thẻ cho biển số đã có hồ sơ: từ chối, hướng dẫn dùng gia hạn. Biển số không cần đang có xe trong bãi.
* Gia hạn nhận ngày hết hạn mới; phải sau ngày hết hạn cũ và không trước ngày hiện tại. Thẻ hết hạn được gia hạn trên hồ sơ cũ; gia hạn không tự mở khóa.
* Hợp lệ khi chưa bị khóa và thời điểm xe vào nằm trong thời hạn: giảm 10%. Thẻ không hợp lệ hoặc không có thẻ: giá thường, xe vẫn được nhận nếu đủ điều kiện khác.
* Chốt ưu đãi lúc xe vào: hết hạn, khóa hoặc gia hạn sau đó không tính lại lượt đang gửi.
* Không thu phí cấp/gia hạn thẻ trong bản này. Thẻ hợp lệ không được vượt qua quy tắc danh sách đen.

## 7\. Danh sách đen

* Mỗi biển số có tối đa một hồ sơ, lưu lý do, thời điểm chặn gần nhất, trạng thái chặn và thời điểm gỡ nếu có.
* Thêm/chặn lại cần lý do không rỗng. Đang bị chặn thì không tạo hồ sơ trùng; có thể sửa lý do.
* Gỡ chặn giữ hồ sơ, cập nhật trạng thái và thời điểm gỡ. Gỡ một hồ sơ đã gỡ là thao tác không thay đổi dữ liệu, có thông báo.
* Chặn lại cập nhật lý do, thời điểm chặn và xóa thời điểm gỡ của chu kỳ trước. Chưa lưu toàn bộ lịch sử thao tác chặn/gỡ.
* Xe bị chặn không được check-in. Nếu xe đang gửi mới bị chặn, vẫn được check-out; lượt vào tiếp theo sẽ bị từ chối.

## 8\. Lịch sử và thống kê

* Một Ticket là một lượt gửi. Không xóa vé sau khi xe ra.
* Vé giữ mã vé, biển số, loại xe, mã chỗ, giờ vào, giờ ra nếu có, đơn giá, mã thẻ nếu có, tỷ lệ giảm, tiền đã thu nếu hoàn tất và trạng thái.
* Vé đang gửi chưa có giờ ra và tiền đã thu; không dùng dữ liệu giả để biểu diễn đã thanh toán.
* Tra cứu theo mã vé hoặc biển số; lọc theo trạng thái, loại xe, khoảng ngày vào. Khoảng ngày gồm toàn bộ hai ngày đầu/cuối theo UTC+7.
* Mặc định lịch sử sắp theo giờ vào mới nhất, nếu bằng nhau thì theo mã vé tăng dần. Cho phép sắp vé hoàn tất theo tiền đã thu giảm dần, cùng tiền thì theo mã vé tăng dần.
* Thống kê xe đang gửi, chỗ trống hoạt động theo loại, chỗ tạm ngừng, lượt vào theo ngày vào và lượt ra theo ngày ra.
* Doanh thu = tổng tiền thực thu từ vé hoàn tất có giờ ra trong khoảng được chọn, sau giảm giá; không cộng vé đang gửi.
* Dữ liệu biển số, loại xe và mã chỗ trên vé vẫn tra được dù đối tượng xe đã giải phóng hoặc chỗ đã xóa.

## 9\. Dữ liệu bắt buộc lưu

|Nhóm|Dữ liệu|
|-|-|
|Chỗ|Mã, loại, trạng thái hoạt động, danh sách mã đã dùng|
|Xe đang gửi|Biển số, loại, chủ xe|
|Vé|Toàn bộ vé đang gửi và hoàn tất, các trường ở mục 8|
|Thành viên|Thông tin và trạng thái thẻ|
|Danh sách đen|Thông tin hồ sơ và trạng thái chặn|
|Thông tin hệ thống|Phiên bản định dạng file, bộ đếm sinh mã vé/thẻ|

Không lưu địa chỉ con trỏ. Khi đọc, dựng lại liên kết xe–chỗ từ vé đang gửi, kiểm tra không trùng xe/chỗ, chỗ tồn tại và đúng loại, thời gian/phí hợp lệ. Vé đã hoàn tất được phép tham chiếu mã chỗ không còn hoạt động hoặc đã xóa.

## 10\. Lưu/đọc và hành vi khi lỗi

* Tự lưu sau thay đổi thành công; có thao tác lưu lại và lưu trước khi thoát.
* Nghiệp vụ thành công nhưng lưu thất bại: giữ dữ liệu mới trong bộ nhớ, đánh dấu chưa lưu và báo rõ. Không báo thành công trọn vẹn. Cho phép thử lưu lại; không yêu cầu thực hiện lại check-in/check-out đã thành công.
* Khi còn dữ liệu chưa lưu, không cho thoát hoặc nạp dữ liệu đè lên một cách im lặng. Người dùng phải lưu thành công hoặc xác nhận rõ việc bỏ thay đổi chưa lưu.
* Ghi vào file tạm; chỉ thay bản lưu chính khi ghi/đóng thành công. Nếu thay thế thất bại, giữ bản lưu chính và báo lỗi. Không tuyên bố chống mọi sự cố mất điện trong phạm vi đồ án.
* Đọc file vào trạng thái tạm, kiểm tra toàn bộ, chỉ áp dụng khi hợp lệ. File sai không làm thay đổi trạng thái đang dùng, không được tự ghi đè file lỗi.
* Không có file khi lần đầu chạy: thông báo và cho chọn khởi tạo bãi mới. Lỗi quyền truy cập không được coi là lần đầu chạy.
* Khôi phục không làm giảm bộ đếm mã xuống mức có thể gây trùng; file không nhất quán phải bị từ chối.
* Nhập sai menu/số/ngày: báo lý do và cho nhập lại, không kết thúc chương trình đột ngột.
* Kiểm thử phải có lỗi truy cập file và lỗi dữ liệu qua các exception tự định nghĩa; lựa chọn hủy bình thường không phải ngoại lệ.

## 11\. Tiêu chí nghiệm thu tối thiểu

|Mã|Kịch bản|Kết quả mong đợi|
|-|-|-|
|AT01|Nhập `30a-123.45`, sau đó tìm `30A12345`|Nhận diện cùng biển số|
|AT02|Xe hợp lệ vào bãi có chỗ|Thêm 1 xe, 1 vé, chiếm 1 chỗ đúng loại|
|AT03|Nhập lại biển số đang gửi bằng định dạng khác|Từ chối; dữ liệu không đổi|
|AT04|Hết chỗ hoặc chỉ còn chỗ sai loại/tạm ngừng|Từ chối; không tạo vé|
|AT05|Xe bị chặn có thẻ hợp lệ|Từ chối vào|
|AT06|Ô tô gửi đúng 1 giờ / 1 giờ 1 giây, không thẻ|15.000 / 30.000 đồng|
|AT07|Xe tải gửi 2 giờ 15 phút, thẻ hợp lệ|67.500 đồng|
|AT08|Thẻ hợp lệ lúc vào, hết hạn trước lúc ra|Giữ giảm 10%|
|AT09|Thẻ hết hạn/bị khóa lúc vào|Không giảm; không từ chối chỉ vì thẻ|
|AT10|Xem phí rồi hủy|Vé, xe và chỗ không đổi|
|AT11|Hoàn tất xe ra rồi trả lại cùng vé|Lần sau bị từ chối; doanh thu không cộng lại|
|AT12|Giờ ra trước giờ vào|Báo lỗi, không đóng vé|
|AT13|Chặn xe đang gửi rồi cho xe ra|Xe ra bình thường; lần vào tiếp theo bị chặn|
|AT14|Lưu và mở lại khi có xe đang gửi|Khôi phục đúng xe–vé–chỗ, không sinh mã trùng|
|AT15|Nạp file có dòng sai/trùng mã giữa file|Báo lỗi, giữ nguyên toàn bộ trạng thái cũ|
|AT16|Lưu thất bại sau khi xe ra thành công|Vé vẫn hoàn tất trong bộ nhớ, báo chưa lưu, cho thử lưu lại|
|AT17|Xóa chỗ đang có xe|Từ chối; dữ liệu không đổi|
|AT18|Xóa chỗ trống từng được sử dụng|Lịch sử cũ vẫn tra cứu được; mã chỗ không được tái dùng|
|AT19|Xe vào hôm trước, ra hôm sau|Tiền thuộc doanh thu ngày ra|
|AT20|Hủy/nhập sai ở menu|Không phát sinh thay đổi nghiệp vụ ngoài ý muốn|

## 12\. Quy tắc sử dụng tài liệu trong nhóm

* Mỗi nhiệm vụ/PR ghi chức năng và mã BR/AT liên quan. Người thực hiện tự kiểm thử trước khi review.
* Nếu cần đổi nghiệp vụ, cập nhật tài liệu và thống nhất với thành viên bị ảnh hưởng trước khi sửa giao diện dùng chung.
* Đây là đặc tả hành vi; chi tiết `.hpp`, quyền sở hữu, định dạng file và UML được mô tả riêng. Không cần thêm nghiệp vụ lớn để hoàn thành bản 1.0.

