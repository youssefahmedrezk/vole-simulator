#ifndef SIMULATORCONTROLLER_H
#define SIMULATORCONTROLLER_H
#include "RegisterFile.h"
#include "Memory.h"
#include "Menu.h"
#include "ProgramLoader.h"
#include "Screen.h"
#include "CPU.h"
#include "DisplayManager.h"
#include "ALU.h"


class SimulatorController{
private:
    RegisterFile registerFile;
    Memory memory;
    Menu menu;
    ProgramLoader programLoader;
    Screen screen;
    CPU cpu;
    DisplayManager displayManager;
    ALU alu;
    static constexpr int  MAX_STEPS = 1000;
public:
    void start();
    void loadProgramWorkflow();
    void editMemoryWorkflow();
    void editRegisterWorkflow();
    void runStepByStep();
    void runAll();
    void restartOrExit();
    void resetMachine(); 
};

#endif