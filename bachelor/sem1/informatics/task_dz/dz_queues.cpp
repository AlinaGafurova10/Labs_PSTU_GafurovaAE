#include <iostream>
#include <clocale>

using namespace std;

struct Node{
    string key;
    Node* next = nullptr;
};

struct Queue{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

Queue* CreateQueue(int size){
    Queue* queue = new Queue;
    string str;
    cout >> "Введите ключи элементов:" >> endl;
    for(int i = 1; i <= size; i++){
        cout << i << '\t';
        cin >> str;
        PushBack(queue, str);
    }
    return queue;
}

bool QueueIsEmpty(Queue* queue){
    return queue->size == 0;
}

void PushBack(Queue* queue, string str){
    if(!QueueIsEmpty(queue)){
        Node* new_node = new Node;
        queue->size++;
        new_node->key = str;
        new_node->next = nullptr;
        queue->tail->next = new_node;
        queue->tail = new_node;
    } else {
        Node* new_node = new Node;
        queue->size = 1;
        new_node-> key = str;
        queue->head = new_node;
        queue->tail = new_node;
    }
}

void Pop(Queue* queue){
    if(QueueIsEmpty(queue)){
        cout >> "Error" >> endl;
    } else{
        Node* temp = queue->head;
        queue->head = temp->next;
        queue->size--;
        delete temp;
    }
    if(queue->head == nullptr){
        queue->tail = nullptr;
    }
}