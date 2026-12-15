#include <iostream>
#include <cstring>
#include <cmath>
#include <climits>
#include <cstdarg>
#include <clocale>

using namespace std;

// Задание 1
struct Person {
    char surname[30];
    char address[50];
    int  age;
};

void initPerson(Person &p,
                const char *fam   = "Иванов",
                const char *adres = "Москва, ул. Тверская, 1",
                int         vozr  = 18)
{
    strcpy(p.surname, fam);
    strcpy(p.address, adres);
    p.age = vozr;
    cout << "Фамилия: " << p.surname
         << "; Адрес: " << p.address
         << "; Возраст: " << p.age << endl;
}

// Задание 2
int maxOdd(int n, ...)
{
    va_list ap;
    va_start(ap, n);
    int m = INT_MIN;
    for (int i = 1; i <= n; ++i) {
        int v = va_arg(ap, int);
        if (i % 2 == 1 && v > m) m = v;
    }
    va_end(ap);
    return m;
}

// Задание 3
void sortSel(int a[], int n)
{
    for (int i = 0; i < n - 1; ++i) {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        int t = a[i]; a[i] = a[k]; a[k] = t;
    }
}
void sortSel(double a[], int n)
{
    for (int i = 0; i < n - 1; ++i) {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        double t = a[i]; a[i] = a[k]; a[k] = t;
    }
}
void sortSel(char a[], int n)
{
    for (int i = 0; i < n - 1; ++i) {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        char t = a[i]; a[i] = a[k]; a[k] = t;
    }
}
void printArr(int a[], int n)    { for (int i = 0; i < n; ++i) cout << a[i] << " "; cout << "\n"; }
void printArr(double a[], int n) { for (int i = 0; i < n; ++i) cout << a[i] << " "; cout << "\n"; }
void printArr(char a[], int n)   { for (int i = 0; i < n; ++i) cout << a[i] << " "; cout << "\n"; }

// Задание 4
template <class T>
void sortSelT(T a[], int n)
{
    for (int i = 0; i < n - 1; ++i) {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        T t = a[i]; a[i] = a[k]; a[k] = t;
    }
}

// Задание 5
typedef double (*fptr)(double);

double F(double x)     { return 0.25*x*x*x + x - 1.2502; }
double dF(double x)    { return 0.75*x*x + 1.0; }
double gIter(double x) { return 1.2502 - 0.25*x*x*x; }

double bisect(fptr f, double a, double b, double eps, int &iter)
{
    double x; iter = 0;
    while (b - a > eps) {
        x = 0.5*(a + b);
        if (f(a)*f(x) <= 0.0) b = x; else a = x;
        ++iter;
    }
    return 0.5*(a + b);
}

double newton(fptr f, fptr df, double x0, double eps, int &iter)
{
    iter = 0;
    double x1 = x0 - f(x0)/df(x0); ++iter;
    while (fabs(x1 - x0) >= eps) {
        x0 = x1;
        x1 = x0 - f(x0)/df(x0); ++iter;
    }
    return x1;
}

double iterate(fptr g, double x0, double eps, int &iter)
{
    iter = 0;
    double x1 = g(x0); ++iter;
    while (fabs(x1 - x0) >= eps) {
        x0 = x1;
        x1 = g(x0); ++iter;
    }
    return x1;
}

int main()
{
    setlocale(LC_ALL, ".65001");
    const double eps = 0.0001;

    cout << "=== Задание 1 (умалчиваемые параметры) ===\n";
    Person p;
    initPerson(p);
    initPerson(p, "Петров");
    initPerson(p, "Сидоров", "СПб, Невский пр., 20");
    initPerson(p, "Смирнов", "Казань, ул. Баумана, 5", 30);

    cout << "\n=== Задание 2 (переменное число параметров) ===\n";
    cout << "maxOdd(5, 3,7,2,9,4)     = " << maxOdd(5, 3, 7, 2, 9, 4) << "\n";
    cout << "maxOdd(4, 10,5,3,8)      = " << maxOdd(4, 10, 5, 3, 8) << "\n";
    cout << "maxOdd(6, -1,5,4,7,9,2)  = " << maxOdd(6, -1, 5, 4, 7, 9, 2) << "\n";

    cout << "\n=== Задание 3 (перегрузка) ===\n";
    int    ai[5] = {5, 2, 8, 1, 4};
    double ad[5] = {3.3, -1.2, 0.5, 2.1, -0.3};
    char   ac[7] = "qweasd";
    sortSel(ai, 5); cout << "int:    "; printArr(ai, 5);
    sortSel(ad, 5); cout << "double: "; printArr(ad, 5);
    sortSel(ac, 6); cout << "char:   "; printArr(ac, 6);

    cout << "\n=== Задание 4 (шаблон) ===\n";
    int    bi[5] = {5, 2, 8, 1, 4};
    double bd[5] = {3.3, -1.2, 0.5, 2.1, -0.3};
    char   bc[7] = "qweasd";
    
    // Вызов шаблона без явного указания типа в угловых скобках
    sortSelT(bi, 5);    cout << "int:    "; printArr(bi, 5);
    sortSelT(bd, 5);    cout << "double: "; printArr(bd, 5);
    sortSelT(bc, 6);    cout << "char:   "; printArr(bc, 6);

    cout << "\n=== Задание 5 (решение уравнения 0.25x^3 + x - 1.2502 = 0, [0;2]) ===\n";
    int it;
    double x1 = bisect(F, 0.0, 2.0, eps, it);
    cout << "Половинное деление: x = " << x1 << ", F(x) = " << F(x1)
         << ", шагов = " << it << "\n";
    double x2 = newton(F, dF, 2.0, eps, it);
    cout << "Метод Ньютона:      x = " << x2 << ", F(x) = " << F(x2)
         << ", шагов = " << it << "\n";
    double x3 = iterate(gIter, 1.0, eps, it);
    cout << "Метод итераций:     x = " << x3 << ", F(x) = " << F(x3)
         << ", шагов = " << it << "\n";
    cout << "Точное значение:    x = 1.0001\n";
    return 0;
}