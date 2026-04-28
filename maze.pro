QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = maze
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    maze.cpp

HEADERS += \
    mainwindow.h \
    maze.h
