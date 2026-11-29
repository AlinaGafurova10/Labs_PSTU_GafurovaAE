#include <iostream>
#include <fstream>
#include <string>
#include <clocale>

using namespace std;

// Функция формирования файла F1
void createFileF1(const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Ошибка создания файла " << filename << endl;
        return;
    }
    out << "1. Первая строка текста для лабораторной работы.\n";
    out << "2. Вторая строка содержит много согласных букв.\n";
    out << "3. Третья строка, просто тестовый текст.\n";
    out << "4. Четвертая строка, приветствую мир программирования.\n";
    out << "5. Пятая строка, изучаем файловый ввод и вывод.\n";
    out << "6. Шестая строка, работа со строковыми данными.\n";
    out << "7. Седьмая строка, использование потоков ifstream и ofstream.\n";
    out << "8. Восьмая строка, подсчет символов в файле.\n";
    out << "9. Девятая строка, проверка работы алгоритма.\n";
    out << "10. Десятая строка, успешное завершение формирования файла.\n";
    out.close();
    cout << "Файл " << filename << " успешно создан.\n";
}

// Функция печати содержимого файла
void printFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Ошибка открытия файла " << filename << " для чтения." << endl;
        return;
    }
    string line;
    int lineNum = 1;
    while (getline(in, line)) {
        cout << lineNum++ << ": " << line << endl;
    }
    in.close();
}

// Функция копирования строк с N по K
void copyLines(const string& inFilename, const string& outFilename, int N, int K) {
    ifstream in(inFilename);
    ofstream out(outFilename);
    
    if (!in.is_open() || !out.is_open()) {
        cerr << "Ошибка открытия файлов для копирования." << endl;
        return;
    }
    
    string line;
    int currentLine = 1;
    while (getline(in, line)) {
        if (currentLine >= N && currentLine <= K) {
            out << line << "\n";
        }
        if (currentLine > K) {
            break; // Оптимизация: прекращаем чтение, если диапазон пройден
        }
        currentLine++;
    }
    in.close();
    out.close();
    cout << "Строки с " << N << " по " << K << " скопированы в " << outFilename << ".\n";
}

// Функция подсчета согласных букв в файле
int countConsonants(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Ошибка открытия файла " << filename << " для подсчета." << endl;
        return -1;
    }
    
    // Набор всех согласных букв (русские и английские, строчные и прописные)
    const string consonants = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩbcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    int count = 0;
    char ch;
    
    while (in.get(ch)) {
        if (consonants.find(ch) != string::npos) {
            count++;
        }
    }
    in.close();
    return count;
}

int main() {
    setlocale(LC_ALL, ".65001"); 
    
    string f1 = "F1.txt";
    string f2 = "F2.txt";
    int N, K;

    // Создание файла
    createFileF1(f1);
    
    cout << "\nСодержимое исходного файла " << f1 << ":\n";
    printFile(f1);
    
    // Ввод диапазона
    cout << "\nВведите номер начальной строки N (от 1 до 10): ";
    cin >> N;
    cout << "Введите номер конечной строки K (от N до 10): ";
    cin >> K;
    
    if (N < 1 || K > 10 || N > K) {
        cout << "Ошибка: некорректный диапазон строк!\n";
        return 1;
    }
    
    // Копирование
    copyLines(f1, f2, N, K);
    
    cout << "\nСодержимое результирующего файла " << f2 << ":\n";
    printFile(f2);
    
    // Подсчет согласных
    int consonantCount = countConsonants(f2);
    if (consonantCount != -1) {
        cout << "\nРезультат: Количество согласных букв в файле " << f2 << " равно " << consonantCount << ".\n";
    }
    
    return 0;
}