#include "Student.h"

Student::Student(const std::string& id, const std::string& name, const std::string& password)
    : Person(id, name, password) {}//调用person（）构建函数
std::string Student::role() const { return "学生"; }
std::string Student::info() const {
    return Person::info() + "\n已借图书: " + std::to_string(borrowed_) + "/" + std::to_string(MAX);//重写时拓展基类
}
void Student::setBorrowed(int n) { borrowed_ = n; }
bool Student::borrow(Book& book) {
    if (borrowed_ >= MAX || !book.isAvailable()) return false;
    book.setBorrower(getId());
    ++borrowed_;
    return true;
}
bool Student::giveBack(Book& book) {
    if (book.getBorrower() != getId()) return false;  
    book.setBorrower("");
    --borrowed_;
    return true;
}
