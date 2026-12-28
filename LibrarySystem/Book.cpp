#include "Book.h"

Book::Book(const std::string& id, const std::string& title, const std::string& author)
    : id_(id), title_(title), author_(author) {}//构建基类函数
const std::string& Book::getId() const { return id_; }
const std::string& Book::getBorrower() const { return borrower_; }
bool Book::isAvailable() const { return borrower_.empty(); }
void Book::setBorrower(const std::string& borrower) { borrower_ = borrower; }
std::string Book::info() const {
    std::string state = isAvailable() ? "可借" : "已借出(" + borrower_ + ")";
    return "[" + category() + "] " + id_ + " | " + title_ + " | " + author_ + " | " +
           extraName() + ": " + extra() + " | " + state;
}//以上公共部分由基类直接输出，不同部分由子类调用虚函数输出
std::string Book::record() const {
    return category() + '\t' + id_ + '\t' + title_ + '\t' + author_ + '\t' + extra() + '\t' + borrower_;
}//写文本

Novel::Novel(const std::string& id, const std::string& title, const std::string& author, const std::string& genre)
    : Book(id, title, author), genre_(genre) {}
std::string Novel::category() const { return "小说"; }
std::string Novel::extraName() const { return "小说类型"; }
std::string Novel::extra() const { return genre_; }

Textbook::Textbook(const std::string& id, const std::string& title, const std::string& author, const std::string& major)
    : Book(id, title, author), major_(major) {}
std::string Textbook::category() const { return "教材"; }
std::string Textbook::extraName() const { return "适用专业"; }
std::string Textbook::extra() const { return major_; }

Journal::Journal(const std::string& id, const std::string& title, const std::string& author, const std::string& issue)
    : Book(id, title, author), issue_(issue) {}
std::string Journal::category() const { return "期刊"; }
std::string Journal::extraName() const { return "发行期数"; }
std::string Journal::extra() const { return issue_; }//以上三项各自构建了子类函数

std::unique_ptr<Book> makeBook(const std::string& category, const std::string& id,
                               const std::string& title, const std::string& author, const std::string& extra) {
    if (category == "教材") return std::make_unique<Textbook>(id, title, author, extra);
    if (category == "期刊") return std::make_unique<Journal>(id, title, author, extra);
    return std::make_unique<Novel>(id, title, author, extra);//向上转型
}
