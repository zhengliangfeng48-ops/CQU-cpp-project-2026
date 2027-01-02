#include "Franction.h"
#include "FranctionCalculator.h"

int main(){
    FranctionCalculator fc;

    while(true){
        fc.clear();
        fc.showMainMenu();
        string opt;
        if(!getline(cin, opt)){
            return 0;
        }
        if(!opt.empty() && opt.back() == '\r'){
            opt.pop_back();
        }

        if(opt == "1"){
            fc.fractionCalculate();
        }else if(opt == "2"){
            fc.fractionSort();
        }else{
            cout<<"请输入 1 或者 2\n";
        }
        fc.pause();
    }
}