
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

const int N = 8;

vector<int>  colOfRow(N, -1);      // colOfRow[r] = столбец ферзя в строке r (-1 = нет)
vector<bool> usedCol(N, false);    // занятые столбцы
vector<bool> usedD1(2 * N, false); // главные диагонали (r + c)
vector<bool> usedD2(2 * N, false); // побочные диагонали (r - c + N - 1)

int step = 0; // счётчик шагов визуализации

// Проверяет, бьётся ли клетка (r,c) каким-либо уже стоящим ферзём
bool isAttacked(int r, int c) {
    for (int i = 0; i < N; ++i) {
        if (colOfRow[i] == -1) continue;
        int qc = colOfRow[i];
        if (qc == c) return true;                       // тот же столбец
        if (abs(i - r) == abs(qc - c)) return true;     // диагональ
    }
    return false;
}

// Рисует текущее состояние доски
// lastRow/lastCol — координаты последнего хода (-1/-1 если нет)
// msg — поясняющее сообщение
void draw(int lastRow, int lastCol, const string& msg) {
    ++step;
    // «очистка» экрана
    for (int i = 0; i < 25; ++i) cout << "\n";

    cout << "=== ШАГ " << step << " ===\n";
    cout << msg << "\n\n";

    // Шапка: номера столбцов
    cout << "        ";
    for (int c = 0; c < N; ++c) cout << " " << (c + 1);
    cout << "\n";

    for (int r = 0; r < N; ++r) {
        cout << "  строка " << (r + 1) << " ";
        for (int c = 0; c < N; ++c) {
            if (colOfRow[r] == c) {
                if (r == lastRow && c == lastCol)
                    cout << " [@]";   // последний ход — выделен
                else
                    cout << " [Q]";   // обычный ферзь
            } else if (isAttacked(r, c)) {
                cout << " [x]";       // клетка под боем
            } else {
                cout << "  .";        // свободная клетка
            }
        }
        cout << "\n";
    }

    cout << "\n[Enter] — следующий шаг...";
    cin.get();
}

// Рекурсивный поиск с возвратом. Возвращает true, если решение найдено.
bool solve(int row) {
    // Базовый случай: все 8 строк заполнены — решение готово
    if (row == N) {
        draw(-1, -1, "★ РЕШЕНИЕ НАЙДЕНО! Все 8 ферзей расставлены без конфликтов. ★");
        return true;
    }

    bool anyPlaced = false; // удалось ли поставить хотя бы одного ферзя в этой строке

    for (int c = 0; c < N; ++c) {
        if (!usedCol[c] && !usedD1[row + c] && !usedD2[row - c + N - 1]) {
            anyPlaced = true;

            // --- ставим ферзя ---
            colOfRow[row] = c;
            usedCol[c] = usedD1[row + c] = usedD2[row - c + N - 1] = true;

            string msg = "Ставлю ферзя: строка " + to_string(row + 1)
                       + ", столбец " + to_string(c + 1);
            draw(row, c, msg);

            // Рекурсивный спуск — пытаемся заполнить следующие строки
            if (solve(row + 1)) return true;

            // --- ОТКАТ (backtrack) ---
            usedCol[c] = usedD1[row + c] = usedD2[row - c + N - 1] = false;
            colOfRow[row] = -1;

            string msg2 = "ОТКАТ: убираю ферзя из строки " + to_string(row + 1)
                        + ", столбец " + to_string(c + 1)
                        + " — дальше по этой ветке решения нет";
            draw(row, c, msg2);
        }
    }

    // Если ни один столбец не подошёл — тупик
    if (!anyPlaced) {
        string msg = "ТУПИК в строке " + to_string(row + 1)
                   + ": все 8 столбцов под боем, откатываюсь на строку "
                   + to_string(row);
        draw(-1, -1, msg);
    }

    return false;
}

int main() {
    setlocale(LC_ALL, ".65001");

    cout << "=== Задача о восьми ферзях: пошаговый поиск решения ===\n\n";
    cout << "Обозначения на доске:\n";
    cout << "  [@] — последний поставленный ферзь (текущий ход)\n";
    cout << "  [Q] — ферзь, уже стоящий на доске\n";
    cout << "  [x] — клетка под боем одного из ферзей\n";
    cout << "  [.] — свободная клетка\n\n";
    cout << "Алгоритм идёт по строкам сверху вниз (1 → 8).\n";
    cout << "В каждой строке перебирает столбцы слева направо (1 → 8).\n";
    cout << "Если поставить некуда — откатывается назад (backtracking).\n";
    cout << "Программа остановится на ПЕРВОМ найденном решении.\n\n";
    cout << "[Enter] — начать поиск...\n";
    cin.get();

    solve(0);

    cout << "\nПоиск завершён.\n";
    cout << "Всего шагов визуализации: " << step << "\n";
    return 0;
}


/*
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <clocale>

using namespace std;

const int N = 8;

// визуализация (спрашивается у пользователя)
string emptySym = ".";   // значок пустой клетки
string queenSym = "Q";   // значок ферзя
int cellW = 1;           // ширина клетки (для выравнивания)

// состояние поиска
vector<int>  colOfRow(N, -1);      // colOfRow[r] — столбец ферзя в строке r
vector<bool> usedCol(N, false);    // занятые столбцы
vector<bool> usedD1(2 * N, false); // главные диагонали: r + c
vector<bool> usedD2(2 * N, false); // побочные диагонали: r - c + N - 1

long long solutions = 0; // число готовых решений
long long nodes     = 0; // число посещённых узлов дерева поиска

bool canPlace(int r, int c) {
    return !usedCol[c] && !usedD1[r + c] && !usedD2[r - c + N - 1];
}

void printBoard() {
    ++solutions;
    cout << "\nРешение #" << solutions
         << "  (столбцы по строкам: ";
    for (int r = 0; r < N; ++r) cout << colOfRow[r] + 1 << ' ';
    cout << ")\n    ";
    for (int c = 0; c < N; ++c) cout << c + 1 << string(cellW, ' ');
    cout << "\n";
    for (int r = 0; r < N; ++r) {
        cout << "  " << r + 1 << " ";
        for (int c = 0; c < N; ++c) {
            string s = (colOfRow[r] == c) ? queenSym : emptySym;
            cout << s << string(cellW - (int)s.size(), ' ') << ' ';
        }
        cout << "\n";
    }
}

void solve(int r) {
    ++nodes;                       // зашли в узел дерева
    if (r == N) {                  // все 8 ферзей расставлены — решение готово
        printBoard();
        return;
    }
    for (int c = 0; c < N; ++c) {
        if (canPlace(r, c)) {
            colOfRow[r] = c;
            usedCol[c] = usedD1[r + c] = usedD2[r - c + N - 1] = true;
            solve(r + 1);          // спуск вниз по дереву
            // откат (backtrack)
            usedCol[c] = usedD1[r + c] = usedD2[r - c + N - 1] = false;
            colOfRow[r] = -1;
        }
    }
}

int main() {
    setlocale(LC_ALL, ".65001");
    cout << "=== Задача о восьми ферзях (8x8) ===\n\n";

    cout << "Введите значок пустого поля (например . или ~): ";
    getline(cin, emptySym);
    if (emptySym.empty()) emptySym = ".";
    cout << "Введите значок ферзя (например Q или X): ";
    getline(cin, queenSym);
    if (queenSym.empty()) queenSym = "Q";
    cellW = max((int)emptySym.size(), (int)queenSym.size());

    cout << "\nГотовые решения:\n";
    solve(0);

    cout << "\n=== Анализ результатов ===\n";
    cout << "Всего решений: " << solutions << "\n";
    cout << "Посещено узлов дерева поиска: " << nodes << "\n";
    return 0;
}
*/
