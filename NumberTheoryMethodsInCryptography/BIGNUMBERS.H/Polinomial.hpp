#ifndef POLYNOMIAL_HPP
#define POLYNOMIAL_HPP

// Многочлены над полем Z_p с коэффициентами типа BN.
// Коэффициенты хранятся от младшего к старшему: c[0] + c[1]x + ... + c[n]x^n.
// Нулевой многочлен — пустой вектор (deg = -1).

#include "BigNumbers.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

// --- вспомогательные функции для BN ---------------------------------

// BN(int) задаёт количество слов, поэтому значение вводим через decIn.
inline BN MakeBN(QBASE v) {
    BN r;
    r.decIn(to_string(v));
    return r;
}

inline string Dec(BN a) { return a.decOut(); }

// a mod p, результат в [0, p)
inline BN ModP(BN a, BN p) {
    BN zero = MakeBN(0);
    // У BN остаток от отрицательного многословного числа может быть ненормирован.
    bool positive = a.signGet();
    a.signSet(true);
    BN r = a % p;
    if (!positive && r != zero) return p - r;
    return r;
}

// Обратный элемент в Z_p (малая теорема Ферма): a^(p-2) mod p
inline BN InvModP(BN a, BN p) {
    if (a == MakeBN(1)) return a;
    BN two = MakeBN(2);
    return a.powmod(p - two, p);
}

// --- класс многочлена --------------------------------------------------------

class Polynomial {
public:
    vector<BN> c;   //вектор коэффицентов c[0] = коэффицент при x^0 c[1] = коэфф при x и так до x^k
    BN p;           //показываем над каким полем задан многочлен 

    Polynomial() { p = MakeBN(2); } //автоматом нулевой многочлен и поле Z2
    explicit Polynomial(BN mod) : p(mod) {} //конструктор с заданным модулем 

    // многочлен-константа f(x) = 5 например
    static Polynomial Const(BN v, BN mod) {
        Polynomial r(mod);
        r.c.push_back(ModP(v, mod));
        r.Normalize();
        return r;
    }

    // одночлен a * x^k 
    static Polynomial Monomial(BN a, int k, BN mod) {
        Polynomial r(mod);
        r.c.assign(k + 1, MakeBN(0));
        r.c[k] = ModP(a, mod);
        r.Normalize();
        return r;
    }

    static Polynomial X(BN mod) { return Monomial(MakeBN(1), 1, mod); } //создать многочлен x

    int Deg() const { return (int)c.size() - 1; } //возвращает степень многочлена
    bool IsZero() const { return c.empty(); }   //проверка равен ли многочлен нулю

    //проверка равен ли многочлен единице
    bool IsOne() const {
        BN one = MakeBN(1);
        return c.size() == 1 && c[0] == one;
    }

    BN Lead() const { return c.back(); } //получаем старший коэфф

    // привести коэффициенты по модулю p и убрать старшие нули
    void Normalize() {
        BN zero = MakeBN(0);
        for (auto & a : c) a = ModP(a, p);
        while (!c.empty() && c.back() == zero) c.pop_back();
    }

    bool operator == (const Polynomial & o) const {
        if (c.size() != o.c.size()) return false;
        for (size_t i = 0; i < c.size(); i++) if (c[i] != o.c[i]) return false;
        return true;
    }
    bool operator != (const Polynomial & o) const { return !(*this == o); }

    Polynomial operator + (const Polynomial & o) const {
        Polynomial r(p);
        size_t n = max(c.size(), o.c.size());
        r.c.assign(n, MakeBN(0));
        for (size_t i = 0; i < n; i++) {
            BN a = i < c.size()   ? c[i]   : MakeBN(0);
            BN b = i < o.c.size() ? o.c[i] : MakeBN(0);
            r.c[i] = ModP(a + b, p);
        }
        r.Normalize();
        return r;
    }

    Polynomial operator - (const Polynomial & o) const {
        Polynomial r(p);
        size_t n = max(c.size(), o.c.size());
        r.c.assign(n, MakeBN(0));
        BN pp = p;
        for (size_t i = 0; i < n; i++) {
            BN a = i < c.size()   ? c[i]   : MakeBN(0);
            BN b = i < o.c.size() ? o.c[i] : MakeBN(0);
            r.c[i] = ModP(a + pp - b, p);     // (a - b) mod p без отрицательных чисел
        }
        r.Normalize();
        return r;
    }

    Polynomial operator * (const Polynomial & o) const {
        Polynomial r(p);
        if (IsZero() || o.IsZero()) return r;
        BN zero = MakeBN(0);
        r.c.assign(c.size() + o.c.size() - 1, zero);
        for (size_t i = 0; i < c.size(); i++) {
            BN a = c[i];
            if (a == zero) continue;
            for (size_t j = 0; j < o.c.size(); j++) {
                BN prod = a * o.c[j];
                r.c[i + j] = ModP(r.c[i + j] + prod, p);
            }
        }
        r.Normalize();
        return r;
    }

    // умножение на число и нормализация 
    Polynomial Scale(BN k) const {
        Polynomial r = *this;
        for (auto & a : r.c) a = a * k;
        r.Normalize();
        return r;
    }

    // деление с остатком: *this = b * q + r, deg r < deg b
    //получаем и делимое - объект у которого вызываем метод 
    //и остаток r
    void DivMod(const Polynomial & b, Polynomial & q, Polynomial & r) const {
        if (b.IsZero()) { cout << "Error: division by zero polynomial\n"; exit(1); }
        q = Polynomial(p);
        r = *this;
        if (r.Deg() < b.Deg()) return;

        q.c.assign(r.Deg() - b.Deg() + 1, MakeBN(0));
        BN inv = InvModP(b.Lead(), p);

        while (!r.IsZero() && r.Deg() >= b.Deg()) {
            int shift = r.Deg() - b.Deg();
            BN k = ModP(r.Lead() * inv, p);
            q.c[shift] = k;
            Polynomial t = Monomial(k, shift, p) * b;
            r = r - t;
        }
        q.Normalize();
    }

    //остаток от деления
    Polynomial operator % (const Polynomial & b) const {
        Polynomial q, r;
        DivMod(b, q, r);
        return r;
    }

    //частное 
    Polynomial operator / (const Polynomial & b) const {
        Polynomial q, r;
        DivMod(b, q, r);
        return q;
    }

    // сделать многочлен нормированным (старший коэффициент = 1)
    //находим старшую степень находим обратное к ней число и умножаем на него и получаем 1
    Polynomial Monic() const {
        if (IsZero()) return *this;
        return Scale(InvModP(Lead(), p));
    }

    // записать многочлен для вывода 
    string ToString() const {
        if (IsZero()) return "0";
        string s;
        BN zero = MakeBN(0);
        BN one = MakeBN(1);
        for (int i = Deg(); i >= 0; i--) {
            BN a = c[i];
            if (a == zero) continue;
            if (!s.empty()) s += " + ";
            bool isOne = (a == one);
            if (i == 0)      s += Dec(a);
            else {
                if (!isOne) s += Dec(a);
                s += "x";
                if (i > 1) s += "^" + to_string(i);
            }
        }
        return s;
    }

    // вектор коэффициентов от старшего к младшему, как в таблицах заданий
    string CoeffString() const {
        string s;
        for (int i = Deg(); i >= 0; i--) {
            s += Dec(c[i]);
            if (i > 0) s += " ";
        }
        return "(" + s + ")";
    }
};

// НОД многочленов — алгоритм Евклида, ответ нормированный
inline Polynomial Gcd(Polynomial f, Polynomial g) {
    if (g.IsZero()) return f.Monic();
    while (true) {
        Polynomial r = f % g;
        if (r.IsZero()) break;     // f делится на g
        f = g;
        g = r;
    }
    return g.Monic();
}

// многочлен - base^e mod f, e — BN (бинарное возведение в степень)
inline Polynomial PowMod(Polynomial base, BN e, const Polynomial & f) {
    BN mod = f.p;
    const BN zero = MakeBN(0);
    const BASE two = 2;
    Polynomial result = Polynomial::Const(MakeBN(1), mod) % f;
    base = base % f;
    while (e != zero) {
        if (e % two != zero) result = (result * base) % f;
        e /= two;
        if (e != zero) base = (base * base) % f;
    }
    return result;
}

// p^k как BN - вычисляем степень 
inline BN PowBN(BN p, int k) {
    BN r = MakeBN(1);
    for (int i = 0; i < k; i++) r = r * p;
    return r;
}

// Разбор многочлена - читаем многочлен из строки и создаем многочлен
//   Формат 1 (как в таблицах, p < 10): "1000 1110 1" — цифры от старшего
//                                       коэффициента к младшему, пробелы игнорируются.
//   Формат 2 (любое p): "1,0,0,12,3"    — коэффициенты через запятую. от младшего к старшему 
inline Polynomial ParsePolynomial(const string & line, BN p) {
    Polynomial f(p);
    vector<BN> high2low;
    if (line.find(',') != string::npos) {
        stringstream ss(line);
        string tok;
        while (getline(ss, tok, ',')) {
            string t;
            for (char ch : tok) if (!isspace((unsigned char)ch)) t += ch;
            if (t.empty()) continue;
            BN v; v.decIn(t);
            high2low.push_back(v);
        }
    } else {
        for (char ch : line) {
            if (isspace((unsigned char)ch) || ch == '(' || ch == ')') continue;
            if (ch < '0' || ch > '9') { cout << "Error: bad symbol '" << ch << "'\n"; exit(1); }
            high2low.push_back(MakeBN(ch - '0'));
        }
    }
    for (int i = (int)high2low.size() - 1; i >= 0; i--) f.c.push_back(high2low[i]);
    f.Normalize();
    return f;
}

// Простые делители натурального n (для степени многочлена) Например - 220 = 2^2 * 5 * 11
inline vector<int> PrimeDivisorsInt(int n) {
    vector<int> res;
    for (int d = 2; d <= n / d; d++) {
        if (n % d == 0) {
            res.push_back(d);
            while (n % d == 0) n /= d;
        }
    }
    if (n > 1) res.push_back(n);
    return res;
}

#endif
