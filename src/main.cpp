#include "Franction.h"
#include "FranctionCalculator.h"
#include "InvalidInput.h"

int main(){
    FranctionCalculator fc;

    while(true){
        fc.clear();
        fc.showMainMenu();
        char opt;
        cin>>opt;
        fc.clear();

        if(opt == '1'){
            fc.fractionCalculate();
        }else if(opt == '2'){
            fc.fractionSort();
        }else{
            cout<<"请输入 1 或者 2\n";
            fc.pause();
        }
    }
}