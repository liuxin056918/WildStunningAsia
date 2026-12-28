cmake_minimum_required(VERSION 3.16)
project(LibrarySystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/utf-8)   # 源文件含中文，按 UTF-8 编译
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(LibrarySystem main.cpp Person.cpp People.cpp Student.cpp Administrator.cpp
               Book.cpp Library.cpp LoginDialog.cpp MainWindow.cpp)
target_link_libraries(LibrarySystem PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

