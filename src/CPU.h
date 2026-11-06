#ifndef CPU_H
#define CPU_H
#include "Memory.h"
#include "RegisterFile.h"
#include "Instruction.h"
#include "ALU.h"
#include  "screen.h"
#include <string>
class CPU {
    private:
     int pc;
     std :: string ir;
     bool halted;
    public :
     CPU();
     void fetch(Memory& memory);
     bool decodeAndExecute(Memory& memory, RegisterFile& regFile, ALU& alu, Screen& screen);
     bool step(Memory& memory, RegisterFile& regFile, ALU& alu, Screen& screen);
     int getpc() const;
     void setpc(int newpc);
     std :: string getIR() const;
     bool isHalted() const;
     void setHalted(bool  h);
     void reset();

};
#endif