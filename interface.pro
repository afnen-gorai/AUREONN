QT += core gui widgets sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Tu peux rendre ton code incompatible avec les API dépréciées si besoin
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

SOURCES += \
    client.cpp \
    connection.cpp \
    main.cpp

HEADERS += \
    client.h \
    connection.h

FORMS += \
    client.ui

# Règles de déploiement
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Activer la console sous Windows (utile pour qDebug)
CONFIG += console
