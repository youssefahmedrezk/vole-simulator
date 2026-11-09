#include "CPU.h" 
#include <iostream>
#include <cstdio>
#include <string>
using namespace std;
CPU ::CPU () {
    pc = 0;
    ir = "";
    halted = false;
}    
void CPU:: fetch(Memory& memory){
    if(halted)
     return;
    if(!memory.isValidAddress(pc) || !memory.isValidAddress(pc+1)){
        halted = true;
        return;
    }
    int b1 = memory.read(pc);
    int b2 = memory.read(pc+1);
    char buf[5];
    sprintf(buf,"%02X%02X", b1 , b2);
    ir = buf;
    pc = pc +2;
}
bool CPU::decodeAndExecute(Memory& memory, RegisterFile& regFile, ALU& alu, Screen& screen){
    Instruction inst(ir);
    if (!inst.isValid()){
        halted = true;
        return false;
    }
    int op = inst.getOpcode();
    int r = inst.getR();
    int s = inst.getS();
    int t = inst.getT();
    int xy = inst.getXY();
    if(op==1){
        regFile.setRegister(r,memory.read(xy));
    }
    else if (op == 2){
        regFile.setRegister(r,xy);
    }
    else if (op==3){
        int val = regFile.getRegister(r);
        memory.write(xy,val);
        if(xy==0xFF){
            screen.write(val);
        }
    }
    else if (op==4){
        int val = regFile.getRegister(s);
        regFile.setRegister(t,val);
    }
    else if (op==5){
        int res = alu.addTwosComplement(regFile.getRegister(s),regFile.getRegister(t));
        regFile.setRegister(r, res& 0xFF);
    }
    else if (op==6){
        int res = alu.addFloat(regFile.getRegister(s) , regFile.getRegister(t));
        regFile.setRegister(r,res & 0xFF);
    }
    else if (op==7){
        int res = alu.bitOr(regFile.getRegister(s), regFile.getRegister(t));
        regFile.setRegister(r,res);
    }
    else if(op==8){
        int res = alu.bitAnd(regFile.getRegister(s), regFile.getRegister(t));
        regFile.setRegister(r,res);
    }
    else if (op==9){
        int res = alu.bitXor(regFile.getRegister(s),regFile.getRegister(t));
        regFile.setRegister(r,res);
    }
    else if (op==10){
        int res = alu.rotateRight(regFile.getRegister(r),t);
        regFile.setRegister(r,res);
    }
    else if (op==11){
        if(regFile.getRegister(r) == regFile.getRegister(0)){
            pc = xy;
        }
    }
    else if (op==12){
        halted = true;
        return false;
    }
    return true;
}
bool CPU:: step(Memory& memory, RegisterFile& regFile, ALU& alu, Screen& screen){
    if (halted)
      return false;
    fetch(memory);
    if(halted)
      return false;
    return decodeAndExecute(memory,regFile,alu,screen);
}
int CPU ::getPC() const{
    return pc;
}
void CPU::setPC(int newPC){
    pc = newPC;
}
string CPU ::getIR() const{
    return ir;
}
bool CPU::isHalted() const{
    return halted;
}
void CPU ::setHalted(bool h){
    halted = h;
}
void CPU ::reset(){
    pc = 0;
    ir ="";
    halted = false;
}
