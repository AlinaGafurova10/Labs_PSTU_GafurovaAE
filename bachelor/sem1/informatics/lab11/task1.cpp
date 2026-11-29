#include <iostream>
#include <vector>
#include <clocale>

using namespace std;

// ТИПЫ ДАННЫХ
struct SNode {
    int data;
    SNode* next;
};

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

struct DList {
    DNode* head;
    DNode* tail;
};

void line(const string& s) { cout << "\n=== " << s << " ===\n"; }

// ОДНОНАПРАВЛЕННЫЙ СПИСОК
int sLength(const SNode* head) {
    int n = 0;
    for (const SNode* p = head; p; p = p->next) ++n;
    return n;
}

void sPrint(const SNode* head, const string& msg) {
    cout << msg << " [n=" << sLength(head) << "]: ";
    if (!head) { cout << "NULL (список пуст)\n"; return; }
    for (const SNode* p = head; p; p = p->next) cout << p->data << " -> ";
    cout << "NULL\n";
}

void sPushFront(SNode*& head, int v) {
    head = new SNode{ v, head };
}

void sPushBack(SNode*& head, int v) {
    SNode* node = new SNode{ v, nullptr };
    if (!head) { head = node; return; }
    SNode* p = head;
    while (p->next) p = p->next;
    p->next = node;
}

int sIndexOf(const SNode* head, int target) {
    int i = 0;
    for (const SNode* p = head; p; p = p->next, ++i)
        if (p->data == target) return i;
    return -1;
}

bool sInsertAt(SNode*& head, int index, int v) {
    int n = sLength(head);
    if (index < 0 || index > n) return false;
    if (index == 0) { sPushFront(head, v); return true; }
    SNode* left = head;
    for (int i = 0; i < index - 1; ++i) left = left->next;
    left->next = new SNode{ v, left->next };
    return true;
}

bool sInsertBefore(SNode*& head, int target, int v) {
    int idx = sIndexOf(head, target);
    if (idx < 0) return false;
    return sInsertAt(head, idx, v);
}

bool sInsertAfter(SNode*& head, int target, int v) {
    int idx = sIndexOf(head, target);
    if (idx < 0) return false;
    return sInsertAt(head, idx + 1, v);
}

bool sEraseK(SNode*& head, int index, int k) {
    int n = sLength(head);
    if (k <= 0 || index < 0 || index + k > n) return false;
    SNode* left = nullptr;
    if (index > 0) {
        left = head;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    SNode* cur = left ? left->next : head;
    for (int i = 0; i < k; ++i) {
        SNode* del = cur;
        cur = cur->next;
        delete del;
    }
    if (left) left->next = cur; else head = cur;
    return true;
}

bool sInsertK(SNode*& head, int index, const vector<int>& a) {
    int n = sLength(head);
    int k = a.size();
    if (k <= 0 || index < 0 || index > n) return false;
    SNode* left = nullptr;
    if (index > 0) {
        left = head;
        for (int i = 0; i < index - 1; ++i) left = left->next;
    }
    SNode* right = left ? left->next : head;
    for (int i = 0; i < k; ++i) {
        SNode* node = new SNode{ a[i], right };
        if (left) left->next = node; else head = node;
        left = node;
    }
    return true;
}

// Сортировка вставкой с флагом f (по возрастанию)
void sInsertionSort(SNode*& head) {
    SNode* sorted = nullptr;
    SNode* cur = head;
    while (cur) {
        SNode* next_node = cur->next; 
        
        if (!sorted || sorted->data >= cur->data) {
            cur->next = sorted;
            sorted = cur;
        } else {
            SNode* p = sorted;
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
    head = sorted;
}

// Полное удаление списка
void sClear(SNode*& head) {
    while (head) { 
        SNode* del = head; 
        head = head->next; 
        delete del; 
    }
}

// ДВУНАПРАВЛЕННЫЙ СПИСОК
int dLength(const DList& L) {
    int n = 0;
    for (const DNode* p = L.head; p; p = p->next) ++n;
    return n;
}

void dPrintForward(const DList& L, const string& msg) {
    cout << msg << " [n=" << dLength(L) << "]: ";
    if (!L.head) { cout << "NULL (список пуст)\n"; return; }
    cout << "NULL";
    for (const DNode* p = L.head; p; p = p->next) cout << " <-> " << p->data;
    cout << " <-> NULL\n";
}

void dPrintBackward(const DList& L, const string& msg) {
    cout << msg << " (обратный) [n=" << dLength(L) << "]: ";
    if (!L.tail) { cout << "NULL\n"; return; }
    cout << "NULL";
    for (const DNode* p = L.tail; p; p = p->prev) cout << " <-> " << p->data;
    cout << " <-> NULL\n";
}

bool dCheck(const DList& L) {
    if (L.head && L.head->prev) return false;
    if (L.tail && L.tail->next) return false;
    int nf = 0, nb = 0;
    for (const DNode* p = L.head; p; p = p->next) {
        if (p->next && p->next->prev != p) return false;
        ++nf;
    }
    for (const DNode* p = L.tail; p; p = p->prev) {
        if (p->prev && p->prev->next != p) return false;
        ++nb;
    }
    return nf == nb;
}

void dPushFront(DList& L, int v) {
    DNode* node = new DNode{ v, nullptr, L.head };
    if (L.head) L.head->prev = node; else L.tail = node;
    L.head = node;
}

void dPushBack(DList& L, int v) {
    DNode* node = new DNode{ v, L.tail, nullptr };
    if (L.tail) L.tail->next = node; else L.head = node;
    L.tail = node;
}

DNode* dNodeAt(const DList& L, int index) {
    if (index < 0) return nullptr;
    DNode* p = L.head;
    for (int i = 0; p && i < index; ++i) p = p->next;
    return p;
}

int dIndexOf(const DList& L, int target) {
    int i = 0;
    for (const DNode* p = L.head; p; p = p->next, ++i)
        if (p->data == target) return i;
    return -1;
}

bool dInsertAt(DList& L, int index, int v) {
    int n = dLength(L);
    if (index < 0 || index > n) return false;
    if (index == 0) { dPushFront(L, v); return true; }
    if (index == n) { dPushBack(L, v);  return true; }
    DNode* right = dNodeAt(L, index);
    DNode* left  = right->prev;
    DNode* node  = new DNode{ v, left, right };
    left->next  = node;
    right->prev = node;
    return true;
}

bool dInsertBefore(DList& L, int target, int v) {
    int idx = dIndexOf(L, target);
    if (idx < 0) return false;
    return dInsertAt(L, idx, v);
}

bool dInsertAfter(DList& L, int target, int v) {
    int idx = dIndexOf(L, target);
    if (idx < 0) return false;
    return dInsertAt(L, idx + 1, v);
}

bool dEraseK(DList& L, int index, int k) {
    int n = dLength(L);
    if (k <= 0 || index < 0 || index + k > n) return false;
    DNode* cur = dNodeAt(L, index);
    for (int i = 0; i < k; ++i) {
        DNode* del = cur;
        cur = cur->next;
        if (del->prev) del->prev->next = cur; else L.head = cur;
        if (cur)       cur->prev = del->prev; else L.tail = del->prev;
        delete del;
    }
    return true;
}

bool dInsertK(DList& L, int index, const vector<int>& a) {
    int n = dLength(L);
    int k = a.size();
    if (k <= 0 || index < 0 || index > n) return false;
    DNode* right = (index == n) ? nullptr : dNodeAt(L, index);
    DNode* left  = right ? right->prev : L.tail;
    for (int i = 0; i < k; ++i) {
        DNode* node = new DNode{ a[i], left, right };
        if (left)  left->next  = node; else L.head = node;
        if (right) right->prev = node; else L.tail = node;
        left = node;
    }
    return true;
}

// Сортировка вставкой с флагом f для двунаправленного списка
void dInsertionSort(DList& L) {
    DNode* sHead = nullptr;
    DNode* sTail = nullptr;
    DNode* cur = L.head;
    while (cur) {
        DNode* next_node = cur->next;
        
        if (!sHead || sHead->data >= cur->data) {
            cur->prev = nullptr;
            cur->next = sHead;
            if (sHead) sHead->prev = cur;
            sHead = cur;
            if (!sTail) sTail = cur;
        } else {
            DNode* p = sHead;
            bool f = false;
            while (p->next && !f) {
                if (p->next->data > cur->data) {
                    f = true; 
                } else {
                    p = p->next;
                }
            }
            cur->next = p->next;
            cur->prev = p;
            if (p->next) {
                p->next->prev = cur;
            } else {
                sTail = cur; 
            }
            p->next = cur;
        }
        cur = next_node;
    }
    L.head = sHead;
    L.tail = sTail;
}

// Полное удаление двунаправленного списка
void dClear(DList& L) {
    while (L.head) { 
        DNode* del = L.head; 
        L.head = L.head->next; 
        delete del; 
    }
    L.tail = nullptr;
}

// ИНТЕРАКТИВНАЯ ДЕМОНСТРАЦИЯ
int main() {
    setlocale(LC_ALL, ".65001"); 

    int N, K;
    cout << "Введите размер исходного списка N: ";
    cin >> N;
    
    vector<int> initList(N);
    cout << "Введите " << N << " чисел для исходного списка через пробел:\n";
    for (int i = 0; i < N; ++i) cin >> initList[i];

    cout << "\n--- Операции с одиночными элементами ---\n";
    int val_front, val_back, idx_single, val_single;
    cout << "Значение для вставки в начало: "; cin >> val_front;
    cout << "Значение для вставки в конец: "; cin >> val_back;
    cout << "Индекс для вставки (0.." << N << "): "; cin >> idx_single;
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

    // ОДНОНАПРАВЛЕННЫЙ СПИСОК
    cout << "\n\n############ ОДНОНАПРАВЛЕННЫЙ СПИСОК ############\n";
    SNode* sHead = nullptr;
    for (int x : initList) sPushBack(sHead, x);
    sPrint(sHead, "1) Исходный список");

    sPushFront(sHead, val_front);
    sPrint(sHead, "2) После вставки в начало");
    
    sPushBack(sHead, val_back);
    sPrint(sHead, "3) После вставки в конец");
    
    sInsertAt(sHead, idx_single, val_single);
    sPrint(sHead, "4) После вставки по индексу " + to_string(idx_single));

    sInsertBefore(sHead, target_before, val_before);
    sPrint(sHead, "5) После вставки перед значением " + to_string(target_before));
    
    sInsertAfter(sHead, target_after, val_after);
    sPrint(sHead, "6) После вставки после значения " + to_string(target_after));

    sEraseK(sHead, idx_erase, K);
    sPrint(sHead, "7) После удаления " + to_string(K) + " эл-тов с индекса " + to_string(idx_erase));
    
    sInsertK(sHead, idx_insert_k, blockK);
    sPrint(sHead, "8) После вставки блока из " + to_string(K) + " эл-тов с индекса " + to_string(idx_insert_k));

    line("9) Сортировка методом вставок (по возрастанию, с флагом f)");
    sInsertionSort(sHead);
    sPrint(sHead, "   Отсортированный список");

    line("10) Полное удаление списка (очистка памяти)");
    sPrint(sHead, "   Состояние перед удалением");
    sClear(sHead);
    sPrint(sHead, "   Состояние после удаления");

    // ДВУНАПРАВЛЕННЫЙ СПИСОК
    cout << "\n\n############ ДВУНАПРАВЛЕННЫЙ СПИСОК ############\n";
    DList L; L.head = L.tail = nullptr;
    for (int x : initList) dPushBack(L, x);
    dPrintForward(L, "1) Исходный список");
    dPrintBackward(L, "   Проверка обратного обхода");

    dPushFront(L, val_front);
    dPrintForward(L, "2) После вставки в начало");
    
    dPushBack(L, val_back);
    dPrintForward(L, "3) После вставки в конец");
    
    dInsertAt(L, idx_single, val_single);
    dPrintForward(L, "4) После вставки по индексу " + to_string(idx_single));

    dInsertBefore(L, target_before, val_before);
    dPrintForward(L, "5) После вставки перед значением " + to_string(target_before));
    
    dInsertAfter(L, target_after, val_after);
    dPrintForward(L, "6) После вставки после значения " + to_string(target_after));

    dEraseK(L, idx_erase, K);
    dPrintForward(L, "7) После удаления " + to_string(K) + " эл-тов с индекса " + to_string(idx_erase));
    
    dInsertK(L, idx_insert_k, blockK);
    dPrintForward(L, "8) После вставки блока из " + to_string(K) + " эл-тов с индекса " + to_string(idx_insert_k));
    dPrintBackward(L, "   Проверка обратного обхода");
    cout << "   Целостность связей: " << (dCheck(L) ? "OK" : "НАРУШЕНА") << "\n";

    line("9) Сортировка методом вставок (по возрастанию, с флагом f)");
    dInsertionSort(L);
    dPrintForward(L, "   Отсортированный список");
    dPrintBackward(L, "   Проверка обратного обхода");
    cout << "   Целостность связей: " << (dCheck(L) ? "OK" : "НАРУШЕНА") << "\n";

    line("10) Полное удаление списка (очистка памяти)");
    dPrintForward(L, "   Состояние перед удалением");
    dClear(L);
    dPrintForward(L, "   Состояние после удаления");
    cout << "   Целостность связей пустого списка: " << (dCheck(L) ? "OK" : "НАРУШЕНА") << "\n";

    cout << "\nВсе операции выполнены успешно, память освобождена.\n";
    return 0;
}