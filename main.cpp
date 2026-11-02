#include <iostream>
#include <vector>
using namespace std;

class Memory
{
private:
    int address[256];

public:
    Memory()
    {
        reset();
    }

    int read(int addressNumber) const
    {
        if (isValidAddress(addressNumber))
        {
            return address[addressNumber];
        }

        cout << "Error";
        return -1;
    }

    void write(int addressNumber, int value)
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

    void reset()
    {
        for (int i = 0; i < 256; i++)
        {
            address[i] = 0;
        }
    }

    bool isValidAddress(int addressNumber) const
    {
        return addressNumber >= 0 && addressNumber < 256;
    }
};

class RegisterFile
{
private:
    int registers[16];

public:
    RegisterFile()
    {
        reset();
    }

    int getRegister(int id) const
    {
        if (isValidId(id))
        {
            return registers[id];
        }

        cout << "Error";
        return -1;
    }

    void setRegister(int id, int value)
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

    void reset()
    {
        for (int i = 0; i < 16; i++)
        {
            registers[i] = 0;
        }
    }

    bool isValidId(int id) const
    {
        return id >= 0 && id < 16;
    }
};

class Screen
{
private:
    vector<int> buffer;

public:
    void write(int value)
    {
        buffer.push_back(value);
    }

    const vector<int>& getBuffer() const
    {
        return buffer;
    }

    void clear()
    {
        buffer.clear();
    }
};
