#include <iostream>
#include <clocale>

using namespace std;

struct Node {
    char data;          
    Node* next_ptr;
};

struct Stack {
    Node* head;
    int size;
};                     

void SetNode(Node*& temp, char data, Node* next_ptr) {
    temp = new Node;
    temp->next_ptr = next_ptr;
    temp->data = data;
    return;
}

void Push(Stack& MyStack, char data) {
    Node* new_node;
    SetNode(new_node, data, MyStack.head);
    MyStack.head = new_node;
    MyStack.size++;
    return;
}

void Pop(Stack& MyStack) {
    if (MyStack.head != nullptr) {
        Node* del_el = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete del_el;
        MyStack.size--;
    }
    return;
}

void ClearStack(Stack& MyStack) {
    while (MyStack.head != nullptr) {
        Node* del_el = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete del_el;
        MyStack.size--;
    }
    return;
}

int main() {
    setlocale(LC_ALL, ".65001");

    Stack MyStack;
    MyStack.head = nullptr;   
    MyStack.size = 0;

    int n;
    cout << "Введите количество символов: ";
    cin >> n;                 

    cout << "Введите символы: ";

    for (int i = 0; i < n; i++) {
        char data;
        cin >> data;

        if (data == '{' || data == '(' || data == '[') {
            Push(MyStack, data);   
        }
        else if (data == '}' || data == ')' || data == ']') {
            // Если стек пуст — ошибка
            if (MyStack.head == nullptr) {
                cout << "Ошибка" << endl;
                ClearStack(MyStack);
                return 0;
            }
            // Проверяем соответствие пары
            if ((data == '}' && MyStack.head->data == '{') ||
                (data == ')' && MyStack.head->data == '(') ||  // ← было '()'
                (data == ']' && MyStack.head->data == '[')) {
                Pop(MyStack);
            } else {
                cout << "Ошибка" << endl;
                ClearStack(MyStack);
                return 0;
            }
        }
    }

    if (MyStack.head == nullptr) {
        cout << "Скобки расставлены верно" << endl;
    } else {
        cout << "Ошибка" << endl;
    }

    ClearStack(MyStack);
    return 0;
}