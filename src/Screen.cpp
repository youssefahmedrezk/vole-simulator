#include "Screen.h"

void Screen::write(int value)
{
    buffer.push_back(value);
}

const std::vector<int>& Screen::getBuffer() const
{
    return buffer;
}

void Screen::clear()
{
    buffer.clear();
}