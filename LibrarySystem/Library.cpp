#include "Library.h"
#include <fstream>
#include <sstream>

bool Library::addBook(std::unique_ptr<Book> book) {
    if (findById(books_, book->getId())) return false;
    books_.push_back(std::move(book));
    return true;
}
bool Library::removeBook(const std::string& bookId) {
    for (auto it = books_.begin(); it != books_.end(); ++it) {
        if ((*it)->getId() == bookId) {
            if (!(*it)->isAvailable()) return false;   
            books_.erase(it);
            return true;
        }
    }
    return false;
}//删除
bool Library::borrowBook(const std::string& bookId, Student& student) {
    Book* b = findById(books_, bookId);
    return b && student.borrow(*b);
}
bool Library::returnBook(const std::string& bookId, Student& student) {
    Book* b = findById(books_, bookId);
    return b && student.giveBack(*b);
}
int Library::borrowedCount(const std::string& readerId) const {
    int n = 0;
    for (const auto& b : books_) if (b->getBorrower() == readerId) ++n;//遍历寻找
    return n;
}
const std::vector<std::unique_ptr<Book>>& Library::books() const { return books_; }
void Library::save(const std::string& filename) const {
    std::ofstream out(filename);
    for (const auto& b : books_) out << b->record() << '\n';
}//保存图书
void Library::load(const std::string& filename) {
    std::ifstream in(filename);
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        std::string category, id, title, author, extra, borrower;
        if (!(std::getline(ss, category, '\t') && std::getline(ss, id, '\t') && std::getline(ss, title, '\t') &&
              std::getline(ss, author, '\t') && std::getline(ss, extra, '\t')))
            continue;                      
        std::getline(ss, borrower);      
        auto book = makeBook(category, id, title, author, extra);
        book->setBorrower(borrower);
        addBook(std::move(book));
    }
}//读取book.txt
