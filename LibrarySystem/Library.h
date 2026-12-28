#ifndef LIBRARY_H
#define LIBRARY_H
#include "Book.h"
#include "FindById.h"
#include "Student.h"
#include <memory>
#include <string>
#include <vector>

class Library {
    std::vector<std::unique_ptr<Book>> books_;   //保存图书信息
public:
    bool addBook(std::unique_ptr<Book> book);
    bool removeBook(const std::string& bookId);                  
    bool borrowBook(const std::string& bookId, Student& student);  
    bool returnBook(const std::string& bookId, Student& student);
    int borrowedCount(const std::string& readerId) const;
    const std::vector<std::unique_ptr<Book>>& books() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);
};
#endif
