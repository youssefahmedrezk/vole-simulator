#include "ProgramLoader.h"
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include "Instruction.h"
using namespace std;


void removeBOM(string& line)
{
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF)
    {
        line.erase(0, 3);
    }
}


LoadResult ProgramLoader :: loadProgram(const std :: string &path, int startAddr, Memory &mem)
{
    if (!isValidStartAddress(startAddr))
    {
        LoadResult result;
        result.errorMessage = "Error for start Address";
        return result;
    }

    ifstream inFile(path);
    if (!inFile)
    {
        LoadResult result;
        result.errorMessage = "Error for opening file";
        return result;
    }

    

    string line;
    vector <string> validInstruction; // store valid instruction code in vector
    int lineNumber=0;
    while(getline(inFile, line))
    {
        lineNumber++;
        if (lineNumber == 1)
        {
            removeBOM(line);
        }
        string instruct = stripComments(line);
        


        if (instruct == "")
        {
            continue;
        }

        if (instruct.size() != 4)
        {
            LoadResult result;
            result.errorMessage = "Error in file in line: " + to_string(lineNumber);
            return result;
        }

        
        for (size_t i=0; i<instruct.size(); ++i)
        {
            instruct[i] = toupper(instruct[i]);
            if (!isxdigit(instruct[i]))
            {
                LoadResult result;
                result.errorMessage = "Error for hex number, pls check your file in line: " + to_string(lineNumber);
                return result;
            }

        }
        
        Instruction inst(instruct);
        if (!inst.isValid())
        {
            LoadResult result;
            result.errorMessage = "Error instruction is not Valid in line: " + to_string(lineNumber);
            return result;
        }
        
        validInstruction.push_back(instruct);
    }

    
    int cellsNeeded = validInstruction.size() *2;
    int lastAddr = startAddr + cellsNeeded -1;
    
    if (lastAddr >= 255)
    {
        LoadResult result;
        result.errorMessage = "Error out of memory";
        return result;
    }

    int currentAddr = startAddr;
    for (size_t i=0; i<validInstruction.size(); ++i)
    {
        string instruct = validInstruction[i];
        
        string firstByte = instruct.substr(0,2);
        int value1 = stoi(firstByte, nullptr, 16); 

        string secondByte = instruct.substr(2,2);
        int value2 = stoi(secondByte, nullptr, 16);

        mem.write(currentAddr, value1);
        mem.write(currentAddr+1, value2);

        currentAddr += 2;
    }

    LoadResult result;
    result.success = true;
    result.instructionCount = validInstruction.size();
    return result;
}

bool ProgramLoader ::isValidStartAddress(int startAddr) const
{
    if (startAddr % 2 == 0 && startAddr >=0 && startAddr <=255)
        return true;

    return false;
    
}


string ProgramLoader ::stripComments(const std:: string &line) const
{
    size_t pos = line.find_first_not_of("  \t\r");

    if (pos == string ::npos || line[pos] == ';')
        return "";
    
    return line.substr(pos, 4);
}

