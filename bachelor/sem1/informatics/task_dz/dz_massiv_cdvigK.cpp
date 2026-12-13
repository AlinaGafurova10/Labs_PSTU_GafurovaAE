#include <iostream>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");
    int n,k;
    cout << "Введите кол-во элементов массива:" << endl;
    cin >> n;
    int a[100], res[100];
    cout << "Введите" << n << "элементов:"<< endl;
    for(int i =0; i< n; i++){
        cin >> a[i];
    }
    cout << "Введите К:" << endl;
    cin >> k;
    k = k % n;
    for(int i=0;i<n;i++){
        res[(i-k+n)%n] = a[i];
    }
    cout << "Результат:"<< endl;
    for(int i = 0; i < n; i++){
        cout << res[i] << " ";
    }
    cout << endl;

    return 0;
}