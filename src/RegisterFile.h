#ifndef REGISTERFILE_H
#define REGISTERFILE_H

class RegisterFile
{
private:
    int registers[16];

public:
    RegisterFile();

    int getRegister(int id) const;
    void setRegister(int id, int value);
    void reset();
    bool isValidId(int id) const;
};

#endif