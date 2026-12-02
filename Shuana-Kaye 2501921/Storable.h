#ifndef STORABLE_H
#define STORABLE_H
#include <iostream>
#include <string>
using namespace std;

//By Shuana-Kaye Perrien 2501921

class Storable {
public:
    virtual ~Storable() {}
    virtual string toRecord() = 0;
    virtual void fromRecord() = 0;
};

#endif