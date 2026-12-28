#ifndef BOOK_H
#define BOOK_H
#include <memory>
#include <string>

class Book {
    std::string id_, title_, author_;
    std::string borrower_;  
public:
    Book(const std::string& id, const std::string& title, const std::string& author);
    virtual ~Book() = default;
    virtual std::string category() const = 0;  //判断类别
    virtual std::string extraName() const = 0; //新增加的属性
    virtual std::string extra() const = 0;      //新增属性的值
    const std::string& getId() const;
    const std::string& getBorrower() const;
    bool isAvailable() const;
    void setBorrower(const std::string& borrower);
    std::string info() const;
    std::string record() const;                 
};

class Novel : public Book {                     
    std::string genre_;
public:
    Novel(const std::string& id, const std::string& title, const std::string& author, const std::string& genre);
    std::string category() const override;
    std::string extraName() const override;
    std::string extra() const override;
};

class Textbook : public Book {                
    std::string major_;
public:
    Textbook(const std::string& id, const std::string& title, const std::string& author, const std::string& major);
    std::string category() const override;
    std::string extraName() const override;
    std::string extra() const override;
};

class Journal : public Book {                
    std::string issue_;
public:
    Journal(const std::string& id, const std::string& title, const std::string& author, const std::string& issue);
    std::string category() const override;
    std::string extraName() const override;
    std::string extra() const override;
};

std::unique_ptr<Book> makeBook(const std::string& category, const std::string& id,
                               const std::string& title, const std::string& author, const std::string& extra);
#endif
