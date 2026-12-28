#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H
#include "People.h"
#include <QDialog>
#include <QLineEdit>

// 登录页面：账号密码匹配 people 中的某个人员，成功后 user() 返回该人员
class LoginDialog : public QDialog {
    const PersonList& people_;
    QLineEdit* idEdit_;
    QLineEdit* pwdEdit_;
    Person* user_ = nullptr;
public:
    explicit LoginDialog(const PersonList& people);
    Person* user() const;
};
#endif
