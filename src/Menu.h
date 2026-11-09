#ifndef MENU_H
#define MENU_H
#include <string>
#include <utility>

enum MenuChoice{LOAD_PROGRAM, EDIT_MEMORY, EDIT_REGISTER, RUN_PROGRAM, SHOW_STATE, EXIT};
enum RunMode{RUN_ALL, STEP_BY_STEP};

class Menu{
    public:
        MenuChoice PromptMenu();
        RunMode PromptRunMode();
        std::pair<std::string, int> PromptLoadProgram();
        std::pair<int, int> PromptOverwriteMemory();
        std::pair<int, int> PromptOverwriteRegister();
        bool PromptExitOrReload();
        void WaitForEnter();
        void ShowMessage(std::string message);    
};

#endif