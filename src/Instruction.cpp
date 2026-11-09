#include "Instruction.h"
#include <string>
using namespace std;
int Instruction :: ToNum(char c) {
    if (c >= '0' && c<= '9')
    return c - '0';
    if (c >= 'A' && c <= 'F')
    return c - 'A' + 10 ;
    if(c >= 'a' && c <= 'f')
    return c - 'a' +10;
    return 0;

}
Instruction :: Instruction (string hex4){
    text = hex4;
    valid = true;
    if (hex4.length () !=4){
        valid = false;
        op = 0;
        R = S = T = XY =0;
    }
    else{
        op = ToNum (hex4[0]);
        R = ToNum (hex4[1]);
        S = ToNum (hex4[2]);
        T = ToNum (hex4[3]);
        XY = ( S* 16) +T ;
    }
}
bool Instruction :: isValid() const {
    if ( valid == false) 
    return false;
    if ( op < 1 || op > 12)
    return false;
    if ( op == 10 && S != 0)
    return false;
    if(op == 12 &&  text != "c000" && text != "C000")
    return false;
    if (op == 4 && R != 0)
    return false;
    return true;
}
int Instruction :: getOpcode() const {
    return op;
}
int Instruction :: getR() const {
    return R;
}
int Instruction :: getS() const {
    return S;
}
int Instruction :: getT() const {
    return T;
}
int Instruction :: getXY() const {
    return XY;
}
