#ifndef PEOPLE_H
#define PEOPLE_H
#include "Person.h"
#include <memory>
#include <string>
#include <vector>

using PersonList = std::vector<std::unique_ptr<Person>>;//保存用户信息

PersonList loadPeople(const std::string& filename);                 
void savePeople(const PersonList& people, const std::string& filename);
#endif
