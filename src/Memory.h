#ifndef MEMORY_H
#define MEMORY_H

class Memory
{
private:
    int address[256];

public:
    Memory();

    int read(int addressNumber) const;
    void write(int addressNumber, int value);
    void reset();
    bool isValidAddress(int addressNumber) const;
};

#endif