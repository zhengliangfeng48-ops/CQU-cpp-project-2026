#include "Franction.h"
#include "InvalidInput.h"

int main(){
    try{
        Fraction f1,f2;
        cin>>f1;
        cout<<f1<<endl;
    }catch(InvalidInput ii){
        cout<<ii.msg<<endl;
    }
}