#ifndef InvalidInput_h
#define InvalidInput_h

#include<string>
using namespace std;

class InvalidInput{
public:
    InvalidInput(string s):msg(s){}

    string msg;
};

#endif