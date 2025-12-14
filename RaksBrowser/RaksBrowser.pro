############################################################
# Raks Browser v1 – qmake project file
# Qt 6.9.x + WebEngine (MSVC kit)
############################################################

QT += core gui widgets sql network webenginewidgets

CONFIG += c++17
CONFIG += highdpi

TEMPLATE = app
TARGET   = RaksBRv1

SOURCES += \
    main.cpp \
    browserwindow.cpp \
    database.cpp \
    usermanager.cpp \
    logindialog.cpp \
    signupdialog.cpp \
    credentialsdialog.cpp \
    historydialog.cpp \
    mainwindow.cpp \
    webview.cpp

HEADERS += \
    browserwindow.h \
    database.h \
    usermanager.h \
    logindialog.h \
    signupdialog.h \
    credentialsdialog.h \
    historydialog.h \
    mainwindow.h \
    webview.h

FORMS += \
    mainwindow.ui \
    logindialog.ui \
    signupdialog.ui \
    credentialsdialog.ui \
    historydialog.ui

# Add .qrc if you use icons/images
# RESOURCES += resources.qrc

win32 {
    # You can later configure DLL deployment if required
}

############################################################

RESOURCES += \
    resources.qrc
