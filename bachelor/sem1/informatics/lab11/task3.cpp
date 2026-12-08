#include <iostream>
#include <vector>
#include <clocale>

using namespace std;

// ТИПЫ ДАННЫХ
struct Node {
    int data;
    Node* next;
};

struct Queue {
    Node* head;
    Node* tail;
};

void line(const string& s) { cout << "\n=== " << s << " ===\n"; }

// ФУНКЦИИ ОЧЕРЕДИ 
int getSize(const Queue& Q) {
    int n = 0;
    for (const Node* p = Q.head; p; p = p->next) ++n;
    return n;
}

void printQueue(const Queue& Q, const string& msg) {
    cout << msg << " [размер=" << getSize(Q) << "]: ";
    if (!Q.head) { cout << "ПУСТО\n"; return; }
    cout << "ГОЛОВА -> ";
    for (const Node* p = Q.head; p; p = p->next) {
        cout << p->data;
        if (p->next) cout << " | ";
    }
    cout << " <- ХВОСТ\n";
}

void pushFront(Queue& Q, int v) { // Добавление в начало (голову)
    Node* node = new Node{ v, Q.head };
    if (!Q.head) Q.tail = node;
    Q.head = node;
}

void pushBack(Queue& Q, int v) { // Добавление в конец (хвост) — классический enqueue
    Node* node = new Node{ v, nullptr };
    if (!Q.tail) {
        Q.head = Q.tail = node;
    } else {
        Q.tail->next = node;
        Q.tail = node;
    }
}

int indexOf(const Queue& Q, int target) {
    int i = 0;
    for (const Node* p = Q.head; p; p = p->next, ++i)
        if (p->data == target) return i;
    return -1;
}

bool insertAt(Queue& Q, int index, int v) {
    int n = getSize(Q);
    if (index < 0 || index > n) return false;
    if (index == 0) { pushFront(Q, v); return true; }
    if (index == n) { pushBack(Q, v);  return true; }
    Node* left = Q.head;
    for (int i = 0; i < index - 1; ++i) left = left->next;
    left->next = new Node{ v, left->next };
    return true;
}

bool insertBefore(Queue& Q, int target, int v) {
    int idx = indexOf(Q, target);
    if (idx < 0) return false;
    return insertAt(Q, idx, v);
}

bool insertAfter(Queue& Q, int target, int v) {
    int idx = indexOf(Q, target);
    if (idx < 0) return false;
    return insertAt(Q, idx + 1, v);
}

bool eraseK(Queue& Q, int index, int k) {
    int n = getSize(Q);
    if (k <= 0 || index < 0 || index + k > n) return false;
    Node* left = nullptr;
    if (index > 0) {
        left = Q.head;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    Node* cur = left ? left->next : Q.head;
    for (int i = 0; i < k; ++i) {
        Node* del = cur;
        cur = cur->next;
        delete del;
    }
    if (left) {
        left->next = cur;
    } else {
        Q.head = cur;
    }
    if (!cur) Q.tail = left; // Если удалили до конца, обновляем хвост
    return true;
}

bool insertK(Queue& Q, int index, const vector<int>& a) {
    int n = getSize(Q);
    int k = a.size();
    if (k <= 0 || index < 0 || index > n) return false;
    Node* left = nullptr;
    if (index > 0) {
        left = Q.head;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    Node* right = left ? left->next : Q.head;
    Node* lastInserted = nullptr;
    for (int i = 0; i < k; ++i) {
        Node* node = new Node{ a[i], right };
        if (left) left->next = node; else Q.head = node;
        left = node;
        lastInserted = node;
    }
    if (index == n) Q.tail = lastInserted; // Если вставляли в конец
    return true;
}

// Сортировка вставкой с флагом f (только по возрастанию)
void insertionSort(Queue& Q) {
    Node* sorted = nullptr;
    Node* sortedTail = nullptr;
    Node* cur = Q.head;
    while (cur) {
        Node* next_node = cur->next; 
        
        if (!sorted || sorted->data >= cur->data) {
            cur->next = sorted;
            sorted = cur;
            if (!sortedTail) sortedTail = cur;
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
            if (!cur->next) sortedTail = cur; // Если вставили в самый конец
        }
        cur = next_node;
    }
    Q.head = sorted;
    Q.tail = sortedTail;
}

// Полное удаление очереди
void clearQueue(Queue& Q) {
    while (Q.head) { 
        Node* del = Q.head; 
        Q.head = Q.head->next; 
        delete del; 
    }
    Q.tail = nullptr;
}

int main() {
    setlocale(LC_ALL, ".65001"); 

    int N, K;
    cout << "Введите размер исходной очереди N: ";
    cin >> N;
    
    vector<int> initQueue(N);
    cout << "Введите " << N << " чисел для исходной очереди (первое станет головой):\n";
    for (int i = 0; i < N; ++i) cin >> initQueue[i];

    cout << "\n--- Операции с одиночными элементами ---\n";
    int val_head, val_tail, idx_single, val_single;
    cout << "Значение для добавления в ГОЛОВУ (начало): "; cin >> val_head;
    cout << "Значение для добавления в ХВОСТ (конец): "; cin >> val_tail;
    cout << "Индекс для вставки (0=голова, " << N << "=хвост): "; cin >> idx_single;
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

    // РАБОТА С ОЧЕРЕДЬЮ 
    cout << "\n\n############ РАБОТА С ОЧЕРЕДЬЮ ############\n";
    Queue Q; Q.head = Q.tail = nullptr;
    
    // Формируем исходную очередь: первое введенное число будет ГОЛОВОЙ
    for (int i = 0; i < N; ++i) {
        pushBack(Q, initQueue[i]);
    }
    printQueue(Q, "1) Исходная очередь");

    pushFront(Q, val_head);
    printQueue(Q, "2) После добавления в ГОЛОВУ (начало)");
    
    pushBack(Q, val_tail);
    printQueue(Q, "3) После добавления в ХВОСТ (конец)");
    
    insertAt(Q, idx_single, val_single);
    printQueue(Q, "4) После вставки по индексу " + to_string(idx_single));

    insertBefore(Q, target_before, val_before);
    printQueue(Q, "5) После вставки перед значением " + to_string(target_before));
    
    insertAfter(Q, target_after, val_after);
    printQueue(Q, "6) После вставки после значения " + to_string(target_after));

    eraseK(Q, idx_erase, K);
    printQueue(Q, "7) После удаления " + to_string(K) + " эл-тов с индекса " + to_string(idx_erase));
    
    insertK(Q, idx_insert_k, blockK);
    printQueue(Q, "8) После вставки блока из " + to_string(K) + " эл-тов с индекса " + to_string(idx_insert_k));

    line("9) Сортировка методом вставок (по возрастанию, с флагом f)");
    insertionSort(Q);
    printQueue(Q, "   Отсортированная очередь");

    line("10) Полное удаление очереди (очистка памяти)");
    printQueue(Q, "   Состояние перед удалением");
    clearQueue(Q);
    printQueue(Q, "   Состояние после удаления");

    cout << "\nВсе операции выполнены успешно, память очереди освобождена.\n";
    return 0;
}