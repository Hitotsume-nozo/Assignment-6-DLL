#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

int sizeOfDLL(Node* head) {
    int count = 0;
    Node* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

int sizeOfCLL(Node* head) {
    if (head == NULL) return 0;
    int count = 1;
    Node* temp = head->next;
    while (temp != head) {
        count++;
        temp = temp->next;
    }
    return count;
}

void insertDLL(Node*& head, int val) {
    Node* newNode = new Node();
    newNode->data = val;
    newNode->next = NULL;
    if (head == NULL) {
        newNode->prev = NULL;
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

void insertCLL(Node*& head, int val) {
    Node* newNode = new Node();
    newNode->data = val;
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }
    Node* temp = head;
    while (temp->next != head) temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

int main() {
    Node* dllHead = NULL;
    Node* cllHead = NULL;

    insertDLL(dllHead, 10);
    insertDLL(dllHead, 20);
    insertDLL(dllHead, 30);
    insertDLL(dllHead, 40);

    insertCLL(cllHead, 5);
    insertCLL(cllHead, 15);
    insertCLL(cllHead, 25);

    cout << "Size of DLL: " << sizeOfDLL(dllHead) << endl;
    cout << "Size of CLL: " << sizeOfCLL(cllHead) << endl;

    return 0;
}