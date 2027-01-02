#include "Franction.h"
#include "InvalidInput.h"
#include<numeric>
#include<algorithm>

Fraction::Fraction(){
    setFraction(0, 1);
}

Fraction::Fraction(int n, int d){
    setFraction(n, d);
}

Fraction::Fraction(const Fraction& f){
    setFraction(f.numer, f.deno);
}

void Fraction::setFraction(int n, int d){
    if(d == 0){
        throw InvalidInput("the deno is zero");
        this->deno = 1;
    }else{
        this->deno = d;
    }
    this->numer = n;
}

int Fraction::getNumer(){
    return this->numer;
}

int Fraction::getDeno(){
    return this->deno;
}

void Fraction::RdcFrc(){
    int gcdOf2 = gcd(this->numer, this->deno);
    this->numer /= gcdOf2;
    this->deno /= gcdOf2;
}

void commonDeno(vector<Fraction>& fracs){
    int lcmOfAll = 1;       // 所有分母最小公倍数
    int n = fracs.size();
    for(int i = 0; i < n; ++i){
        lcmOfAll = lcm(lcmOfAll, fracs[i].deno);
    }

    for(int i = 0; i < n; ++i){
        int times = lcmOfAll / fracs[i].deno;
        fracs[i].numer *= times;
        fracs[i].deno = lcmOfAll;
    }
}

Fraction operator+(const Fraction& frac1, const Fraction& frac2){
    vector<Fraction>v = {frac1, frac2};
    commonDeno(v);
    int n = v[0].numer + v[1].numer;
    int d = v[0].deno;

    Fraction res(n, d);
    res.RdcFrc();
    return res;
}

Fraction operator-(const Fraction& frac1, const Fraction& frac2){
    vector<Fraction>v = {frac1, frac2};
    commonDeno(v);
    int n = v[0].numer - v[1].numer;
    int d = v[0].deno;

    Fraction res(n, d);
    res.RdcFrc();
    return res;
}

Fraction operator*(const Fraction& frac1, const Fraction& frac2){
    int n = frac1.numer * frac2.numer;
    int d = frac1.deno * frac2.deno;

    Fraction res(n, d);
    res.RdcFrc();
    return res;
}

Fraction operator/(const Fraction& frac1, const Fraction& frac2){
    int n = frac1.numer * frac2.deno;
    int d = frac1.deno * frac2.numer;
    
    Fraction res(n, d);
    res.RdcFrc();
    return res;
}

bool operator==(Fraction frac1, Fraction frac2){
    return frac1.numer * frac2.deno == frac1.deno * frac2.numer;
}

bool operator>(const Fraction& frac1, const Fraction& frac2){
    return frac1.numer * frac2.deno > frac1.deno * frac2.numer;
}

bool operator<(const Fraction& frac1, const Fraction& frac2){
    return frac1.numer * frac2.deno < frac1.deno * frac2.numer;
}

ostream& operator<<(ostream& out, const Fraction& frac){
    return out << frac.numer << "/" << frac.deno;
}

istream& operator>>(istream& in, Fraction& frac){
    int n, d;
    char slash;
    in >> n >> slash >> d;
    if(slash != '/'){
        throw InvalidInput("should input as `num1/num2`");
        return in;
    }
    frac.setFraction(n, d);
    return in;
}

void sortFraction(vector<Fraction>& fracs){
    sort(fracs.begin(), fracs.end(), [&](Fraction& f1, Fraction& f2){
        return f1 < f2;
    });
}
