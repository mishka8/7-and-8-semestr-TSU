#ifndef BigNumbers_H
#define BigNumbers_H

#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <ctime>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <set>
#include <unordered_map>
#include <map>
#include <limits>
#include <cstdlib>

typedef unsigned short int BASE;
typedef unsigned int DBASE;
typedef unsigned long long int QBASE;
#define BASE_SIZE (sizeof(BASE) * 8)

// Глобальные переменные определены в BigNumbers.cpp.
extern std::random_device rd;
extern std::mt19937 gen;
extern std::uniform_int_distribution<BASE> dis;
extern std::uniform_int_distribution<int> sgn;

using namespace std;

class BN
{
    vector<BASE> digits;
    bool sign; // true = positive, false = negative
public:
    // Конструктор принимает количество слов, а не значение числа.
    BN(int lengths = 1, bool random = false);
    BN(const BN &);
    int length();
    ~BN();

    BN & operator = (const BN &);
    bool operator == (const BN &) const;
    bool operator > (const BN &) const;
    bool operator < (const BN &) const;
    bool operator != (const BN &) const;
    bool operator >= (const BN &) const;
    bool operator <= (const BN &) const;
    BN operator + (const BN &);
    BN & operator += (const BN &);
    BN operator - (const BN &);
    BN & operator -= (const BN &);
    BN operator * (const BASE &);
    BN & operator *= (const BASE &);
    BN operator * (const BN &);
    BN & operator *= (const BN &);
    BN operator / (const BASE &);
    BN & operator /= (const BASE &);
    BN operator % (const BASE &);
    BN & operator %= (const BASE &);
    BN operator / (const BN &);
    BN & operator /= (const BN &);
    BN operator % (const BN &);
    BN & operator %= (const BN &);

    BN operator ++(int);
    BN operator --(int);
    BN qsqr();
    BN operator ^ (const BN &);
    BN & operator ^= (const BN &);
    BN barmod(const BN &, const BN &, const BN &, const BN &, const BN &);
    BN powmod(const BN &, const BN &);

    bool fermaTest(const BN &);
    bool SolStrTest(const BN &);
    bool MilRabTest(const BN &);
    bool LucasTest(const BN &, set<BN>);
    BN Jacobi(const BN &);
    BN strPrimeGen(const int &, const int &);

    void hexIn(const string &);
    void decIn(const string &);
    string hexOut();
    string decOut();
    friend istream & operator >> (istream &, BN &);
    friend ostream & operator << (ostream &, const BN &);

    void randomize(const int &);
    void randomizeRange(BN, BN);
    BN move(int);
    void signSet(const bool &);
    bool signGet();
    set<BN> factorize();

    BN gcd(const BN& n) const;
    BN log(BN base) const;
};

#endif
