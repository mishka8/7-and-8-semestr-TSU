#include "BigNumbers.h"
#include "polinomial.hpp"

using namespace std;
//метод пробных делителей
//факторизация - разложение натурального числа на простые сомножители
//методы факторизации два вида
//1) общего назначения - для факторизации любого числа
//2) специального назначения - для факторизации числа спец вида
//(числа, имеющие маленькие делители, большие делители, свободные от квадратов)

BN Uint64MakeBN(QBASE val)//метод для создания BN из беззнакового числа
{
    BN res;
    res.decIn(to_string(val));

    return res;
}


vector<BN> trial_divisor_method(const BN& num)
{
    //вспомогательные числа
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);
    BN six = Uint64MakeBN(6);

    //копия числа
    BN num_copy = num;
    num_copy.signSet(true);//меняем знак у копии числа

    if(num_copy <= one)
    {
        throw invalid_argument("trial_divisor_method - число должно быть не равно 1 или 0");
    }

    BN rounds = Uint64MakeBN(10);
    bool check_prime = num_copy.MilRabTest(rounds);

    //результат
    vector<BN> res;

    if(check_prime)
    {
        res.push_back(num);
        return res;
    }
    
    //этим избавимся от всех двоек
    while(num_copy % two == zero)
    {
        res.push_back(two);
        num_copy = num_copy / two;
    }

    if (num_copy == one)
    {
        return res;
    }
    
    //по формуле из этого получим все простые числа
    vector<BN> d;
    d.push_back(Uint64MakeBN(3));
    d.push_back(Uint64MakeBN(5));
    d.push_back(Uint64MakeBN(7));

    //индекс текущего пробного делителя
    int k = 0;//номер пробного делителя
    int t = 0;//номер делителя - по сути нам не нужна
    while (num_copy > one)
    {
        BN q = num_copy / d[k];//частное 
        BN r = num_copy % d[k];//остаток
        if(r == zero)//случай когда остаток равен нулю кладем делитель
        {
            t++;
            res.push_back(d[k]);
            num_copy = q;
            continue;
        }
        if(q > d[k])//когда частное больше делителя надо увеличеть делитель по формуле
        {
            k++;
            if(k >= int(d.size()))
            {
                BN next_k = d[k-2] + six;//d[i] = d[i-2] + 6 по формуле
                d.push_back(next_k);
            }
        }
        else
        {
            //последний случай num_copy будет простым
            res.push_back(num_copy);
            return res;
        }

    }

    return res;
}

void printFactorz(const vector<BN>& factorz)
{
    vector<BN> uniqFactorz;
    vector<int> counts;

    for(int i = 0; i < factorz.size(); i++)
    {
        bool found = false;
        for(int j = 0; j < uniqFactorz.size(); j++)
        {
            if(uniqFactorz[j] == factorz[i])
            {
                counts[j]++;
                found = true; 
                break;
            }
        }
        if(!found)
        {
            uniqFactorz.push_back(factorz[i]);
            counts.push_back(1);
        }
    }
    for(int i = 0; i < uniqFactorz.size(); i++)
    {
        cout << uniqFactorz[i];
        if(counts[i] > 1)
            cout << "^" << counts[i];
        if(i + 1 < uniqFactorz.size()) 
            cout << " * ";
    }
}

void full_trial_divisor_method(vector<BN> test)
{
    BN rounds = Uint64MakeBN(10);


    for(int i = 0; i < test.size(); i++)
    {
        BN n = test[i];

        vector<BN> factorz = trial_divisor_method(n);

        if(factorz.size() == 1)
            cout << "число " << n << " - простое" << endl;
        else
        {
            cout << "разложение " << n << " = ";
            printFactorz(factorz);
            cout << endl;
        }
    }
}

void first_lab()
{
    // 435461 - 13 * 19 * 41 * 43
    // 3483688 - 2^3 * 13 * 19 * 41 * 43
    // 37806808 - 2^3 * 13 * 19^3 * 53
    // //99971 - простое
    // 1063073438058073088 - 2^10 * 941 * 6217 * 7919 * 22409
    vector<BN> numbers;

    numbers.push_back(Uint64MakeBN(435461));
    numbers.push_back(Uint64MakeBN(3483688));
    numbers.push_back(Uint64MakeBN(37806808));
    numbers.push_back(Uint64MakeBN(99971));
    numbers.push_back(Uint64MakeBN(1063073438058073088));

    BN num_test;
    num_test.decIn("302302022023193913");
    numbers.push_back(num_test);

    num_test.decIn("3471234723723487");
    numbers.push_back(num_test);

    num_test.decIn("34717");
    numbers.push_back(num_test);


    full_trial_divisor_method(numbers);
}

/////////////////////////third lab
BN newtonRoot(const BN& num, unsigned int degree)//корень n-ой степени с помощью метода ньютона
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);

    if (num <= zero) return zero;
    if (num == one) return one;
    if (degree == 0) return one;
    if (degree == 1) return num;

    BN num_copy = num;
    BN prew = num;
    BN n1 = Uint64MakeBN(degree - 1);
    BN n  = Uint64MakeBN(degree);

    while (true)
    {
        BN prewPow = prew ^ n1;// x_i^(k-1)
        BN tmp = num_copy / prewPow;// N / x_i^(k-1)
        BN next = (n1 * prew + tmp) / n;// ((k-1)*x_i + N/x_i^(k-1)) / k

        if (next == prew) return next;
        if (next > prew) return prew;

        prew = next;
    }
}

BN findDToOlweyMethod(BN n)//находим д с чего начинать будем взяли нижнюю границу
{
    BN num_copy = n;
    BN two = Uint64MakeBN(2);
    BN one = Uint64MakeBN(1);
    return two * newtonRoot(num_copy, 3) + one;
}


//метод факторизации спец назначения т.к. находит только большие делители 
//идея метода состоит в угадывании след значения на основе прошлых и корректировке в некоторых случаях
//всего выполняется два раза деление вначале
//если делители достаточно велики то количество операций будет небольшим
//n = d[k] * q[k] + r[k]
//тогда последовательность неполных частных q будет образовывать или весли себя почти как ариф прогрессия
//а r[k] имееет квадратичное поведение
//значит мы можем предсказывать след значения
BN olwey_method(const BN& num, BN d)
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);
    BN four = Uint64MakeBN(4);
    
    BN num_copy = num;

    BN p = Uint64MakeBN(1);

    if (num_copy % two == zero || num <= one)
    {
        cout << "Нужно не четное число, больше единицы" << endl;
        return p;
    }

    BN t_rab = Uint64MakeBN(8);
    if (num_copy.MilRabTest(t_rab))
    {
        cout << "Простое" << endl;
        return p;
    }

    BN s = newtonRoot(num_copy, 2);

    if (d < (two * newtonRoot(num_copy, 3) + one) || d > s || d % two == zero)
    {
        cout << "не подходит по условиям, должно быть нечетным, больше чем s, подходить под формулу" << endl;
        return p;
    }

    BN r = num_copy % d;
    BN r_prev = num_copy % (d - two);
    BN q = four * ((num_copy / (d - two)) - (num_copy / d));

    while (d <= s)
    {
        d += two;
        
        if (d > s) 
        {
            cout << "число - " << num << " не имеет делителей в диапозоне - [ " << d - two << ", " << s << " ]" << endl;
            break;
        }

        BN r_new = two * r - r_prev + q;
        r_prev = r; 
        r = r_new;

        if (r < zero) 
        { 
            r += d; 
            q += four; 
        }

        while (r >= d) 
        { 
            r -= d;
            q -= four; 
        }

        if (r == zero) 
        { 
            p = d; 
            break;
        }
    }

    return p;
}

void full_olwey_method(vector<BN> test)
{   
    BN one = Uint64MakeBN(1);
    for(int i = 0; i < test.size(); i++)
    {
        BN n = test[i];

        BN d = findDToOlweyMethod(n);
        BN res = olwey_method(n, d);

        if (res == one)
        {
            continue;
        }
        else 
        {
            cout << "число " << n << " - найден делитель " << res << endl;
        }
    }
}

void second_lab()
{
    vector<BN> numbers;

    numbers.push_back(Uint64MakeBN(252109));//143
    numbers.push_back(Uint64MakeBN(128333));//нет корня 
    numbers.push_back(Uint64MakeBN(820621));//нет корня
    numbers.push_back(Uint64MakeBN(7737509));//923
    numbers.push_back(Uint64MakeBN(67435217));//7549
    numbers.push_back(Uint64MakeBN(29202331261007));//1078639
    numbers.push_back(Uint64MakeBN(4594246750342037099));//3997417

    BN num_test;
    num_test.decIn("140774569922349479203");//11650417
    numbers.push_back(num_test);

    // num_test.decIn("3471234723723487");
    // numbers.push_back(num_test);

    // num_test.decIn("34717");
    // numbers.push_back(num_test);

    full_olwey_method(numbers);
}

//поиск ближайших к корню n делителей числа n   
//идея в представлении факторизируемового числа в виде разности двух квадраьтов
//алгоритм состоит в опробовании всех x от n^1/2 до (n + 1) / 2
//вычесляем третий шаг без возведения в квадрат 
//метод ферма эффективен когда делители числа близки к n^1/2
//для чисел с маленькими делителями он работает медленно 

vector<BN> method_ferma(const BN& n)
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);
    BN num = n;
    vector<BN> d(2);

    if(num % 2 == 0 || n <= one)//ошибочные случаи
    {
        cout << "num not correct" << endl;
        d[0] = 1; d[1] = 1;
        return d;
    }

    BN t = Uint64MakeBN(5);
    if(num.MilRabTest(t))//првоерка на пустоту 
    {
        cout << "prost" << endl;
        d[0] = 1; d[1] = n;
        return d;
    }

    BN x = newtonRoot(n, 2);
    if (x.qsqr() == n)//полный квадрат a = b = n^1/2 = x
    {
        d[0] = x;
        d[1] = x;
        return d;
    }
    
    BN end_while = (num + one) / two;//условие выхода 
    BN z = x.qsqr() - num;//начальное z

    while(x <= end_while)
    {
        x += one;//каждый раз прибавляем единицу

        if(x == end_while)
        {
            cout << "x - prostoe" << endl;
            d[0] = 1; d[1] = num;
            return d;
        }

        z = z + two * x - one;
        BN y = newtonRoot(z, 2);

        if(y.qsqr() == z)
        {
            d[0] = x + y; d[1] = x - y;
            return d;
        }
    }

    d[0] = 1; d[1] = num;
    return d;       
}

void full_method_ferma(BN num)
{
    vector<BN> delitel = method_ferma(num);
    cout << "num - " << num << endl;
    for(int i = 0; i < delitel.size(); i++)
    {
        cout << "del - " << delitel[i] << endl;
    }
}

void third_lab()
{
    BN test_num;
    //test_num.decIn("88169891");
    test_num.decIn("256590620791");
    full_method_ferma(test_num);
}
////////////////////////
//полард - вероятностный типа лас вегас иногда не возвращает результат
//метод основывается на свойствах отображений конечного множества в себя
//метод специального назначения - хорошо ищет маленькие делители 
//вероятность успеха тем выше, чем меньше d
//критерия выбора функции нет но эмперическим путем установлено 
//f(x^2 + c)
//вычисляется до тех пор пока не произойдет совпадение a == b(в файле xi == x2i)
//совпадение будет точно так как переодичность x

//вспомогательная (x^2 + c) % n (c - оптимизация чтобы возвращатьсяя во второй пункт)
BN f_help_method(BN x, BN c, BN n)
{
    BN res;

    res = (x.qsqr() + c) % n;
    return res;
}

BN method_P0_polard(const BN& n)
{
    BN num = n;
    BN two = Uint64MakeBN(2);
    BN d = Uint64MakeBN(1);
    if(num <= 1)
    {
        cout << "num not correct" << endl;
        return d;
    }
    if(num % 2 == 0)
        return two;

    BN test = Uint64MakeBN(5);
    if(num.MilRabTest(test))
    {
        cout << "prostoe" << endl;
        return d;
    }

    BN one = Uint64MakeBN(1), zero = Uint64MakeBN(0);
    BN c = one, lim_for_c = Uint64MakeBN(20);//c - будет переодическим так как +=1 каждый раз до лимита

    while(c <= lim_for_c)//из замечаний для улучшения метода 
    {
        BN a, b;
        //сделаем do while так как в первом пункте a = b = two и у нас в цикле проверка если a == b -> выход
        //не вычисляем во внешнем цикле чтобы не нагружать память
        a = two;
        b = two;
        do
        {
            a = f_help_method(a, c, num);
            b = f_help_method(f_help_method(b, c, num), c, num);
            //cout << a << " " << b << endl;

            if(a > b)//формальная реализация |a - b| просто смотрим что больше
            {
                d = num.gcd(a - b);//gcd это НОД по алгоритму евклида в BigNumbers описано как работает
            }
            if(b > a)
            {
                d = num.gcd(b - a);
            }

            if(d != num && d != one) { return d; }
        } while(a != b);
        c += 1;        
    }
    cout << "net delitelei" << endl;
    return d;
}

void fourth_lab_P0()
{
    BN num_test;
    num_test = Uint64MakeBN(19825);
    cout << "num - " << num_test << " delitel - "<< method_P0_polard(num_test) << endl;

    BN num_test_1;
    num_test_1 = Uint64MakeBN(1232854618375623997);
    cout << "num - " << num_test_1 << " delitel - "<< method_P0_polard(num_test_1) << endl;

}

//как и p0-полард так же метод спец назначения и так же является вероятностным
//метод очень быстро находит простые делители малой и средней величины
//n - B - гладкое, если все его простые делители не превосходят B
//по сути можно реализовывать с помощью функции factorize() она возвращает множество простых делителилей
//но у меня сделано подругому
//метод поларда позволяет исходя из границы гладкости B найти делитель d такой что 
//d-1 - B-гладкое
//так как у меня реализован корень с помощью метода ньютона  я испоьлзую B  (=/<=) n^(1/2)(корень)
//для противостояния метода все простые делители p факторизируемого числа должны быть такими,
//чтобы p-1 не являлось B-гладким
//метод поларда - аналог метода пробных делителей
//только мы ищем перебором не делители числа n, а делители d-1
//на практике используют используют до применения сильных методов факторизации,
//чтобы отделить небольшие простые делители 

BN method_P1_polard(const BN& n)
{
    BN zero = Uint64MakeBN(0), one = Uint64MakeBN(1), two = Uint64MakeBN(2);
    BN num = n;
    
    if(num <= one)
    {
        cout << "num not correct" << endl;
        return one;
    }
    if(num % two == zero)
        return two;

    BN t = Uint64MakeBN(8);
    if(num.MilRabTest(t))
    {
        cout << "prostoe" << endl;
        return one;
    }
    //берем 10 попыток так как отказы имеют разную природу 
    //и в п 3.3 отказ не критичен и мы можем вернуться в пункт 2 и взять дургое a
    int maxTry = 10;

    BN B = newtonRoot(num, 2);//выбираем из условия
    for (int attempt = 0; attempt < maxTry; ++attempt)
    {
        BN a, d;
        a.randomizeRange(two, num - two);

        d = a.gcd(num);

        //сразу проверяем делитель если не 1 то выходим
        if (d > one && d < num)
            return d;

        for (BN q = two; q <= B; q += one)//перебираем все простые q до B
        {
            //проверяем q что оно простое
            if (q != two && !q.MilRabTest(t)) { continue; }

            // BN e = B.log(q);
            BN e = num.log(q);

            if (e == zero) { continue; }

            BN qe = q ^ e;

            //возведение в степень по модулю a^(q^e) mod n
            a = a.powmod(qe, num);
            if(a == one) { break; }

            //считаем d по формуле
            d = (a - one).gcd(num);

            //если d меньше числа и больше единицы - значит нашли делитель
            if (d > one && d < num)
                return d;

            //если d == num значит нет делителей и a выбрано плохое а 
            //выходим и меняем a
            //if (d == num) { break; }
        }
    }
    //сюда попадаем после 10 попыток и возвращаем 1 как отказ
    cout << "not find" << endl;
    return one;
}

void fourth_lab_P1()
{
    BN test1; test1 = Uint64MakeBN(19825);
    BN test2; test2 = Uint64MakeBN(1232854618375623997);
    BN res1 = method_P1_polard(test1);
    BN res2 = method_P1_polard(test2);

    cout << "num - " << test1 << " delitel - "<< res1 << endl;
    cout << "num - " << test2 << " delitel - "<< res2 << endl;
}

//дискретный логарифм
struct LogRes {
    bool found = false;//найден ли логарифм
    BN x; // решение g^x ≡ a (mod p)
    BN h; // корень из n + 1
    BN b; // b = g^h mod p - вычисление большого шага
};

//првоерка что g - образующий Zp 
// Критерий: g^(p-1) = 1 и для каждого простого q | (p-1) верно
// g^((p-1)/q) != 1 (mod p).
// Если g не образующий, дискретный логарифм определён не для всех a.
bool Generator(const BN& g, const BN& p)
{
    BN one = Uint64MakeBN(1);
    BN zero = Uint64MakeBN(0);

    //g должно лежать в 1 до p-1
    if(g == zero || g >= p) { return false; }

    BN g_copy = g;
    BN p_copy = p;
    BN n = p_copy - one;//порядок группы Zp

    //обязательное условие что g^(p-1) = 1 
    if(g_copy.powmod(n, p) != one) { return false; }

    //расскладываем n-1 на множители с помощью функции 
    set<BN> primes = n.factorize();
    
    //проверяем для каждого простого q что равно 1
    for(const BN& q : primes)
    {
        if(g_copy.powmod(n / q, p) == one) { return false; }

    }

    return true;
}

// Основная функция: метод Гельфонда (baby-step giant-step)
// Вход: p (простое), g (образующий), a (элемент Z*_p)
// Выход: структура LogRes с полями found, x, h, b
LogRes gelfond(const BN& p, const BN& g, const BN& a, bool showTable = true)
{
    //проверяем входные данные
    LogRes res;
    res.h = Uint64MakeBN(0);
    res.b = Uint64MakeBN(0);
    res.x = Uint64MakeBN(0);

    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);

    BN t = Uint64MakeBN(10);
    BN p_copy = p;
    if(!p_copy.MilRabTest(t)) 
    {
        cout << "P - должно быть простым" << endl;
        return res;
    }

    BN g_copy = g;
    if(g_copy == zero || g_copy >= p_copy)
    {
        cout << "g находится вне [1, p - 1]" << endl;
        return res;
    }

    BN a_copy = a;
    if(a_copy == zero || a_copy >= p_copy)
    {
        cout << "a находится вне [1, p - 1]" << endl;
        return res;
    }

    //проверяем что g это образующий группы если нет то выход
    if(!Generator(g_copy, p_copy))
    {
        cout << "g не образующий Zp^" << endl;
        return res;
    }

    //шаг 1 - порядок группы и h

    BN n = p_copy - one;//p - 1
    BN h = newtonRoot(n, 2);//корень второй степени из n 

    //корректируем h до нижней границы 
    //и там уже либо увеличиваем либо уменьшаем h
    while((h + one).qsqr() <= n) { h += one; }
    while(h.qsqr() > n) { h -= one; }

    //после корректировки увеличиваем на 1 чтобы гарантировать что h^2 > n
    h += one;

    //шаг 2 - b = g^h mod p
    BN b = g_copy.powmod(h, p_copy);

    //шаг 3 - вычисление больших шагов 
    //будем хранить список u для каждого значения b^u
    //BN - ключ - значение b^u mod p
    //vector<BN> - список всех u при которых у нас это значение 
    map<BN, vector<BN>> giant;

    BN current = one;
    for(BN u = one; u <= h; u += one)
    {
        current = (current * b) % p;// current = b^u
        giant[current].push_back(u);//запоминаем u для b^u
    }

    res.h = h;//большой шаг
    res.b = b;//вычисление шага 

    //тут вычисляем малые шаги 
    current = one;
    for(BN v = one; v <= h; v += one)
    {
        current = (current * g_copy) % p_copy;//current = g^v
        BN small = (a_copy * current) % p_copy;//small = a * g^v

        //ищем ключ который равен малому шагу 
        //тут идёт бинарный поиск
        auto it = giant.find(small);
        //сюда попадаем если нашли ключ и он не последний элемент
        if(it != giant.end())
        {
            // Нашли совпадение b^u = a*g^v. Может быть несколько u
            for(BN& u : it->second)
            {
                // x = (h*u - v) mod n по алгоритму 
                BN hu = ((h % n) * (u % n)) % n;
                BN x = (hu + n - (v % n)) % n;

                //обязательная проверка g^x mod p должно совпасть с а 
                //условие b^u = a * g^v
                if(g_copy.powmod(x, p) == a)
                {
                    res.found = true;
                    res.x = x;
                    return res;
                }
            }
        }
    }

    return res;
}

//тут просто вывод - обертка функции    
struct enterData 
{
    BN p;
    BN g;
    BN a;
    BN expect;
    string description;
};

vector<enterData> getData()
{
    vector<enterData> data;
    
    // Лямбда-функция для удобного добавления
    auto add = [&](QBASE p_val, QBASE g_val, QBASE a_val, QBASE exp_val, const string& desc) {
        data.push_back({
            Uint64MakeBN(p_val), Uint64MakeBN(g_val),
            Uint64MakeBN(a_val), Uint64MakeBN(exp_val), desc
        });
    };

    add(599,   22,   418, 185,  "Задание 1: log_22(418) в Z*_599");
    add(599,   22,   183, 321,  "Задание 1: log_22(183) в Z*_599");
    add(599,   70,   21,  221,  "Задание 2: log_70(21) в Z*_599");
    add(599,   70,   269, 436,  "Задание 2: log_70(269) в Z*_599");
    add(1571,  52,   647, 368,  "Задание 3: log_52(647) в Z*_1571");
    add(1571,  52,   190, 1023, "Задание 3: log_52(190) в Z*_1571");
    add(1571,  1003, 912, 146,  "Задание 4: log_1003(912) в Z*_1571");
    add(1571,  1003, 25,  86,   "Задание 4: log_1003(25) в Z*_1571");
    add(10069, 77,   625, 156,  "Задание 5: log_77(625) в Z*_10069");
    add(10069, 77,   7128,835,  "Задание 5: log_77(7128) в Z*_10069");
    add(10069, 8900, 9458,1024, "Задание 6: log_8900(9458) в Z*_10069");
    add(10069, 8900, 7330,2356, "Задание 6: log_8900(7330) в Z*_10069");
    //add(10069, 8900, 7330,2356, "Задание 6: log_8900(7330) в Z*_10069"); для тестов 

    return data;
}

void solveTask(const enterData& t, bool showTables) 
{
    cout << "\n--------------------------------------------------\n";
    cout << t.description << "\n";
    cout << "  p = " << t.p << "\n";
    cout << "  g = " << t.g << "\n";
    cout << "  a = " << t.a << "\n";

    LogRes res = gelfond(t.p, t.g, t.a, showTables);

    if (!res.found) 
    {
        cout << "  Решение не найдено.\n";
        return;
    }

    cout << "  Найдено x = " << res.x << "\n";
    cout << "  h = " << res.h << ", b = " << res.b << "\n";
    cout << "  Ожидалось: " << t.expect << " -> "
         << (res.x == t.expect ? "OK" : "НЕ СОВПАЛО") << "\n";
}

// Прогон всех задач
void runAllTasks(bool showTables) {
    auto tasks = getData();
    int ok = 0;
    for (size_t i = 0; i < tasks.size(); ++i) {
        solveTask(tasks[i], showTables);
        LogRes res = gelfond(tasks[i].p, tasks[i].g, tasks[i].a, false);
        if (res.found && res.x == tasks[i].expect) ok++;
    }
    cout << "\n==================================================\n";
    cout << "Итог: " << ok << " из " << tasks.size() << " задач решены верно.\n";
}

// Меню
void fifth_gelfond() 
{
    auto tasks = getData();

    while (true) 
    {
        cout << "\n==============================================\n";
        cout << "       ЛАБОРАТОРНАЯ: МЕТОД ГЕЛЬФОНДА\n";
        cout << "==============================================\n";
        cout << "1. Выполнить все 12 примеров\n";
        cout << "0. Выход\n";

        int choice;
        if (!(cin >> choice)) break;

        if (choice == 0) 
        {
            cout << "Завершение.\n";
            break;
        }
        if (choice == 1) 
        {
            runAllTasks(false);
        }
    }
}


//решает проблему поиска дискретного логарифма
//метод вероятностный типа лас вегас
//такая же сложность как у Гельфонда но ллучше по памяти
//строим псевддослучайную последовательность для факторизации числа
//ищем сомпадающие элементы с помощью метода флойда
//и находим дискретный логарифм 

//разбиваем на множества

struct pPolRes
{
    bool found;
    BN z;
};

// Шаг F из лекции. Здесь x = g^u * a^v (mod p).
//реализация шагов в функции
void pPollardStep(BN& x, BN& u, BN& v, const BN& p, const BN& g, const BN& a, const BN& n)
{
    BN one = Uint64MakeBN(1);
    BN two = Uint64MakeBN(2);
    BN ost = x % static_cast<BASE>(3);
    //формулы из лекции 1 2 3
    // S1. Умножили x на a, значит добавили одну степень a.
    if(ost == one)
    {
        x = (x * a) % p;
        v = (v + one) % n;
    }
    // S2. (g^u * a^v)^2 = g^(2*u) * a^(2*v).
    else if(ost == two)
    {
        x = x.qsqr() % p;
        u = (u + u) % n;
        v = (v + v) % n;
    }
    // S3. Умножили x на g, значит добавили одну степень g.
    else
    {
        x = (x * g) % p;
        u = (u + one) % n;
    }
}

// Поиск совпадающих элементов методом Флойда.
//тут реализован метод флойда
void pPollardFind(BN x1, BN u1, BN v1, const BN& p, const BN& g, const BN& a, const BN& n, BN& r, BN& u2_minus_u1)
{
    BN x2 = x1;
    BN u2 = u1;
    BN v2 = v1;

    do
    {
        pPollardStep(x1, u1, v1, p, g, a, n);
        pPollardStep(x2, u2, v2, p, g, a, n);
        pPollardStep(x2, u2, v2, p, g, a, n);
    } while(x1 != x2);

    // После коллизии r * z = u2_minus_u1 (mod n).
    BN n_copy = n;
    r = (v1 + n_copy - v2) % n_copy;
    u2_minus_u1 = (u2 + n_copy - u1) % n_copy;
}

// Обратный элемент через расширенный алгоритм Евклида.
// value и mod взаимно просты, mod > 1.
BN pPollardInverse(BN value, const BN& mod)
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);
    BN mod_copy = mod;

    BN old_ost = value % mod_copy;
    BN ost = mod_copy;
    BN old_coef_u = one;
    BN coef_u = zero;

    // old_ost = value * old_coef_u (mod mod)
    // ost = value * coef_u (mod mod)
    while(ost != zero)
    {
        BN q = old_ost / ost;
        BN next_ost = old_ost - q * ost;
        old_ost = ost;
        ost = next_ost;

        BN product = (q * coef_u) % mod_copy;
        BN next_coef_u = (old_coef_u + mod_copy - product) % mod_copy;
        old_coef_u = coef_u;
        coef_u = next_coef_u;
    }

    // Последний ненулевой остаток равен 1, его коэффициент обратен к value.
    return old_coef_u % mod_copy;
}

// Решаем сравнение и проверяем d кандидатов с шагом n / d.
pPolRes pPollardSolve(const BN& p, BN g, const BN& a, const BN& n, BN r, const BN& u2_minus_u1)
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);

    if(r == zero) { return {false, zero}; }

    BN n_copy = n;
    BN d = r.gcd(n);
    BN u2_minus_u1_copy = u2_minus_u1;
    if(u2_minus_u1_copy % d != zero) { return {false, zero}; }

    
    BN step = n_copy / d;
    BN inverse = pPollardInverse(r / d, step);
    BN z_i = ((u2_minus_u1_copy / d) * inverse) % step;

    BN power = g.powmod(z_i, p);
    BN multiplier = g.powmod(step, p);
    //находим z с шагом n\d  и проверяем равно ли g^zi = a
    for(BN i = zero; i < d; i += one)
    {
        if(power == a)
            return {true, z_i};

        z_i += step;
        power = (power * multiplier) % p;
    }

    return {false, zero};
}

// p простое, g — образующий группы Z*_p.
pPolRes pPollard(const BN& p, BN g, BN a)
{
    BN zero = Uint64MakeBN(0);
    BN one = Uint64MakeBN(1);

    if(p <= one || g < one || g >= p || a < one || a >= p)
        return {false, zero};
    if(a == one)
        return {true, zero};
    if(a == g)
        return {true, one};
    
    BN p_copy = p;
    BN n = p_copy - one;
    BN max_exponent = n - one;
    int max_attempts = 16;//так как метод вероятностный 

    for(int attempt = 0; attempt < max_attempts; ++attempt)
    {
        BN x0 = one, u0 = zero, v0 = zero;
        if(attempt > 0)
        {
            u0.randomizeRange(zero, max_exponent);//есть функция которая выбирает рандомные значения в промежутке
            v0.randomizeRange(zero, max_exponent);
            x0 = (g.powmod(u0, p) * a.powmod(v0, p)) % p;
        }

        BN r, u2_minus_u1;
        pPollardFind(x0, u0, v0, p, g, a, n, r, u2_minus_u1);

        pPolRes res = pPollardSolve(p, g, a, n, r, u2_minus_u1);
        if(res.found)
            return res;
    }

    return {false, zero};
}

void pPollardSixth()
{
    const auto tasks = getData();
    size_t passed = 0;

    for (const enterData& task : tasks)
    {
        const pPolRes result = pPollard(task.p, task.g, task.a);
        cout << task.description << " | ожидается z = " << task.expect;

        if (!result.found)
        {
            cout << " | решение не найдено\n";
            continue;
        }

        const bool matches = result.z == task.expect;
        cout << " | получено z = " << result.z << (matches ? " | OK\n" : " | ОШИБКА\n");
        if (matches)
            ++passed;
    }

    cout << "Итог: " << passed << " из " << tasks.size() << " тестов пройдено.\n";
}

// Лабораторная работа №7. Проверка многочлена из Z_p[x] на неприводимость.
// Реализованы оба теста:
//   Тест 1 — по критерию 1: НОД(f, x^(p^m) - x) = 1 для m = 1..[n/2];
//   Тест 2 — по критерию 2: f | x^(p^n) - x и НОД(f, x^(p^(n/q)) - x) = 1 для простых q | n.

namespace lab7
{
struct TestResult {
    bool irreducible;     //true - если многочлен неприводим 
    Polynomial divisor;   //найденный нетривиальный делитель (если есть)
    string info;          // 
};
// Если НОД отличается от 1, общий множитель есть => приводимый. 
// Если хотя бы один НОД отличается от 1, f приводим
// Тест 1 на неприводимость
TestResult IrreducibilityTest1(const Polynomial & f, bool verbose = false)
{
    TestResult res;     // ответ
    BN p = f.p;         // модуль поля 
    int n = f.Deg();    // степень многочлена

    if (n < 1) { res.irreducible = false; res.info = "deg f < 1"; return res; }
    if (n == 1) { res.irreducible = true; res.info = "deg f = 1"; return res; }

    Polynomial x = Polynomial::X(p);                   // создаем многочлен x над полем p
    Polynomial u = x;                                  // 1. u(x) = x
    
    for (int m = 1; m <= n / 2; m++) {                 // 2. [n/2] раз
        u = PowMod(u, p, f);                           // 2.1. u = u^p mod f
        Polynomial d = Gcd(f, u - x);                  // 2.2. d = НОД(f, u - x)
        if (verbose)
            cout << "  m = " << m << ": u(x) = " << u.ToString()
                 << ",  d(x) = " << d.ToString() << "\n";
        if (!d.IsOne()) {                              // 2.3. d != 1 -> приводим
            res.irreducible = false;                   // показываем что приводим
            res.divisor = d;                           // сохраняем делитель НОД 
            res.info = "m = " + to_string(m);          // сохраняем номер итерации
            return res;
        }
    }
    res.irreducible = true;                            // 3. неприводим
    return res;
}

// Тест 2 на неприводимость
TestResult IrreducibilityTest2(const Polynomial & f, bool verbose = false)
{
    TestResult res;         //ответ 
    BN p = f.p;             //модуль поля
    int n = f.Deg();        //степень многочлена

    if (n < 1) { res.irreducible = false; res.info = "deg f < 1"; return res; }
    if (n == 1) { res.irreducible = true; res.info = "deg f = 1"; return res; }

    Polynomial x = Polynomial::X(p);    //многочлен x над полем p

    // x^(p^n) === x mod f
    // 1. u = x^(p^n) mod f; если u != x -> приводим
    BN e = PowBN(p, n);                             //e = p ^ n
    Polynomial u = PowMod(x, e, f);                 //вычисляем многочлен 
    if (verbose) cout << "  x^(p^" << n << ") mod f = " << u.ToString() << "\n";
    if (u != x) {
        res.irreducible = false;            //многочлен приводим
        res.info = "x^(p^n) != x (mod f)";  
        return res;
    }

    // 2. для каждого простого q | n
    vector<int> qs = PrimeDivisorsInt(n);   //простые делители степени n 
    for (int q : qs)                        //по очереди каждое q берем
    {
        BN eq = PowBN(p, n / q);                       // считаем n/q и возводим p в эту степень
        u = PowMod(x, eq, f);                          // 2.1. u = x^(p^(n/q)) mod f
        Polynomial d = Gcd(f, u - x);                  // 2.2. d = НОД(f, u - x)
        if (verbose)
            cout << "  q = " << q << ": x^(p^" << n / q << ") mod f = " << u.ToString()
                 << ",  d(x) = " << d.ToString() << "\n";
        if (!d.IsOne()) {                              // 2.3. -> приводим
            res.irreducible = false;
            res.divisor = d;
            res.info = "q = " + to_string(q);
            return res;
        }
    }
    res.irreducible = true;                            // 3. неприводим
    return res;
}

void CheckOne(const Polynomial & f, bool verbose)
{
    cout << "\nf(x) = " << f.ToString() << "   над Z_" << Dec(f.p)
         << ",  deg f = " << f.Deg() << "\n";

    cout << "\n[Тест 1]\n";
    TestResult r1 = IrreducibilityTest1(f, verbose);
    cout << "Ответ: " << (r1.irreducible ? "неприводим" : "приводим") << "\n";
    if (!r1.irreducible && !r1.divisor.IsZero()) {
        if (r1.divisor == f.Monic()) {
            cout << "НОД(f, x^(p^m) - x) = f: все неприводимые множители f имеют степень, делящую "
                 << r1.info << "\n";
        } else {
            Polynomial q = f / r1.divisor;
            cout << "Найден делитель: " << r1.divisor.ToString() << "\n";
            cout << "f(x) = (" << r1.divisor.ToString() << ") * (" << q.ToString() << ")\n";
        }
    }

    cout << "\n[Тест 2]\n";
    TestResult r2 = IrreducibilityTest2(f, verbose);
    cout << "Ответ: " << (r2.irreducible ? "неприводим" : "приводим") << "\n";
    if (!r2.irreducible) {
        if (!r2.divisor.IsZero() && r2.divisor != f.Monic())
            cout << "Найден делитель: " << r2.divisor.ToString() << "\n";
        else if (!r2.divisor.IsZero())
            cout << "НОД = f (собственный делитель тестом 2 не выделен, " << r2.info << ")\n";
        else cout << "(делитель тестом 2 не найден: " << r2.info << ")\n";
    }
}

// ---------------- Все многочлены из задания ----------------

struct Case { int p; string coeffs; bool irreducible; };

vector<Case> TaskCases()
{
    return {
        // Z_2: неприводимые
        {2, "1000 1110 1", true}, {2, "1001 0101 1", true}, {2, "1001 0110 1", true},
        {2, "1000 0001 001", true}, {2, "1000 0011 011", true}, {2, "1000 1101 1", true},
        {2, "1001 1100 1", true}, {2, "1000 0001 111", true}, {2, "1000 0011 101", true},
        {2, "1000 0110 101", true},
        // Z_2: приводимые
        {2, "1001 1101 1", false}, {2, "1000 1111 1", false}, {2, "1000 1001 1", false},
        {2, "1001 1110 1", false}, {2, "1001 0001 1", false}, {2, "1000 0001 011", false},
        {2, "1000 0001 101", false}, {2, "1000 0111 101", false}, {2, "1000 0101 111", false},
        {2, "1000 0110 111", false},
        // Z_3: неприводимые
        {3, "1000 21", true}, {3, "1002 11", true}, {3, "1000 012", true}, {3, "1000 022", true},
        {3, "1000 22", true}, {3, "1001 12", true}, {3, "1021 22", true}, {3, "1000 111", true},
        {3, "1000 121", true}, {3, "1000 201", true},
        // Z_3: приводимые
        {3, "1000 12", false}, {3, "1002 12", false}, {3, "1002 21", false}, {3, "1012 02", false},
        {3, "1021 02", false}, {3, "1000 011", false}, {3, "1000 122", false}, {3, "1000 112", false},
        {3, "1000 211", false}, {3, "1000 212", false},
        // Z_5: неприводимые
        {5, "1000 42", true}, {5, "1000 43", true}, {5, "1012 2", true}, {5, "1013 2", true},
        {5, "1000 41", true}, {5, "1000 44", true}, {5, "1001 24", true}, {5, "1000 2", true},
        {5, "1001 4", true}, {5, "1010 2", true},
        // Z_5: приводимые
        {5, "1000 31", false}, {5, "1000 34", false}, {5, "1000 21", false}, {5, "1001 12", false},
        {5, "1001 23", false}, {5, "1000 4", false}, {5, "1001 2", false}, {5, "1001 3", false},
        {5, "1011 2", false}, {5, "1012 4", false},
    };
}

void RunAll()
{
    int ok = 0, total = 0;
    for (const Case & cs : TaskCases()) {
        BN p = MakeBN(cs.p);
        Polynomial f = ParsePolynomial(cs.coeffs, p);
        TestResult r1 = IrreducibilityTest1(f);
        TestResult r2 = IrreducibilityTest2(f);
        bool good = (r1.irreducible == cs.irreducible) && (r2.irreducible == cs.irreducible);
        total++; if (good) ok++;

        cout << "Z_" << cs.p << "  " << f.ToString();
        cout << string(max(1, 34 - (int)f.ToString().size()), ' ');
        cout << "T1: " << (r1.irreducible ? "неприв." : "приводим")
             << "  T2: " << (r2.irreducible ? "неприв." : "приводим")
             << "  ожид.: " << (cs.irreducible ? "неприв." : "приводим")
             << (good ? "  OK" : "  MISMATCH");
        if (!r1.irreducible && !r1.divisor.IsZero() && r1.divisor != f.Monic())
            cout << "   делитель: " << r1.divisor.ToString();
        cout << "\n";
    }
    cout << "\nСовпало: " << ok << " / " << total << "\n";
}
}

void seventh_lab()
{
    cout << "Лабораторная работа 7: проверка многочлена над Z_p на неприводимость\n";
    cout << "1 - проверить свой многочлен\n";
    cout << "2 - прогнать все многочлены из задания\n";
    cout << "Выбор: ";
    int mode;
    if (!(cin >> mode) || (mode != 1 && mode != 2)) return;

    if (mode == 2) { lab7::RunAll(); return; }

    string pStr;
    cout << "p (простое): ";
    if (!(cin >> pStr) || pStr.find_first_not_of("0123456789") != string::npos) {
        cout << "p должно быть простым!\n";
        return;
    }
    BN p; p.decIn(pStr);
    BN t = MakeBN(5);
    if (p < MakeBN(2) || !p.MilRabTest(t)) { cout << "p должно быть простым!\n"; return; }

    cout << "Коэффициенты от старшего к младшему\n"
            "  (например \"1000 1110 1\" или через запятую \"1,0,12,3\"): ";
    string line;
    if (!getline(cin >> ws, line)) return;
    Polynomial f = ParsePolynomial(line, p);

    lab7::CheckOne(f, true);
}

// Лабораторная работа №8. Проверка многочлена из Z_p[x] на примитивность (§14).
//
// Тест на примитивность:
//   Вход: неприводимый f(x) степени n, разложение p^n - 1 = q1^e1 * ... * qk^ek.
//   1. Для i = 1..k: r(x) = x^((p^n - 1)/qi) mod f(x); если r(x) = 1 -> «не примитивный».
//   2. «примитивный».
//
// Перед тестом многочлен проверяется на неприводимость (тест 2 из §13),
// дополнительно вычисляется период (показатель) Op(f) — для сверки с таблицей задания.

namespace lab8
{
//один член разложения числа на простые множители q - число e - кратность числа
struct PrimePower { 
    BN q; 
    int e; 
}; 

// Разложение N на простые множители (векторы пар q, e)
vector<PrimePower> Factorize(BN N)
{
    vector<PrimePower> res;
    BN zero = MakeBN(0), one = MakeBN(1), two = MakeBN(2), t = MakeBN(10);

    auto addDivisor = [&](BN d) //позволяет убрать все вхождения  делителя и записать его кратность в пару
    {
        int e = 0;
        while (N != zero && (N % d) == zero) { N = N / d; e++; }
        if (e > 0) res.push_back({ d, e });
    };

    addDivisor(two);    //сначала убираем двойку
    BN d = MakeBN(3);   //потом будем убирать тройки и остальные простые
    while (N > one) {
        if (N.MilRabTest(t)) { res.push_back({ N, 1 }); break; }
        if (d * d > N) { res.push_back({ N, 1 }); break; }
        addDivisor(d);
        d = d + two;
    }
    return res;
}

//берем рразложение из функции выше и превращаем его в строку для вывода 
string FactorString(const vector<PrimePower> & fs)
{
    if (fs.empty()) return "1";
    string s;
    for (size_t i = 0; i < fs.size(); i++) {
        if (i) s += " * ";
        s += Dec(fs[i].q);
        if (fs[i].e > 1) s += "^" + to_string(fs[i].e);
    }
    return s;
}

// Тест 2 на неприводимость из прошлой лабораторной немного отличается тем что возвращает true or false
bool IsIrreducible(const Polynomial & f)
{
    BN p = f.p;
    int n = f.Deg();
    if (n < 1) return false;
    if (n == 1) return true;

    Polynomial x = Polynomial::X(p);
    if (PowMod(x, PowBN(p, n), f) != x) return false;
    for (int q : PrimeDivisorsInt(n)) {
        Polynomial u = PowMod(x, PowBN(p, n / q), f);
        if (!Gcd(f, u - x).IsOne()) return false;
    }
    return true;
}

// Тест на примитивность. f должен быть неприводимым.
// Проверяем примитивность неприводимого многочлена f с ненулевым свободным членом.
// fs — разложение числа p^n - 1 на простые множители.
bool PrimitivityTest(const Polynomial & f, const vector<PrimePower> & fs, bool verbose) {
    BN p = f.p;                           //модуль коэффициентов.
    int n = f.Deg();                      //степень многочлена f.
    BN N = PowBN(p, n) - MakeBN(1);        //максимальный возможный порядок x.
    Polynomial x = Polynomial::X(p);     //многочлен x с коэффициентами [0, 1].

    // Проверяем каждый различный простой делитель числа N.
    for (const PrimePower & pp : fs) {
        BN q = pp.q;                      // Берём простой делитель q из разложения.
        BN e = N / q;                     // Вычисляем проверяемую степень N/q.
        Polynomial r = PowMod(x, e, f);   // Находим остаток x^e при делении на f.

        if (verbose)                      // При подробном выводе показываем этот шаг.
            cout << "  q = " << Dec(q)    // Печатаем текущий простой делитель.
                 << ": x^" << Dec(e)      // Печатаем показатель степени.
                 << " mod f = " << r.ToString() << "\n"; // Печатаем остаток.

        // Если x^(N/q) ≡ 1 (mod f), порядок x меньше N.
        if (r.IsOne()) return false;
    }

    return true;                          // Все проверки пройдены, порядок x равен N.
}

//находим точный показатель (период) неприводимого f - наименьшее m с x^m = 1 (mod f).
// m | p^n - 1, поэтому стартуем с N и выкидываем простые множители, пока x^(m/q) = 1.
// f — неприводимый многочлен с ненулевым свободным членом.
// fs — разложение числа p^deg(f) - 1 на простые множители.
BN Period(const Polynomial & f, const vector<PrimePower> & fs) {
    BN p = f.p;                                // Берём модуль коэффициентов.
    BN m = PowBN(p, f.Deg()) - MakeBN(1);      // Начинаем с порядка всей группы.
    Polynomial x = Polynomial::X(p);          // Создаём многочлен x с вектором [0, 1].

    for (const PrimePower & pp : fs) {         // Перебираем простые множители исходного m.
        BN q = pp.q;                          // Берём очередной простой множитель.

        for (int i = 0; i < pp.e; i++) {       // Пробуем убрать до pp.e множителей q.
            BN cand = m / q;                  // Кандидат на меньший показатель.

            if (PowMod(x, cand, f).IsOne())    // Проверяем, даёт ли x^cand остаток 1.
                m = cand;                    // Да — сохраняем уменьшенный показатель.
            else
                break;                       // Дальше убирать этот q нельзя.
        }
    }

    return m;                                 // Возвращаем точный показатель.
}


enum Kind { PRIMITIVE, IRREDUCIBLE_NOT_PRIMITIVE, REDUCIBLE };

string KindName(Kind k)
{
    switch (k) {
        case PRIMITIVE: return "примитивный";
        case IRREDUCIBLE_NOT_PRIMITIVE: return "неприводимый, не примитивный";
        default: return "приводимый (не примитивный)";
    }
}

Kind Classify(const Polynomial & f, BN & period, vector<PrimePower> & fs, bool verbose)
{
    period = MakeBN(0);
    fs.clear();
    if (!IsIrreducible(f)) return REDUCIBLE;
    if (f.c.front() == period) {
        // Неприводимый f с нулевым свободным членом пропорционален x.
        // По соглашению §14 после удаления множителя x остаётся период 1.
        period = MakeBN(1);
        return IRREDUCIBLE_NOT_PRIMITIVE;
    }
    BN N = PowBN(f.p, f.Deg()) - MakeBN(1);
    fs = Factorize(N);
    if (verbose)
        cout << "p^n - 1 = " << Dec(f.p) << "^" << f.Deg() << " - 1 = " << Dec(N)
             << " = " << FactorString(fs) << "\n";
    bool prim = PrimitivityTest(f, fs, verbose);
    period = Period(f, fs);
    return prim ? PRIMITIVE : IRREDUCIBLE_NOT_PRIMITIVE;
}

// ---------------- Все многочлены из задания ----------------

struct Case { int p; string coeffs; Kind kind; QBASE period; };

vector<Case> TaskCases()
{
    const Kind P = PRIMITIVE, I = IRREDUCIBLE_NOT_PRIMITIVE, R = REDUCIBLE;
    return {
        // Z_2
        {2, "1000 1110 1", P, 255}, {2, "1001 0101 1", P, 255}, {2, "1001 0110 1", P, 255},
        {2, "1000 0001 001", P, 1023}, {2, "1000 0011 011", P, 1023},
        {2, "1000 1101 1", I, 51}, {2, "1001 1100 1", I, 17}, {2, "1000 0001 111", I, 341},
        {2, "1000 0011 101", I, 341}, {2, "1000 0110 101", I, 93},
        {2, "1001 1101 1", R, 0}, {2, "1000 1111 1", R, 0}, {2, "1000 1001 1", R, 0},
        {2, "1001 1110 1", R, 0}, {2, "1001 0001 1", R, 0}, {2, "1000 0001 011", R, 0},
        {2, "1000 0001 101", R, 0}, {2, "1000 0111 101", R, 0}, {2, "1000 0101 111", R, 0},
        {2, "1000 0110 111", R, 0},
        // Z_3
        {3, "1000 21", P, 242}, {3, "1002 11", P, 242}, {3, "1000 012", P, 728}, {3, "1000 022", P, 728},
        {3, "1000 22", I, 121}, {3, "1001 12", I, 121}, {3, "1021 22", I, 11}, {3, "1000 111", I, 364},
        {3, "1000 121", I, 364}, {3, "1000 201", I, 52},
        {3, "1000 12", R, 0}, {3, "1002 12", R, 0}, {3, "1002 21", R, 0}, {3, "1012 02", R, 0},
        {3, "1021 02", R, 0}, {3, "1000 011", R, 0}, {3, "1000 122", R, 0}, {3, "1000 112", R, 0},
        {3, "1000 211", R, 0}, {3, "1000 212", R, 0},
        // Z_5
        {5, "1000 42", P, 3124}, {5, "1000 43", P, 3124}, {5, "1012 2", P, 624}, {5, "1013 2", P, 624},
        {5, "1000 41", I, 1562}, {5, "1000 44", I, 781}, {5, "1001 24", I, 71}, {5, "1000 2", I, 16},
        {5, "1001 4", I, 312}, {5, "1010 2", I, 48},
        {5, "1000 31", R, 0}, {5, "1000 34", R, 0}, {5, "1000 21", R, 0}, {5, "1001 12", R, 0},
        {5, "1001 23", R, 0}, {5, "1000 4", R, 0}, {5, "1001 2", R, 0}, {5, "1001 3", R, 0},
        {5, "1011 2", R, 0}, {5, "1012 4", R, 0},
    };
}

void RunAll()
{
    int ok = 0, total = 0;
    for (const Case & cs : TaskCases()) {
        BN p = MakeBN(cs.p);
        Polynomial f = ParsePolynomial(cs.coeffs, p);
        BN period = MakeBN(0);
        vector<PrimePower> fs;
        Kind k = Classify(f, period, fs, false);

        bool good = (k == cs.kind) && (k == REDUCIBLE || period == MakeBN(cs.period));
        total++; if (good) ok++;

        string fstr = f.ToString();
        cout << "Z_" << cs.p << "  " << fstr << string(max(1, 30 - (int)fstr.size()), ' ')
             << KindName(k);
        if (k != REDUCIBLE) cout << ", показатель " << Dec(period) << " (ожид. " << cs.period << ")";
        cout << (good ? "  OK" : "  MISMATCH") << "\n";
    }
    cout << "\nСовпало: " << ok << " / " << total << "\n";
}
}

void eighth_lab()
{
    cout << "Лабораторная работа 8: проверка многочлена над Z_p на примитивность\n";
    cout << "1 - проверить свой многочлен\n";
    cout << "2 - прогнать все многочлены из задания\n";
    cout << "Выбор: ";
    int mode;
    if (!(cin >> mode) || (mode != 1 && mode != 2)) return;

    if (mode == 2) { lab8::RunAll(); return; }

    string pStr;
    cout << "p (простое): ";
    if (!(cin >> pStr) || pStr.find_first_not_of("0123456789") != string::npos) {
        cout << "p должно быть простым!\n";
        return;
    }
    BN p; p.decIn(pStr);
    BN t = MakeBN(5);
    if (p < MakeBN(2) || !p.MilRabTest(t)) { cout << "p должно быть простым!\n"; return; }

    cout << "Коэффициенты от старшего к младшему\n"
            "  (например \"1000 1110 1\" или через запятую \"1,0,12,3\"): ";
    string line;
    if (!getline(cin >> ws, line)) return;
    Polynomial f = ParsePolynomial(line, p);

    cout << "\nf(x) = " << f.ToString() << "   над Z_" << Dec(p) << ",  deg f = " << f.Deg() << "\n";

    BN period = MakeBN(0);
    vector<lab8::PrimePower> fs;
    lab8::Kind k = lab8::Classify(f, period, fs, true);

    if (k == lab8::REDUCIBLE) {
        cout << "f(x) приводим => не примитивный (тест применим только к неприводимым)\n";
        return;
    }
    cout << "Ответ: " << lab8::KindName(k) << "\n";
    cout << "Период (показатель) Op(f) = " << Dec(period) << "\n";
}

int main()
{
    //first_lab();

    //second_lab();

    // third_lab();

    //fourth_lab_P0();

    //fourth_lab_P1();

    //fifth_gelfond();

    //pPollardSixth();

    //seventh_lab();

    eighth_lab();
    
    return 0;
}
