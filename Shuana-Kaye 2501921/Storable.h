#ifndef STORABLE_H
#define STORABLE_H
#include <iostream>
#include <string>
using namespace std;
class Storable {
public:
    virtual ~Storable() {}
    virtual string toRecord() = 0;
    virtual void fromRecord() = 0;
};

#endif