QT += widgets
CONFIG += c++17
msvc: QMAKE_CXXFLAGS += /utf-8   # 源文件含中文，按 UTF-8 编译

TARGET = LibrarySystem
SOURCES += main.cpp Person.cpp People.cpp Student.cpp Administrator.cpp \
           Book.cpp Library.cpp LoginDialog.cpp MainWindow.cpp
HEADERS += Person.h People.h Student.h Administrator.h Book.h Library.h \
           FindById.h LoginDialog.h MainWindow.h
