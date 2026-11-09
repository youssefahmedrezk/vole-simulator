#include "SimulatorController.h"

void SimulatorController::start() {
    while (true) {
        MenuChoice choice = menu.PromptMenu();
        switch (choice) {
            case LOAD_PROGRAM:
                loadProgramWorkflow();
                break;
            case EDIT_MEMORY:
                editMemoryWorkflow();
                break;
            case EDIT_REGISTER:
                editRegisterWorkflow();
                break;
            case RUN_PROGRAM: {
                RunMode runMode = menu.PromptRunMode();
                if (runMode == RUN_ALL) {
                    runAll();
                } else {
                    runStepByStep();
                }
                break;
            }
            case SHOW_STATE:
                displayManager.showMachineState(cpu, memory, registerFile, screen);
                menu.WaitForEnter();
                break;    
            case EXIT:
                return;
        }
    }
}
void SimulatorController::loadProgramWorkflow() {
    std::pair<std::string, int> input = menu.PromptLoadProgram();
    std::string path = input.first;
    int startAddr = input.second;
    cpu.reset();
    LoadResult result = programLoader.loadProgram(path, startAddr, memory);
    if (!result.success) {
        menu.ShowMessage("Error loading program: " + result.errorMessage);
    } else {
        cpu.setPC(startAddr);
        menu.ShowMessage("Program loaded successfully. Instructions loaded: " + std::to_string(result.instructionCount));
    }
}
void SimulatorController::editMemoryWorkflow() {
    std::pair<int, int> input = menu.PromptOverwriteMemory();
    int address = input.first;
    int value = input.second;
    memory.write(address, value);
}
void SimulatorController::editRegisterWorkflow() {
    std::pair<int, int> input = menu.PromptOverwriteRegister();
    int regId = input.first;
    int value = input.second;
    registerFile.setRegister(regId, value);
}
void SimulatorController::runStepByStep() {
    if(cpu.isHalted()){
        menu.ShowMessage("There is no program loaded or the program has already halted. Please load a program first.");
        return;
    }
    while (!cpu.isHalted())
    {
        cpu.step(memory, registerFile, alu, screen);
        displayManager.showMachineState(cpu, memory, registerFile, screen);
        if (cpu.isHalted()) {
            menu.ShowMessage("Program halted.");
            break;
        }
        menu.WaitForEnter();
    }
    restartOrExit();
}
void SimulatorController::runAll() {
    if(cpu.isHalted()){
        menu.ShowMessage("There is no program loaded or the program has already halted. Please load a program first.");
        return;
    }
    int steps = 0;
    while (!cpu.isHalted() && steps < MAX_STEPS) {
        cpu.step(memory, registerFile, alu, screen);
        steps++;
    }
    displayManager.showMachineState(cpu, memory, registerFile, screen);
    if (cpu.isHalted()) {
        menu.ShowMessage("Program halted after " + std::to_string(steps) + " steps.");
        restartOrExit();
    } else {
        menu.ShowMessage("Maximum steps reached (" + std::to_string(MAX_STEPS) + ").");
        restartOrExit();
    }
}
void SimulatorController::resetMachine() {
    cpu.reset();
    memory.reset();
    registerFile.reset();
    screen.clear();
}
void SimulatorController::restartOrExit() {
    bool wantExit = menu.PromptExitOrReload();
    if (!wantExit) {
        resetMachine();
        loadProgramWorkflow();
    }
}