#ifndef STUDENT_H
#define STUDENT_H
#include "Book.h"
#include "Person.h"

class Student : public Person {
    int borrowed_ = 0;//初始化
    static constexpr int MAX = 3;
public:
    Student(const std::string& id, const std::string& name, const std::string& password);
    std::string role() const override;//重写
    std::string info() const override;//重写
    void setBorrowed(int n);     //新增函数    
    bool borrow(Book& book);
    bool giveBack(Book& book);
};
#endif
