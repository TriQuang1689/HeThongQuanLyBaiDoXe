// khong can Exeption.cpp
#ifndef EXCEPTIONS_H 
#define EXCEPTIONS_H

#include <stdexcept>
// cung cap cac lop ngoai le chuan, std::runtime_error
// std:runtime_error cung cap ham what()

#include <string>
// loi  khi mo, doc or ghi file
class FileAccessError : public std::runtime_error {
public: 
// explicit ngan chuyen doi ngam tu std:string sang FileAccessError
    explicit FileAccessError (const std::string& message)
    : std::runtime_error(message) {}
    //danh sach khoi tao goi contructor lop cha
    // lop cha luu thong bao error
    // thuoc tinh message or viet lai ham what ()
};
// loi khi du lieu sai dinh dang hoac vi pham quy tac
class InvalidDataError : public std::runtime_error {
public: 
        explicit InvalidDataError (const std:: string& message)
        : std::runtime_error(message) {}
        // dam nhiem luu thong bao loi
};

// vd 
// throw FileAccessError("Khong mo duoc file");
// throw InvalidDataError("Thoi gian ra truoc thoi gian vao");
#endif
