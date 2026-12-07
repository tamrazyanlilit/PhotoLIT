TEMPLATE = app
TARGET = PhotoLIT

QT += core gui widgets sql svg

INCLUDEPATH += /opt/homebrew/opt/libsodium/include
LIBS += -L/opt/homebrew/opt/libsodium/lib -lsodium

HEADERS += \
    accountmanager.h \
    editingtool.h \
    editorpage.h \
    imagecanvas.h \
    imageinfo.h \
    loginform.h \
    mainwindow.h \
    password.h \
    signupform.h \
    snow.h \
    toolbar.h \
    toolsettingspanel.h \
    welcomewindow.h

SOURCES += \
    accountmanager.cpp \
    editorpage.cpp \
    imagecanvas.cpp \
    imageinfo.cpp \
    loginform.cpp \
    main.cpp \
    mainwindow.cpp \
    password.cpp \
    signupform.cpp \
    snow.cpp \
    toolbar.cpp \
    toolsettingspanel.cpp \
    welcomewindow.cpp
DISTFILES += \
    icons/rotate.svg \
    icons/flip.svg \
    icons/resize.svg \
    icons/adjust.svg \
    icons/grayscale.svg \
    icons/invert.svg \
    icons/sepia.svg \
    icons/pixelate.svg

RESOURCES += \
    resources.qrc