#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "Library.h"
#include "Person.h"
#include <QDialog>
#include <QLabel>
#include <QListWidget>

// 主界面：顶部输入编号可快速定位；学生显示借/还按钮，管理员显示增/删图书按钮
class MainWindow : public QDialog {
    Library& library_;
    Person* user_;
    QLabel* infoLabel_;
    QListWidget* list_;
    void refresh();
    const Book* selectedBook();   // 返回选中的图书，未选中时提示并返回 nullptr
public:
    MainWindow(Library& library, Person* user);
};
#endif
