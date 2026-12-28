#include "MainWindow.h"
#include "Administrator.h"
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(Library& library, Person* user) : library_(library), user_(user) {
    setWindowTitle("校园图书馆");
    resize(560, 420);
    infoLabel_ = new QLabel;
    auto* searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("输入图书编号快速定位，如 B002");
    list_ = new QListWidget;
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(infoLabel_);
    layout->addWidget(searchEdit);
    layout->addWidget(list_);

    // 快速定位：选中并滚动到第一本编号以输入内容开头的图书（不区分大小写）
    connect(searchEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        int row = -1;
        const auto& books = library_.books();
        for (int i = 0; !text.isEmpty() && i < static_cast<int>(books.size()); ++i) {
            if (QString::fromStdString(books[i]->getId()).startsWith(text, Qt::CaseInsensitive)) {
                row = i;
                break;
            }
        }
        list_->setCurrentRow(row);
    });

    if (auto* student = dynamic_cast<Student*>(user)) {
        auto* borrowBtn = new QPushButton("借阅选中图书");
        auto* returnBtn = new QPushButton("归还选中图书");
        layout->addWidget(borrowBtn);
        layout->addWidget(returnBtn);
        auto act = [this, student](bool borrow) {
            const Book* book = selectedBook();
            if (!book) return;
            std::string id = book->getId();
            bool ok = borrow ? library_.borrowBook(id, *student) : library_.returnBook(id, *student);
            QString fail = borrow ? "借阅失败：已借满3本或该书已被借出" : "归还失败：你没有借这本书";
            QMessageBox::information(this, "结果", ok ? QString("操作成功") : fail);
            refresh();
        };
        connect(borrowBtn, &QPushButton::clicked, this, [act] { act(true); });
        connect(returnBtn, &QPushButton::clicked, this, [act] { act(false); });
    }

    if (auto* admin = dynamic_cast<Administrator*>(user)) {
        auto* addBtn = new QPushButton("添加图书");
        auto* removeBtn = new QPushButton("删除选中图书");
        layout->addWidget(addBtn);
        layout->addWidget(removeBtn);
        connect(addBtn, &QPushButton::clicked, this, [this, admin] {
            bool ok = false;
            QString category = QInputDialog::getItem(this, "添加图书", "类别:", QStringList{"教材", "小说", "期刊"}, 0, false, &ok);
            if (!ok) return;
            QString id = QInputDialog::getText(this, "添加图书", "书号:");
            QString title = QInputDialog::getText(this, "添加图书", "书名:");
            QString author = QInputDialog::getText(this, "添加图书", "作者:");
            // 新增属性的名称由派生类决定（小说类型 / 适用专业 / 发行期数）
            QString label = QString::fromStdString(makeBook(category.toStdString(), "", "", "", "")->extraName());
            QString extra = QInputDialog::getText(this, "添加图书", label + ":");
            if (id.isEmpty() || title.isEmpty() || author.isEmpty() || extra.isEmpty()) return;
            ok = admin->addBook(library_, makeBook(category.toStdString(), id.toStdString(), title.toStdString(),
                                                   author.toStdString(), extra.toStdString()));
            QMessageBox::information(this, "结果", ok ? "添加成功" : "编号重复，添加失败");
            refresh();
        });
        connect(removeBtn, &QPushButton::clicked, this, [this, admin] {
            const Book* book = selectedBook();
            if (!book) return;
            std::string id = book->getId();
            if (QMessageBox::question(this, "删除图书", "确定删除 " + QString::fromStdString(id) + " 吗？") != QMessageBox::Yes)
                return;
            bool ok = admin->removeBook(library_, id);
            QMessageBox::information(this, "结果", ok ? "删除成功" : "删除失败：该书已被借出");
            refresh();
        });
    }

    auto* logoutBtn = new QPushButton("退出登录");
    layout->addWidget(logoutBtn);
    connect(logoutBtn, &QPushButton::clicked, this, &QDialog::accept);
    refresh();
}

const Book* MainWindow::selectedBook() {
    int row = list_->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选中一本图书");
        return nullptr;
    }
    return library_.books()[row].get();
}

void MainWindow::refresh() {
    infoLabel_->setText(QString::fromStdString(user_->info()));   // 多态：学生/管理员显示内容不同
    int row = list_->currentRow(); 
    list_->clear();
    for (const auto& b : library_.books()) list_->addItem(QString::fromStdString(b->info()));
    list_->setCurrentRow(row);
}
