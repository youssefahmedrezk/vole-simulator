#include "DisplayManager.h"
#include <iostream>
#include <iomanip>
using namespace std;


void DisplayManager ::showMemory(const Memory& mem) const
{
    cout <<setfill('0') <<uppercase <<hex ;
    cout <<"   ";
    for (int col=0; col<=15; ++col)
    {
        cout <<setw(2) <<col <<" ";
    }
    cout <<"\n";

    for (int row=0; row<=15; ++row)
    {
        cout <<setw(2)<< row<<" ";
        for (int col=0; col<=15; ++col)
        {
            int address = row*16 + col;
            cout <<setw(2) <<mem.read(address) <<" ";   
        }

        cout <<"\n";
    }

    cout <<dec<<setfill(' ');
}

void DisplayManager ::showRegisters(const RegisterFile& regs) const
{
    cout <<setfill('0') <<uppercase <<hex ;
    for (int i=0; i<=15; ++i)
    {
        cout <<'R' <<i<<": "
        <<setw(2)<<regs.getRegister(i)<<"\n";        
    }

    cout <<dec <<setfill(' ');
}

void DisplayManager ::showScreen(const Screen& screen) const
{
    const vector <int> & buf = screen.getBuffer();
    
    if (buf.size() == 0)
    {
        cout <<"Screen is empty\n";
        return;
    }

    cout <<setfill('0') <<uppercase <<hex ;
    for (int v : buf)
    {
        cout <<setw(2) <<v<<" ";
        
    }   
    cout <<"\n";
    cout <<dec <<setfill(' ');
}

void DisplayManager ::showPCAndIR(const CPU &cpu) const
{
    cout <<setfill('0') <<uppercase <<hex <<"PC: " <<setw(2) <<cpu.getPC()<<'\n';
    cout <<dec <<setfill(' ');
    cout <<"IR: " <<cpu.getIR()<<'\n';
}

void DisplayManager ::showMachineState(const CPU&cpu, const Memory &mem, const RegisterFile &regs, const Screen &screen) const
{
    cout <<"\nCPU:\n";
    showPCAndIR(cpu);

    cout <<"\nMemory:\n";
    showMemory(mem);

    cout <<"\nRegisters:\n";
    showRegisters(regs);

    cout <<"\nScreen:\n";
    showScreen(screen);
}