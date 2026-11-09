QT += widgets

CONFIG += c++17

HEADERS += \
    ALU.h \
    CPU.h \
    Instruction.h \
    Memory.h \
    ProgramLoader.h \
    RegisterFile.h \
    Screen.h \
    mainwindow.h

SOURCES += \
    main.cpp \
    ALU.cpp \
    CPU.cpp \
    Instruction.cpp \
    Memory.cpp \
    ProgramLoader.cpp \
    RegisterFile.cpp \
    Screen.cpp \
    mainwindow.cpp

FORMS += \
    mainwindow.ui