#include "RegisterFile.h"
#include <iostream>

using namespace std;

RegisterFile::RegisterFile()
{
    reset();
}

int RegisterFile::getRegister(int id) const
{
    if (isValidId(id))
    {
        return registers[id];
    }

    cout << "Error";
    return -1;
}

void RegisterFile::setRegister(int id, int value)
{
    if (isValidId(id))
    {
        registers[id] = value;
    }
    else
    {
        cout << "Error";
    }
}

void RegisterFile::reset()
{
    for (int i = 0; i < 16; i++)
    {
        registers[i] = 0;
    }
}

bool RegisterFile::isValidId(int id) const
{
    return id >= 0 && id < 16;
}