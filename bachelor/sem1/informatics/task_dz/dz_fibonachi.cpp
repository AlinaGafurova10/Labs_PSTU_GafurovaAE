#include <iostream>
#include <clocale>

using namespace std;

long long fibonachi(int count, long long a = 0, long long b = 1){
    if(count <= 0) return 0;
    
    cout << a << ' ';

    return a + fibonachi(count - 1, b, a + b);
}

int main(){
    setlocale(LC_ALL, ".65001");
    int n = 10;
    
    long long sum = fibonachi(n);
    
    cout << endl;
    cout << "Сумма первых " << n << " чисел Фибоначчи: " << sum << endl;
    
    return 0;
}