#ifndef FranctionCalculator_h
#define FranctionCalculator_h

#include "Franction.h"
#include "InvalidInput.h"
#include<stack>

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

    void fractionCalculate(){       // 栈
        cout<<"请输入分数计算式（如1/2+1/3回车），输入#号键返回上一层目录：\n";

        try{
            string s;
            cin>>s;
            if(s == "#") return;

            stack<Fraction>fracs;
            stack<char>opts;
            for(char c:s){
                if(c == '('){
                    opts.push('(');
                }else if(c == ')'){
                    while( opts.top() != '('){
                        char opt = opts.top();
                        opts.pop();
                        Fraction f2 = fracs.top();
                        fracs.pop();
                        Fraction f1 = fracs.top();
                        fracs.pop();

                        if(opt == '+'){
                            fracs.push(f1 + f2);
                        }else if(opt == '-'){
                            fracs.push(f1 - f2);
                        }else if(opt == '*'){
                            fracs.push(f1 * f2);
                        }else if(opt == '/'){
                            fracs.push(f1 / f2);
                        }
                    }
                }else if(c == '+'){
                    if(opts.top() == '*' || opts.top() == '/'){
                        while(opts.top() == '*' || opts.top() == '/'){
                            
                        }
                    }
                }
            }

        }catch(InvalidInput ii){
            cout<<ii.msg<<"\n";
        }
    }

    void fractionSort(){
        cout<<"请输入一组分数，用英文逗号隔开，如需由小到大排序用符号<结尾，"
            <<"由大到小排序用符号>结尾（如1/2,1/4,3/5<回车），输入#号键返回上一层目录：\n";

        try{
            vector<Fraction>fracs;
            char split = ',';
            while(split == ','){
                Fraction cur;
                cin>>cur>>split;
                fracs.push_back(cur);
            }
            if(split == '#') return;

            sortFraction(fracs);
            int n = fracs.size();
            int beg, end, step;
            if(split == '<'){
                beg = 0, end = n, step = 1;
            }else if(split == '>'){
                beg = n - 1, end = -1, step = -1;
            }

            for(int i = beg; i != end; i += step){
                cout<<fracs[i]<<" ";
            }
            cout<<"\n";

        }catch(InvalidInput ii){
            cout<<ii.msg<<"\n";
        }
    }
};

#endif