#include "Administrator.h"
#include "Library.h"
#include "LoginDialog.h"
#include "MainWindow.h"
#include "People.h"
#include "Student.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    Library library;
    library.load("library.txt");
    if (library.books().empty()) { 
        library.addBook(makeBook("教材", "B001", "C++ Primer", "Stanley Lippman", "计算机"));
        library.addBook(makeBook("教材", "B002", "数据结构", "严蔚敏", "计算机"));
        library.addBook(makeBook("小说", "B003", "活着", "余华", "现实主义"));
        library.addBook(makeBook("期刊", "B004", "计算机学报", "中国计算机学会", "2026年第12期"));
    }

    PersonList people = loadPeople("accounts.txt");
    if (people.empty()) {            
        people.push_back(std::make_unique<Student>("S001", "张同学", "123456"));
        people.push_back(std::make_unique<Administrator>("A001", "王老师", "admin123"));
        savePeople(people, "accounts.txt");
    }
    for (const auto& p : people)   
        if (auto* s = dynamic_cast<Student*>(p.get())) s->setBorrowed(library.borrowedCount(s->getId()));

    while (true) {  
        LoginDialog login(people);
        if (login.exec() != QDialog::Accepted) break;
        MainWindow window(library, login.user());
        window.exec();
        library.save("library.txt");
    }
    return 0;
}
