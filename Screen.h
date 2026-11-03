#ifndef SCREEN_H
#define SCREEN_H

#include <vector>

class Screen
{
private:
    std::vector<int> buffer;

public:
    void write(int value);
    const std::vector<int>& getBuffer() const;
    void clear();
};

#endif