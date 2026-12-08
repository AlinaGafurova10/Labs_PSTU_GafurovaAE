#include <iostream>
#include <vector>
#include <clocale>

using namespace std;

// ТИПЫ ДАННЫХ 
struct Node {
    int data;
    Node* next;
};

struct Stack {
    Node* top;
};

void line(const string& s) { cout << "\n=== " << s << " ===\n"; }

// ФУНКЦИИ СТЕКА 
int getSize(const Stack& S) {
    int n = 0;
    for (const Node* p = S.top; p; p = p->next) ++n;
    return n;
}

void printStack(const Stack& S, const string& msg) {
    cout << msg << " [размер=" << getSize(S) << "]: ";
    if (!S.top) { cout << "ПУСТО\n"; return; }
    cout << "ВЕРХ -> ";
    for (const Node* p = S.top; p; p = p->next) {
        cout << p->data;
        if (p->next) cout << " | ";
    }
    cout << " <- ДНО\n";
}

void push(Stack& S, int v) { // Добавление в начало (на вершину)
    S.top = new Node{ v, S.top };
}

void pushToBottom(Stack& S, int v) { // Добавление в конец (на дно)
    Node* node = new Node{ v, nullptr };
    if (!S.top) { S.top = node; return; }
    Node* p = S.top;
    while (p->next) p = p->next;
    p->next = node;
}

int indexOf(const Stack& S, int target) {
    int i = 0;
    for (const Node* p = S.top; p; p = p->next, ++i)
        if (p->data == target) return i;
    return -1;
}

bool insertAt(Stack& S, int index, int v) {
    int n = getSize(S);
    if (index < 0 || index > n) return false;
    if (index == 0) { push(S, v); return true; }
    Node* left = S.top;
    for (int i = 0; i < index - 1; ++i) left = left->next;
    left->next = new Node{ v, left->next };
    return true;
}

bool insertBefore(Stack& S, int target, int v) {
    int idx = indexOf(S, target);
    if (idx < 0) return false;
    return insertAt(S, idx, v);
}

bool insertAfter(Stack& S, int target, int v) {
    int idx = indexOf(S, target);
    if (idx < 0) return false;
    return insertAt(S, idx + 1, v);
}

bool eraseK(Stack& S, int index, int k) {
    int n = getSize(S);
    if (k <= 0 || index < 0 || index + k > n) return false;
    Node* left = nullptr;
    if (index > 0) {
        left = S.top;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    Node* cur = left ? left->next : S.top;
    for (int i = 0; i < k; ++i) {
        Node* del = cur;
        cur = cur->next;
        delete del;
    }
    if (left) left->next = cur; else S.top = cur;
    return true;
}

bool insertK(Stack& S, int index, const vector<int>& a) {
    int n = getSize(S);
    int k = a.size();
    if (k <= 0 || index < 0 || index > n) return false;
    Node* left = nullptr;
    if (index > 0) {
        left = S.top;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    Node* right = left ? left->next : S.top;
    for (int i = 0; i < k; ++i) {
        Node* node = new Node{ a[i], right };
        if (left) left->next = node; else S.top = node;
        left = node;
    }
    return true;
}

// Сортировка вставкой с флагом f (только по возрастанию)
void insertionSort(Stack& S) {
    Node* sorted = nullptr;
    Node* cur = S.top;
    while (cur) {
        Node* next_node = cur->next; 
        
        if (!sorted || sorted->data >= cur->data) {
            cur->next = sorted;
            sorted = cur;
        } else {
            Node* p = sorted;
            bool f = false;
            while (p->next && !f) {
                if (p->next->data > cur->data) {
                    f = true; // Нашли элемент, который больше cur->data, останавливаемся
                } else {
                    p = p->next; 
                }
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = next_node;
    }
    S.top = sorted;
}

// Полное удаление стека
void clearStack(Stack& S) {
    while (S.top) { 
        Node* del = S.top; 
        S.top = S.top->next; 
        delete del; 
    }
}

int main() {
    setlocale(LC_ALL, ".65001"); 

    int N, K;
    cout << "Введите размер исходного стека N: ";
    cin >> N;
    
    vector<int> initStack(N);
    cout << "Введите " << N << " чисел для исходного стека (первое станет вершиной):\n";
    for (int i = 0; i < N; ++i) cin >> initStack[i];

    cout << "\n--- Операции с одиночными элементами ---\n";
    int val_top, val_bottom, idx_single, val_single;
    cout << "Значение для добавления на ВЕРШИНУ (начало): "; cin >> val_top;
    cout << "Значение для добавления на ДНО (конец): "; cin >> val_bottom;
    cout << "Индекс для вставки (0=вершина, " << N << "=дно): "; cin >> idx_single;
    cout << "Значение для вставки по индексу: "; cin >> val_single;

    int target_before, val_before, target_after, val_after;
    cout << "\nЗначение, ПЕРЕД которым нужно вставить: "; cin >> target_before;
    cout << "Вставляемое значение: "; cin >> val_before;
    cout << "Значение, ПОСЛЕ которого нужно вставить: "; cin >> target_after;
    cout << "Вставляемое значение: "; cin >> val_after;

    cout << "\n--- Пакетные операции (K элементов) ---\n";
    cout << "Введите количество элементов K для удаления/вставки: "; cin >> K;
    
    int idx_erase, idx_insert_k;
    cout << "Индекс начала удаления (0.." << N << "): "; cin >> idx_erase;
    cout << "Индекс начала вставки блока (0.." << N << "): "; cin >> idx_insert_k;
    
    vector<int> blockK(K);
    cout << "Введите " << K << " чисел для вставки блока:\n";
    for (int i = 0; i < K; ++i) cin >> blockK[i];

    // РАБОТА СО СТЕКОМ 
    cout << "\n\n############ РАБОТА СО СТЕКОМ ############\n";
    Stack S; S.top = nullptr;
    
    // Формируем исходный стек (чтобы первое введенное число было на вершине, 
    // добавляем с конца массива, или просто push, если пользователь вводит "сверху вниз")
    // Для удобства пользователя: первое введенное число будет на ВЕРХУ.
    for (int i = N - 1; i >= 0; --i) {
        push(S, initStack[i]);
    }
    printStack(S, "1) Исходный стек");

    push(S, val_top);
    printStack(S, "2) После добавления на ВЕРШИНУ (начало)");
    
    pushToBottom(S, val_bottom);
    printStack(S, "3) После добавления на ДНО (конец)");
    
    insertAt(S, idx_single, val_single);
    printStack(S, "4) После вставки по индексу " + to_string(idx_single));

    insertBefore(S, target_before, val_before);
    printStack(S, "5) После вставки перед значением " + to_string(target_before));
    
    insertAfter(S, target_after, val_after);
    printStack(S, "6) После вставки после значения " + to_string(target_after));

    eraseK(S, idx_erase, K);
    printStack(S, "7) После удаления " + to_string(K) + " эл-тов с индекса " + to_string(idx_erase));
    
    insertK(S, idx_insert_k, blockK);
    printStack(S, "8) После вставки блока из " + to_string(K) + " эл-тов с индекса " + to_string(idx_insert_k));

    line("9) Сортировка методом вставок (по возрастанию, с флагом f)");
    insertionSort(S);
    printStack(S, "   Отсортированный стек");

    line("10) Полное удаление стека (очистка памяти)");
    printStack(S, "   Состояние перед удалением");
    clearStack(S);
    printStack(S, "   Состояние после удаления");

    cout << "\nВсе операции выполнены успешно, память стека освобождена.\n";
    return 0;
}