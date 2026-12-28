#include "People.h"
#include "Administrator.h"
#include "Student.h"
#include <fstream>

PersonList loadPeople(const std::string& filename) {
    PersonList people;
    std::ifstream in(filename);
    std::string role, id, name, password;
    while (std::getline(in, role, '\t') && std::getline(in, id, '\t') &&
           std::getline(in, name, '\t') && std::getline(in, password)) {
        if (role == "管理员") people.push_back(std::make_unique<Administrator>(id, name, password));
        else people.push_back(std::make_unique<Student>(id, name, password));//向上转型，切换成派生类对象，继承基类数据
    }
    return people;
}//读取用户帐密

void savePeople(const PersonList& people, const std::string& filename) {
    std::ofstream out(filename);
    for (const auto& p : people) out << p->record() << '\n';
}//保存用户
