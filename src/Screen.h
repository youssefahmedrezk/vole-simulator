#ifndef SCREEN_H
#define SCREEN_H

#include <vector>
using namespace std;

class Screen
{
private:
    vector<int> buffer;

public:
    void write(int value);
    const vector<int>& getBuffer() const;
    void clear();
};

#endif
