#ifndef ALU_H
#define ALU_H

class ALU
{
public:
    int bitAnd(int a, int b);
    int bitOr(int a, int b);
    int bitXor(int a, int b);

    int rotateRight(int value, int steps);

    int addTwosComplement(int a, int b);
    int addFloat(int a, int b);
};

#endif