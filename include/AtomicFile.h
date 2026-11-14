#ifndef PARKING_ATOMICFILE_H
#define PARKING_ATOMICFILE_H

#include <functional>
#include <ostream>
#include <string>

// Ghi file an toàn: ghi ra "<path>.tmp" rồi đổi tên đè lên file thật, nên lỗi
// giữa chừng không làm hỏng file cũ. Tự tạo thư mục cha nếu chưa có.
// Lỗi mở/ghi/đổi tên: FileAccessError. Ngoại lệ từ writer được ném lại sau khi dọn file tạm.
void writeFileAtomically(const std::string& path,
                         const std::function<void(std::ostream&)>& writer);

#endif // PARKING_ATOMICFILE_H
