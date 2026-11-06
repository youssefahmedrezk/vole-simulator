#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H
#include "Memory.h"
#include "RegisterFile.h"
#include "Screen.h"
#include "CPU.h"

class DisplayManager
{
    public: 
        void showMemory(const Memory& mem) const;
        void showRegisters(const RegisterFile& regs) const;
        void showPCAndIR(const CPU &cpu) const;
        void showScreen(const Screen& screen) const;
        void showMachineState(const CPU&cpu, const Memory &mem, const RegisterFile &regs, const Screen &screen) const;
};

#endif