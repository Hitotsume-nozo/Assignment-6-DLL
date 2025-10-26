#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertEnd(Node*& head, int val, bool circular) {
    Node* newNode = new Node();
    newNode->data = val;
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
        if (circular) newNode->next = head;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL && temp->next != head) temp = temp->next;
    temp->next = newNode;
    if (circular) newNode->next = head;
}

bool isCircular(Node* head) {
    if (head == NULL) return true;
    Node* temp = head->next;
    while (temp != NULL && temp != head) temp = temp->next;
    return (temp == head);
}

int main() {
    Node* head = NULL;
    insertEnd(head, 2, true);
    insertEnd(head, 4, true);
    insertEnd(head, 6, true);
    insertEnd(head, 7, true);
    insertEnd(head, 5, true);

    if (isCircular(head)) cout << "True" << endl;
    else cout << "False" << endl;

    return 0;
}