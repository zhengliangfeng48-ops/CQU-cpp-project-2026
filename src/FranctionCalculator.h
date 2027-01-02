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
            throw InvalidInput("分子或分母应为整数");
        }
        try{
            return stoi(text.substr(start, position - start));
        }catch(const out_of_range&){
            throw InvalidInput("整数超出范围");
        }
    }

    static Fraction readFraction(const string& text, size_t& position){
        // 只读取分数并推进位置，运算符留给表达式解析器处理。
        int numerator = readInteger(text, position);
        skipWhitespace(text, position);
        if(position == text.size() || text[position] != '/'){
            throw InvalidInput("分数应按照 num1/num2 的格式输入");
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
                throw InvalidInput("算式中有无法识别的字符");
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
                    throw InvalidInput("缺少右括号");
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
        while(true){
            cout<<"请输入分数计算式（如1/2+1/3回车），输入#号键返回上一层目录：\n";

            string expression;
            if(!getline(cin, expression)) return;
            while(!expression.empty() && isspace(static_cast<unsigned char>(expression.back()))){
                expression.pop_back();
            }
            if(expression == "#") return;

            try{
                ExpressionParser parser(expression);
                // 先求值再输出，避免求出结果前就打印出等于号。
                Fraction result = parser.parse();
                cout<<"="<<result<<"\n";
            }catch(const InvalidInput&){
                cout<<"分数算式输入错误！\n";
            }
        }
    }

    void fractionSort(){
        while(true){
            cout<<"请输入一组分数，用英文逗号隔开，如需由小到大排序用符号<结尾，"
                <<"由大到小排序用符号>结尾（如1/2,1/4,3/5<回车），输入#号键返回上一层目录：\n";

            string input;
            if(!getline(cin, input)) return;
            while(!input.empty() && isspace(static_cast<unsigned char>(input.back()))){
                input.pop_back();
            }
            if(input == "#") return;

            try{
                if(input.empty() || (input.back() != '<' && input.back() != '>')){
                    throw InvalidInput("缺少排序方向符");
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
                        throw InvalidInput("分数组中含有多余字符");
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
            }catch(const InvalidInput&){
                cout<<"输入错误！\n";
            }
        }
    }
};

#endif