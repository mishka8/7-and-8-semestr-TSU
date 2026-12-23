#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;
using namespace std::chrono;

void print(const vector<int> &arr)//вывод массива
{
    for (int x : arr)
        cout << x << " ";

    cout << endl;
}

//radix sort - алгоритм сортировки основанный на последовательной обработке
//отдельных битов двоичного представления числа 
//в моей программе обработка с младшего бита до старшего т.к. числа типа int то проверяется 32 бита
//сложность O(k * n) k - количество бит числа n - количество элементов массива
// 1. Выбирает текущий бит.
// 2. Просматривает все элементы массива.
// 3. Разделяет числа на две группы:
//    - первая группа — числа, у которых текущий бит равен 0;
//    - вторая группа — числа, у которых текущий бит равен 1.
// 4. Объединяет группы, сначала нули, затем единицы.
// 5. Переходит к следующему биту.

void bit_sort_cpp(int *arr, int n, int *temp) //побитовая сортировка
{
    for (int bit = 0; bit < 32; bit++) //перебираем 32 бита 
    {
        int count = 0; // количество элементов с нулевым текущим битом 

        // Инвертируем знаковый бит, чтобы отрицательные числа шли первыми
        // счиатем нулевые биты 
        for (int i = 0; i < n; i++)
        {
            unsigned int key = arr[i] ^ 0x80000000u; //шеснадцеричное число у котрого 1 в старшем бите

            if (((key >> bit) & 1) == 0) //сдвигаем число вправо на bit позиций и выделяем последний бит
                count++;
        }

        int zero = 0; //индекс для записи элементов с 0
        int one = count; //для записи элементов с 1

        for (int i = 0; i < n; i++) //распределяем элементы
        {
            unsigned int key = arr[i] ^ 0x80000000u; 

            if (((key >> bit) & 1) == 0) //смотрим значение теукщего бита и записываем элементы в свои группы
                temp[zero++] = arr[i];
            else
                temp[one++] = arr[i];
        }

        for (int i = 0; i < n; i++) //копируем временный массив в наш исходный массив 
            arr[i] = temp[i];
    }
}

// GCC, x86-64, синтаксис AT&T. Все циклы сортировки выполняются в ASM.
// rsi = arr, rdi = temp, ecx = bit, edx = i, r9d = count.
// r10d и r11d хранят позиции записи для нулей и единиц.
void bit_sort_asm(int *arr, int n, int *temp)
{
    __asm__ volatile (R"asm(
        xorl %%ecx, %%ecx           #bit = 0
    1:
        xorl %%r9d, %%r9d           #начало прохода по текущему биту count = 0
        xorl %%edx, %%edx           # i = 0
    2:
        cmpl %[n], %%edx                #подчет нулей сравниваем i c n 
        jge 4f                          #переход на метку которая впереди forward если i >= n переходим к распределению
        movl (%%rsi, %%rdx, 4), %%eax   #читаем arr[i] один int - 4 байта
        xorl $0x80000000, %%eax         #инвертируем знаковый бит
        shrl %%cl, %%eax                #сдвигаем вправо на bit, CL хранит младшие 8 бит ECX
        andl $1, %%eax                  #оставляем младший бит 
        jnz 3f                          #если бит равен 1 то пропускаем count++
        incl %%r9d                      #count++
    3:
        incl %%edx                  #i++
        jmp 2b                      #переход на метку которая сзади backward назад на метку 2 подчитывать нули

    4:                              #готов индексы zero и one 
        xorl %%r10d, %%r10d         #zero = 0
        movl %%r9d, %%r11d          #one = count
        xorl %%edx, %%edx           #i = 0

    5:                              #распределеям элементы слева направо в массив сохраняем порядок внутри групп
        cmpl %[n], %%edx            #сравниваем i c n 
        jge 7f                      #если все элементы записали переходим к копированию 
        movl (%%rsi, %%rdx, 4), %%ebx   #ebx - исходное число 
        movl %%ebx, %%eax               #вычисляем ключ 
        xorl $0x80000000, %%eax         #инвертируем бит
        shrl %%cl, %%eax                #сдвигаем бит вправо 
        andl $1, %%eax                  #выделяем бит 
        jnz 6f                          #если бит равен 1 идем к метке 6
        movl %%ebx, (%%rdi, %%r10, 4)   #tmp[zero] = arr[i]
        incl %%r10d                     #zero++
        incl %%edx                      #i++
        jmp 5b                          #продолжаем распределять

    6:                                  #запись в группу единиц
        movl %%ebx, (%%rdi, %%r11, 4)   #tmp[one] = arr[i]
        incl %%r11d                     #one++
        incl %%edx                      #i++
        jmp 5b                          #продолжаем распределять

    7:                                  #подготовка к копированию
        xorl %%edx, %%edx               #i = 0

    8:                                  #цикл копирования 
        cmpl %[n], %%edx                #сравнение i и n 
        jge 9f                          #если i >= n переходим к следующему биту
        movl (%%rdi, %%rdx, 4), %%eax   #читаем tmp[i]
        movl %%eax, (%%rsi, %%rdx, 4)   #записываем в arr[i]
        incl %%edx                      #i++
        jmp 8b                          

    9:                                  #завершение
        incl %%ecx                      #bit++
        cmpl $32, %%ecx                 #проверка прошли ли все 32 бита 
        jl 1b                           #если нет то к метке 1
    )asm"
        :
        : "S"(arr), "D"(temp), [n] "r"(n)
        : "rax", "rbx", "rcx", "rdx", "r9", "r10", "r11", "memory", "cc"
    );
}

//замеряет скорость работы сортировок 
//создаёт рандомные массивы, делает эталонный массив с помощью стандартной сортировки
//запускаем обе сортировки по три раза для подсчета среднего времени
//выводим результаты
void benchmark(int n, mt19937 &gen)
{
    vector<int> arr(n), temp(n);
    uniform_int_distribution<int> number(-1000000, 1000000);

    for (int i = 0; i < n; i++)
        arr[i] = number(gen);

    vector<int> reference = arr;
    sort(reference.begin(), reference.end());

    double time_cpp = 0;
    double time_asm = 0;
    bool cpp_ok = true;
    bool asm_ok = true;
    bool same = true;

    for (int k = 0; k < 3; k++)
    {
        vector<int> a = arr;
        vector<int> b = arr;

        auto start = steady_clock::now();
        bit_sort_cpp(a.data(), n, temp.data());
        auto finish = steady_clock::now();
        time_cpp += duration<double, milli>(finish - start).count();

        start = steady_clock::now();
        bit_sort_asm(b.data(), n, temp.data());
        finish = steady_clock::now();
        time_asm += duration<double, milli>(finish - start).count();

        if (a != reference) cpp_ok = false;
        if (b != reference) asm_ok = false;
        if (a != b) same = false;   
    }

    time_cpp /= 3;
    time_asm /= 3;

    cout << setw(10) << n
         << " | " << setw(12) << time_cpp
         << " | " << setw(12) << time_asm
         << " | " << setw(12) << time_cpp - time_asm
         << " | " << setw(5) << (cpp_ok ? "OK" : "FAIL")
         << " | " << setw(5) << (asm_ok ? "OK" : "FAIL")
         << " | " << setw(5) << (same ? "YES" : "NO") << endl;
}

int main()
{
    vector<int> a = {12, -5, 0, 7, -18, 3, -1, 9};
    vector<int> b = a; // Копия исходного массива для ASM
    const int size = static_cast<int>(a.size());
    vector<int> temp(size);

    cout << "Исходный массив: ";
    print(a);

    bit_sort_cpp(a.data(), size, temp.data());
    cout << "После C++:       ";
    print(a);

    bit_sort_asm(b.data(), size, temp.data());
    cout << "После ASM:       ";
    print(b);
    cout << endl;

    int n;
    cout << "Введите максимальное количество элементов n: ";

    if (!(cin >> n) || n <= 0)
    {
        cout << "Некорректный размер массива." << endl;
        return 1;
    }

    cout << "\nСреднее время за 3 запуска, мс. Разность = C++ минус ASM.\n"
         << "OK означает совпадение с std::sort. Equal сравнивает C++ и ASM.\n\n"
         << "         n |       C++ ms |       ASM ms |      Diff ms |   C++ |   ASM | Equal\n"
         << "-----------+--------------+--------------+--------------+-------+-------+------\n";
    cout << fixed << setprecision(6);

    mt19937 gen(42);//для псевдо сллучайных чисел

    // Например, для миллиона получим 1, 10, 100, 1000, 10000, 100000 и 1000000.
    for (int divisor = 1000000; divisor >= 1; divisor /= 10)
    {
        int size = n / divisor;
        if (size > 0)
            benchmark(size, gen);
    }

    return 0;
}
