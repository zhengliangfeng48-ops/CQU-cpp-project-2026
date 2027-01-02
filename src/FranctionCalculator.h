#ifndef FranctionCalculator_h
#define FranctionCalculator_h

#include "Franction.h"
#include "InvalidInput.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

class FranctionCalculator{
    static void skipWhitespace(const string& text, size_t& position){
        while(position < text.size()
            && isspace(static_cast<unsigned char>(text[position]))){
            ++position;
        }
    }

    static int readInteger(const string& text, size_t& position){
        skipWhitespace(text, position);
        size_t start = position;
        if(position < text.size() && (text[position] == '+' || text[position] == '-')){
            ++position;
        }
        size_t digitsStart = position;
        while(position < text.size()
            && isdigit(static_cast<unsigned char>(text[position]))){
            ++position;
        }
        if(position == digitsStart){
            throw InvalidInput("expected an integer");
        }
        try{
            return stoi(text.substr(start, position - start));
        }catch(const out_of_range&){
            throw InvalidInput("integer is out of range");
        }
    }

    static Fraction readFraction(const string& text, size_t& position){
        // 只读取分数并推进位置，运算符留给表达式解析器处理。
        int numerator = readInteger(text, position);
        skipWhitespace(text, position);
        if(position == text.size() || text[position] != '/'){
            throw InvalidInput("fraction should be input as `num1/num2`");
        }
        ++position;
        int denominator = readInteger(text, position);
        return Fraction(numerator, denominator);
    }

    class ExpressionParser{
    public:
        explicit ExpressionParser(const string& expression)
            : expression(expression), position(0) {}

        Fraction parse(){
            Fraction result = parseExpression();
            skipWhitespace();
            if(position != expression.size()){
                throw InvalidInput("invalid expression");
            }
            return result;
        }

    private:
        const string& expression;
        size_t position;

        void skipWhitespace(){
            FranctionCalculator::skipWhitespace(expression, position);
        }

        bool consume(char expected){
            skipWhitespace();
            if(position < expression.size() && expression[position] == expected){
                ++position;
                return true;
            }
            return false;
        }

        // 表达式处理加减，项处理乘除；分层解析保证乘除优先级更高。
        Fraction parseExpression(){
            Fraction result = parseTerm();
            while(true){
                if(consume('+')){
                    result = result + parseTerm();
                }else if(consume('-')){
                    result = result - parseTerm();
                }else{
                    return result;
                }
            }
        }

        Fraction parseTerm(){
            Fraction result = parseFactor();
            while(true){
                if(consume('*')){
                    result = result * parseFactor();
                }else if(consume('/')){
                    result = result / parseFactor();
                }else{
                    return result;
                }
            }
        }

        Fraction parseFactor(){
            // 因子要么是括号内的表达式，要么是一个分数。
            if(consume('(')){
                Fraction result = parseExpression();
                if(!consume(')')){
                    throw InvalidInput("missing closing parenthesis");
                }
                return result;
            }
            return FranctionCalculator::readFraction(expression, position);
        }
    };

public:
    FranctionCalculator(){}

    void clear(){
        system("clear");
    }

    void pause(){
        cout<<"输入回车键继续\n";
        string s;
        getline(cin, s);
    }

    void showMainMenu(){
        cout<<"请选择功能（键入1或者2）：\n";
        cout<<"1.分数计算\n";
        cout<<"2.分数排序\n";
    }

    void fractionCalculate(){
        cout<<"请输入分数计算式（如1/2+1/3回车），输入#号键返回上一层目录：\n";

        try{
            string expression;
            cin>>ws;
            getline(cin, expression);
            if(expression == "#") return;

            ExpressionParser parser(expression);
            cout<<parser.parse()<<"\n";
        }catch(const InvalidInput& ii){
            cout<<ii.msg<<"\n";
        }
    }

    void fractionSort(){
        cout<<"请输入一组分数，用英文逗号隔开，如需由小到大排序用符号<结尾，"
            <<"由大到小排序用符号>结尾（如1/2,1/4,3/5<回车），输入#号键返回上一层目录：\n";

        try{
            string input;
            cin>>ws;
            getline(cin, input);
            while(!input.empty() && isspace(static_cast<unsigned char>(input.back()))){
                input.pop_back();
            }
            if(input == "#") return;
            if(input.empty() || (input.back() != '<' && input.back() != '>')){
                throw InvalidInput("please specify sort order with < or >");
            }

            vector<Fraction>fracs;
            const bool descending = input.back() == '>';
            input.pop_back();

            size_t start = 0;
            // 按逗号拆分，并检查每一项都完整符合分数格式。
            while(true){
                size_t comma = input.find(',', start);
                string fractionText = input.substr(start, comma - start);
                size_t fractionPosition = 0;
                Fraction fraction = readFraction(fractionText, fractionPosition);
                skipWhitespace(fractionText, fractionPosition);
                if(fractionPosition != fractionText.size()){
                    throw InvalidInput("invalid fraction");
                }
                fracs.push_back(fraction);

                if(comma == string::npos) break;
                start = comma + 1;
            }

            sortFraction(fracs);
            if(descending){
                reverse(fracs.begin(), fracs.end());
            }
            for(const Fraction& fraction : fracs){
                cout<<fraction<<" ";
            }
            cout<<"\n";

        }catch(const InvalidInput& ii){
            cout<<ii.msg<<"\n";
        }
    }
};

#endif