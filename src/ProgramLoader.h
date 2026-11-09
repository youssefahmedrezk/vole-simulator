#ifndef PROGRAMLOADER_H
#define PROGRAMLOADER_H

#include <string>
#include "Memory.h"
#include "RegisterFile.h"
#include "Screen.h"

struct LoadResult
{
    bool success = 0;
    int instructionCount =0;
    std :: string errorMessage;
};



class ProgramLoader
{
    private:
        std:: string stripComments(const std:: string &line) const;
    
    public:
        LoadResult loadProgram(const std :: string &path, int startAddr, Memory &mem);
        bool isValidStartAddress(int startAddr) const;
};

#endif
