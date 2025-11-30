QT += core gui widgets sql network printsupport multimedia

TARGET = integration
TEMPLATE = app

CONFIG += c++11

SOURCES += \
    fournisseurmanager.cpp \
    main.cpp \
    clientmanager.cpp \
    employesmanager.cpp \
    connection.cpp \
    mainwindow.cpp \
    objetmanager.cpp \
    pannemanager.cpp \
    piecemanager.cpp

HEADERS += \
    clientmanager.h \
    connection.h \
    employesmanager.h \
    fournisseurmanager.h \
    mainwindow.h \
    objetmanager.h \
    pannemanager.h \
    piecemanager.h

FORMS += mainwindow.ui

# Pour QZXing (optionnel)
# LIBS += -lQZXing

win32: CONFIG += console
