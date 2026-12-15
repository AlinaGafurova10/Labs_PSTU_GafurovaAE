#include <iostream>
#include <cstring>
#include <cmath>
#include <cstdarg>
#include <iomanip>
#include <clocale>

using namespace std;

// ЗАДАНИЕ 1 
struct Student {
    char fam[30];    // фамилия
    int  kurs;       // курс
    char grup[10];   // группа
};

// функция с умалчиваемыми параметрами (структурированный тип)
void initStudent(Student &s, const char *fam = "Иванов",
                 int kurs = 1, const char *grup = "ИСП-21")
{
    strcpy(s.fam, fam);
    s.kurs  = kurs;
    strcpy(s.grup, grup);
}

void printStudent(const Student &s)
{
    cout << "  Фамилия: " << s.fam
         << ", курс: "   << s.kurs
         << ", группа: " << s.grup << endl;
}

// ЗАДАНИЕ 2 
// максимум среди параметров, стоящих на чётных местах (нумерация с 1)
// count - количество чисел после count (признак конца списка)
int maxEven(int count, ...)
{
    va_list ap;
    va_start(ap, count);
    int m = 0; bool found = false;
    for (int i = 1; i <= count; ++i) {
        int v = va_arg(ap, int);
        if (i % 2 == 0) {                 // чётное место
            if (!found || v > m) { m = v; found = true; }
        }
    }
    va_end(ap);
    return found ? m : 0;   // 0, если чётных мест нет
}

// ЗАДАНИЕ 3 
// перегрузки: удаление первого вхождения ключа из динамического массива
int* removeKey(int *a, int n, int key, int &newN)
{
    int pos = -1;
    for (int i = 0; i < n; ++i) if (a[i] == key) { pos = i; break; }
    if (pos == -1) { newN = n; return a; }
    int *b = new int[n - 1];
    for (int i = 0, j = 0; i < n; ++i) if (i != pos) b[j++] = a[i];
    delete[] a; newN = n - 1; return b;
}

double* removeKey(double *a, int n, double key, int &newN)
{
    int pos = -1;
    for (int i = 0; i < n; ++i) if (a[i] == key) { pos = i; break; }
    if (pos == -1) { newN = n; return a; }
    double *b = new double[n - 1];
    for (int i = 0, j = 0; i < n; ++i) if (i != pos) b[j++] = a[i];
    delete[] a; newN = n - 1; return b;
}

char* removeKey(char *a, int n, char key, int &newN)
{
    int pos = -1;
    for (int i = 0; i < n; ++i) if (a[i] == key) { pos = i; break; }
    if (pos == -1) { newN = n; return a; }
    char *b = new char[n - 1];
    for (int i = 0, j = 0; i < n; ++i) if (i != pos) b[j++] = a[i];
    delete[] a; newN = n - 1; return b;
}

// ЗАДАНИЕ 4 
// шаблон вместо трёх перегрузок
template <class T>
T* removeKeyTpl(T *a, int n, T key, int &newN)
{
    int pos = -1;
    for (int i = 0; i < n; ++i) if (a[i] == key) { pos = i; break; }
    if (pos == -1) { newN = n; return a; }
    T *b = new T[n - 1];
    for (int i = 0, j = 0; i < n; ++i) if (i != pos) b[j++] = a[i];
    delete[] a; newN = n - 1; return b;
}

// ЗАДАНИЕ 5 
typedef double (*EqFunc)(double);   // тип-указатель на функцию уравнения

double F(double x)   { return x - 2.0 + sin(1.0 / x); }  // само уравнение
double phi(double x) { return 2.0 - sin(1.0 / x); }      // x = phi(x)

// метод итераций; уравнение передаётся через указатель на функцию
double rootIteration(EqFunc f, double x0, double eps, int &n)
{
    double x1; n = 0;
    do {
        x1 = (*f)(x0);
        ++n;
        cout << "  n=" << setw(2) << n << "  x_n=" << fixed << setprecision(6)
             << x1 << "   |x_n-x_(n-1)|=" << fabs(x1 - x0) << endl;
        if (fabs(x1 - x0) <= eps) break;
        x0 = x1;
    } while (n < 1000);
    return x1;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "== Задание 1: параметры по умолчанию ==\n";
    Student a, b, c, d;
    initStudent(a);                          // все параметры опущены
    initStudent(b, "Петров");                // опущены курс и группа
    initStudent(c, "Сидоров", 3);            // опущена группа
    initStudent(d, "Кузнецов", 2, "ИСП-22"); // все параметры явные
    printStudent(a); printStudent(b); printStudent(c); printStudent(d);

    cout << "\n== Задание 2: переменное число параметров ==\n";
    cout << "maxEven(4, 10, 3, 7, 5)  = " << maxEven(4, 10, 3, 7, 5)  << endl;
    cout << "maxEven(6, 1, 9, 2, 4, 8, 5) = " << maxEven(6, 1, 9, 2, 4, 8, 5) << endl;
    cout << "maxEven(3, 6, 2, 4)      = " << maxEven(3, 6, 2, 4)      << endl;

    cout << "\n== Задание 3: перегруженные функции (удаление по ключу) ==\n";
    int n;
    int *ai = new int[5]{1, 2, 3, 2, 4};
    ai = removeKey(ai, 5, 2, n);
    cout << "int:   "; for (int i = 0; i < n; ++i) cout << ai[i] << " "; cout << endl; delete[] ai;

    double *ad = new double[5]{1.5, 3.5, 2.0, 3.5, 4.0};
    ad = removeKey(ad, 5, 3.5, n);
    cout << "double: "; for (int i = 0; i < n; ++i) cout << ad[i] << " "; cout << endl; delete[] ad;

    char *ac = new char[4]{'a', 'b', 'c', 'b'};
    ac = removeKey(ac, 4, 'b', n);
    cout << "char:  "; for (int i = 0; i < n; ++i) cout << ac[i] << " "; cout << endl; delete[] ac;

    cout << "\n== Задание 4: шаблон функции ==\n";
    int *bi = new int[4]{7, 1, 7, 9};
    bi = removeKeyTpl(bi, 4, 7, n);
    cout << "int:   "; for (int i = 0; i < n; ++i) cout << bi[i] << " "; cout << endl; delete[] bi;

    char *bc = new char[3]{'x', 'y', 'z'};
    bc = removeKeyTpl(bc, 3, 'y', n);
    cout << "char:  "; for (int i = 0; i < n; ++i) cout << bc[i] << " "; cout << endl; delete[] bc;

    cout << "\n== Задание 5: метод итераций, x-2+sin(1/x)=0, [1;2] ==\n";
    const double eps = 0.00001;
    int iter;
    double x = rootIteration(phi, 1.0, eps, iter);   // phi передаётся как указатель
    cout << "Корень x = " << fixed << setprecision(5) << x
         << ", итераций = " << iter << endl;
    cout << "Невязка F(x) = " << setprecision(8) << F(x) << endl;
    cout << "Точное значение 1.3077, погрешность = "
         << setprecision(5) << fabs(x - 1.3077) << endl;
    return 0;
}