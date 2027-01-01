#ifndef FranctionCalculator_h
#define FranctionCalculator_h

#include "Franction.h"
#include<string>

class FranctionCalculator{
public:
    FranctionCalculator(){}

    void clear(){
        system("clear");
    }

    void pause(){
        cout<<"输入回车键继续\n";
        string s;
        cin>>s;
    }

    void showMainMenu(){
        cout<<"请选择功能（键入1或者2）：\n";
        cout<<"1.分数计算\n";
        cout<<"2.分数排序\n";
    }

    void fractionCalculate(){
        cout<<"请输入分数计算式（如1/2+1/3回车），输入#号键返回上一层目录：\n";
        string s;
        cin>>s;

    }

    void fractionSort(){
        cout<<"请输入一组分数，用逗号隔开，如需由小到大排序用符号<结尾，"
            <<"由大到小排序用符号>结尾（如1/2,1/4,3/5<回车），输入#号键返回上一层目录：\n";
        string s;
        cin>>s;

    }

};

#endif