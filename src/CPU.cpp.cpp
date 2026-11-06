#include "CPU.h"
#include <iostream>
#include <cstdio>
#include <string>
using namespace std;
CPU :: CPU() {
    pc = 0;
    ir = ""; 
    halted = false;
}
void CPU :: fetch (Memory& memory) {
    if(halted)
    return;
    string b1 = memory.read(pc);
    string b2 = memory.read(pc + 1);
    int N1= stoi(b1,nullptr,16);
    int N2= stoi(b2,nullptr,16);
    char buf[5];
    sprintf(buf, "%02X%02X", N1,N2);
    ir = buf;
    pc = pc + 2;

}
bool CPU :: decodeAndExecute (Memory& memory,RegisterFile& regFile, ALU& alu, Screen& screen){
    Instruction inst(ir);
    if (!inst.isValid()){
        halted = true;
        return false;
    }
    int  op = inst.getOpcode();
    int r = inst.getR();
    int s = inst.getS();
    int t = inst.getT();
    int xy = inst.getXY();
    if(op == 1){
        string val = memory.read(xy);
        regFile.setRegister(r, val);
    }
    else if (op ==2){
        char hexchars[] = "0123456789ABCDEF"
        string val = "";
        val += hexchars[ xy /16];
        val += hexchars[xy % 16];
        regFile.setRegister(r,val);
    }
    else if(op == 3){
        string val = regFile.getRegister(r);
        memory.write(xy, val);
        if ( xy == 255 || xy == 0xFF){
            screen.write(val);
        }
    }
    else if (op == 4) {
        string val = regFile.getRegister(s);
        regFile.setRegister(t , val);
    }
    else if (op == 5){
        int valS = regFile.getRegister(s);
        int valT = regFile.getRegister(t);
        regFile.setRegister(r,valS + valT);
    }
    else if (op == 11){
        if (regFile.getRegister(r) == regFile.getRegister(0)){
            pc = xy;
        }
    }
    else if (op == 12){
        if (ir == "c000" || ir == "C000"){
            halted = true;
        }
    }
    return true;
}
bool CPU :: step(Memory& memory, RegisterFile& regFile, ALU& alu, Screen& screen){
    if (halted) 
    return false;
    fetch(memory);
    return decodeAndExecute(memory,regFile,alu,screen);
}
int CPU :: getPC() const{
    return pc;
}
void CPU :: setPC (int newPC){
    pc = newPC;
}
string CPU :: getIR () const{
    return ir;
}
bool CPU :: isHalted () const{
    return halted;
}
void CPU :: setHalted(bool h){
    halted = h;  
}
void CPU :: reset() {
    pc = 0;
    ir="";
    halted =false;
}
