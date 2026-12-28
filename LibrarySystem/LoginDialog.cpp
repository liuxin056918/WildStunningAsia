#include "LoginDialog.h"
#include "FindById.h"
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(const PersonList& people) : people_(people) {
    setWindowTitle("图书馆借阅系统 - 登录");
    idEdit_ = new QLineEdit;
    idEdit_->setPlaceholderText("账号");
    pwdEdit_ = new QLineEdit;
    pwdEdit_->setPlaceholderText("密码");
    pwdEdit_->setEchoMode(QLineEdit::Password);
    auto* loginBtn = new QPushButton("登录");

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(idEdit_);
    layout->addWidget(pwdEdit_);
    layout->addWidget(loginBtn);

    connect(loginBtn, &QPushButton::clicked, this, [this] {
        Person* p = findById(people_, idEdit_->text().toStdString());   // 模板函数
        if (p && p->checkPassword(pwdEdit_->text().toStdString())) {
            user_ = p;
            accept();
            return;
        }
        QMessageBox::warning(this, "登录失败", "账号或密码错误");
        pwdEdit_->clear();
    });
}

Person* LoginDialog::user() const { return user_; }
