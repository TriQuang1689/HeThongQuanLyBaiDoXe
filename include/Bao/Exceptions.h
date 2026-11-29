// khong can Exeption.cpp
#ifndef EXCEPTIONS_H 
#define EXCEPTIONS_H

#include <stdexcept>
// cung cap cac lop ngoai le chuan, std::runtime_error
// std:runtime_error cung cap ham what()

#include <string>

//Lỗi dữ liệu không hợp lệ
class InvalidDataException : public std::runtime_error {
public: 
        explicit InvalidDataException (const std::string& message)
        : std::runtime_error(message) {}
        // dam nhiem luu thong bao loi
};

//Lỗi mã vé không hợp lệ
class InvalidTicketException : public std::runtime_error {
public: 
// explicit ngan chuyen doi ngam tu std:string sang InvalidTicketException
    explicit InvalidTicketException (const std::string& message)
    : std::runtime_error(message) {}
    //danh sach khoi tao goi contructor lop cha
    // lop cha luu thong bao error
    // thuoc tinh message or viet lai ham what ()
};

//Lỗi bãi không còn chỗ
class LotFullException : public std::runtime_error {
public: 
        explicit LotFullException (const std::string& message)
        : std::runtime_error(message) {}
};

#endif //EXCEPTIONS_H
