#include "Menu.h"
#include <iostream>

MenuChoice Menu::PromptMenu(){
    int choice;
    while(true){
        std::cout << "Please select an option:" << std::endl;
        std::cout << "0. Load Program" << std::endl;
        std::cout << "1. Edit Memory" << std::endl;
        std::cout << "2. Edit Register" << std::endl;
        std::cout << "3. Run Program" << std::endl;
        std::cout << "4. Show State" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cin >> choice;

        if(std::cin.fail() || choice < 0 || choice > 5){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter a number between 0 and 5." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            switch(choice){
                    case 0: return LOAD_PROGRAM;
                    case 1: return EDIT_MEMORY;
                    case 2: return EDIT_REGISTER;
                    case 3: return RUN_PROGRAM;
                    case 4: return SHOW_STATE;
                    case 5: return EXIT;
            }      
        }
    }
}
RunMode Menu::PromptRunMode(){
    int choice;
    while(true){
        std::cout << "Please select a run mode:" << std::endl;
        std::cout << "0. Run All" << std::endl;
        std::cout << "1. Step by Step" << std::endl;
        std::cin >> choice;
        if(std::cin.fail() || choice < 0 || choice > 1){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter 0 or 1." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            if(choice ==0){
                return RUN_ALL;
            }
            else{
                return STEP_BY_STEP;
            }
        }
    }
}
std::pair<std::string, int> Menu::PromptLoadProgram(){
    std::string filename;
    int address;
    while(true){
        std::cout << "Enter the filename to load: ";
        std::getline(std::cin, filename);
        if(filename.empty()){
            std::cout << "Filename cannot be empty. Please try again." << std::endl;
            continue;
        }
        else{
            break;
        }        
    }
    while(true){
        std::cout << "Enter the starting address (00-FF): ";
        std::cin >> std::hex >> address;
        std::cin >> std::dec;
        if(std::cin.fail()|| address < 0 || address > 255 || address % 2 != 0){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter an address between 00 and FE, and must be even." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            return {filename, address};
        }
    }
}
std::pair<int, int> Menu::PromptOverwriteMemory(){
    int address, value;
    while(true){
        std::cout << "Enter the memory address to overwrite (00-FF): ";
        std::cin >> std::hex >> address;
        std::cin >> std::dec;
        if(std::cin.fail()|| address < 0 || address > 255){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter an address between 00 and FF." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            break;
        }
    }
    while(true){
        std::cout << "Enter the value to write (00-FF): ";
        std::cin >> std::hex >> value;
        std::cin >> std::dec;
        if(std::cin.fail()|| value < 0 || value > 255){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter a value between 00 and FF." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            return {address, value};
        }
    }
}
std::pair<int, int> Menu::PromptOverwriteRegister(){
    int number, value;
    while(true){
        std::cout << "Enter the register number to overwrite (0-F): ";
        std::cin >> std::hex >> number;
        std::cin >> std::dec;
        if(std::cin.fail()|| number < 0 || number > 15){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter a number between 0 and F." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            break;
        }
    }
    while(true){
        std::cout << "Enter the value to write (00-FF): ";
        std::cin >> std::hex >> value;
        std::cin >> std::dec;
        if(std::cin.fail()|| value < 0 || value > 255){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter a value between 00 and FF." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            return {number, value};
        }
    }
}
bool Menu::PromptExitOrReload(){
    int choice;
    while(true){
        std::cout << "Please select an option:" << std::endl;
        std::cout << "0.Load another Program" << std::endl;
        std::cout << "1.Exit" << std::endl;
        std::cin >> choice;
        if(std::cin.fail() || choice < 0 || choice > 1){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter 0 or 1." << std::endl;
        }
        else{
            std::cin.ignore(1000, '\n');
            if(choice == 1){
                return true;
            }
            else{
                return false;
            }
        }
    }
}
void Menu::WaitForEnter(){
    std::cout << "Press Enter to continue...";
    std::cin.ignore(1000, '\n');
}
void Menu::ShowMessage(std::string message){
    std::cout << message << std::endl;
}