#include "Person.h"

Person::Person(const std::string& id, const std::string& name, const std::string& password)
    : id_(id), name_(name), password_(password) {} //构建基类函数
const std::string& Person::getId() const { return id_; }
bool Person::checkPassword(const std::string& password) const { return password == password_; }
std::string Person::info() const { return role() + " 编号: " + id_ + " | 姓名: " + name_; }
std::string Person::record() const { return role() + '\t' + id_ + '\t' + name_ + '\t' + password_; }//写文本
