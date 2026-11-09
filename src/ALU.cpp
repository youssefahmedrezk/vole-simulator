#include "ALU.h"

int ALU::bitAnd(int a, int b)
{
    return a & b;
}

int ALU::bitOr(int a, int b)
{
    return a | b;
}

int ALU::bitXor(int a, int b)
{
    return a ^ b;
}

int ALU::rotateRight(int value, int steps)
{
    for (int i = 0; i < steps; i++)
    {
        int lastBit = value & 1;
        value = value >> 1;
        lastBit = lastBit << 7;
        value = value | lastBit;
    }

    return value & 255;
}

int ALU::addTwosComplement(int a, int b)
{
    return a + b;
}

int ALU::addFloat(int a, int b)
{
    int sign_a = (a >> 7) & 1;
    int sign_b = (b >> 7) & 1;

    int exp_a = ((a >> 4) & 7) - 4;
    int exp_b = ((b >> 4) & 7) - 4;

    int man_a = a & 15;
    int man_b = b & 15;

    if (sign_a == 1)
    {
        man_a = -man_a;
    }

    if (sign_b == 1)
    {
        man_b = -man_b;
    }

    while (exp_a > exp_b)
    {
        man_b >>= 1;
        exp_b++;
    }

    while (exp_b > exp_a)
    {
        man_a >>= 1;
        exp_a++;
    }

    int mantissa_result = man_a + man_b;
    int exponent_result = exp_a;

    int sign_result = 0;

    if (mantissa_result < 0)
    {
        sign_result = 1;
        mantissa_result = -mantissa_result;
    }

    while (mantissa_result > 15)
    {
        mantissa_result >>= 1;
        exponent_result++;
    }

    int exponent_stored = exponent_result + 4;

    int result =
        (sign_result << 7) |
        ((exponent_stored & 7) << 4) |
        (mantissa_result & 15);

    return result;
}