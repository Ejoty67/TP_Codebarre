
QT += core gui widgets printsupport

CONFIG += c++17

TEMPLATE = app
TARGET = codebarre.pro

SOURCES += \
    main.cpp \
    mydialog.cpp \
    generateurcodebarre.cpp

HEADERS += \
    mydialog.h \
    generateurcodebarre.h

INCLUDEPATH += .
