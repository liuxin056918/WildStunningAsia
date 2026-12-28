#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H
#include "Library.h"
#include "Person.h"
#include <memory>

class Administrator : public Person {
public:
    Administrator(const std::string& id, const std::string& name, const std::string& password);
    std::string role() const override;//重写，info（）沿用基类
    bool addBook(Library& library, std::unique_ptr<Book> book);//新增
    bool removeBook(Library& library, const std::string& bookId);//新增
};
#endif
