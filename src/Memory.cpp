#include "Memory.h"
#include <iostream>

using namespace std;

Memory::Memory()
{
    reset();
}

int Memory::read(int addressNumber) const
{
    if (isValidAddress(addressNumber))
    {
        return address[addressNumber];
    }

    cout << "Error";
    return -1;
}

void Memory::write(int addressNumber, int value)
{
    if (isValidAddress(addressNumber))
    {
        address[addressNumber] = value;
    }
    else
    {
        cout << "Error";
    }
}

void Memory::reset()
{
    for (int i = 0; i < 256; i++)
    {
        address[i] = 0;
    }
}

bool Memory::isValidAddress(int addressNumber) const
{
    return addressNumber >= 0 && addressNumber < 256;
}