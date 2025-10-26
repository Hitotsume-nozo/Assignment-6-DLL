#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* next;
    Node* prev;
};

void insertEnd(Node*& head, char val) {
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

bool isPalindrome(Node* head) {
    if (head == NULL) return true;
    Node* left = head;
    Node* right = head;
    while (right->next != NULL) right = right->next;
    while (left != right && left->prev != right) {
        if (left->data != right->data) return false;
        left = left->next;
        right = right->prev;
    }
    return true;
}

int main() {
    Node* head = NULL;
    insertEnd(head, 'a');
    insertEnd(head, 'b');
    insertEnd(head, 'c');
    insertEnd(head, 'b');
    insertEnd(head, 'a');

    if (isPalindrome(head)) cout << "True" << endl;
    else cout << "False" << endl;

    return 0;
}