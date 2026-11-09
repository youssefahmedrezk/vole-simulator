#ifndef Instruction_H
#define Instruction_H
#include <string>
class Instruction{
    private:
    int op;
    int R;
    int S;
    int T;
    int XY;
    bool valid;
    std :: string text;
    int ToNum(char c);
    public:
    Instruction (std::string hex4);
    bool isValid() const;
    int getOpcode() const;
    int getR() const;
    int getS() const;
    int getT() const;
    int getXY() const;

};
#endif
