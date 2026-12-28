#include "Administrator.h"

Administrator::Administrator(const std::string& id, const std::string& name, const std::string& password)
    : Person(id, name, password) {}
std::string Administrator::role() const { return "管理员"; }
bool Administrator::addBook(Library& library, std::unique_ptr<Book> book) { return library.addBook(std::move(book)); }
bool Administrator::removeBook(Library& library, const std::string& bookId) { return library.removeBook(bookId); }
