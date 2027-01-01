#include<string>
using namespace std;

class InvalidInput{
public:
    InvalidInput(string s):msg(s){}

    string msg;
};