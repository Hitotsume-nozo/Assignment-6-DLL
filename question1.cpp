#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

class DoublyLinkedList {
    Node* head;
public:
    DoublyLinkedList() { head = NULL; }

    void insertFirst(int val) {
        Node* newNode = new Node();
        newNode->data = val;
        newNode->next = head;
        newNode->prev = NULL;
        if (head != NULL) head->prev = newNode;
        head = newNode;
    }

    void insertLast(int val) {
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

    void insertAfter(int target, int val) {
        Node* temp = head;
        while (temp != NULL && temp->data != target) temp = temp->next;
        if (temp == NULL) {
            cout << "Node not found" << endl;
            return;
        }
        Node* newNode = new Node();
        newNode->data = val;
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next != NULL) temp->next->prev = newNode;
        temp->next = newNode;
    }

    void deleteNode(int val) {
        Node* temp = head;
        while (temp != NULL && temp->data != val) temp = temp->next;
        if (temp == NULL) {
            cout << "Node not found" << endl;
            return;
        }
        if (temp->prev != NULL) temp->prev->next = temp->next;
        else head = temp->next;
        if (temp->next != NULL) temp->next->prev = temp->prev;
        delete temp;
    }

    bool search(int val) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data == val) return true;
            temp = temp->next;
        }
        return false;
    }

    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

class CircularLinkedList {
    Node* head;
public:
    CircularLinkedList() { head = NULL; }

    void insertFirst(int val) {
        Node* newNode = new Node();
        newNode->data = val;
        if (head == NULL) {
            head = newNode;
            newNode->next = head;
            return;
        }
        Node* temp = head;
        while (temp->next != head) temp = temp->next;
        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }

    void insertLast(int val) {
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

    void insertAfter(int target, int val) {
        if (head == NULL) return;
        Node* temp = head;
        do {
            if (temp->data == target) {
                Node* newNode = new Node();
                newNode->data = val;
                newNode->next = temp->next;
                temp->next = newNode;
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Node not found" << endl;
    }

    void deleteNode(int val) {
        if (head == NULL) return;
        Node* temp = head;
        Node* prev = NULL;
        do {
            if (temp->data == val) {
                if (temp == head && temp->next == head) {
                    head = NULL;
                    delete temp;
                    return;
                }
                if (temp == head) {
                    Node* last = head;
                    while (last->next != head) last = last->next;
                    head = head->next;
                    last->next = head;
                    delete temp;
                    return;
                }
                prev->next = temp->next;
                delete temp;
                return;
            }
            prev = temp;
            temp = temp->next;
        } while (temp != head);
        cout << "Node not found" << endl;
    }

    bool search(int val) {
        if (head == NULL) return false;
        Node* temp = head;
        do {
            if (temp->data == val) return true;
            temp = temp->next;
        } while (temp != head);
        return false;
    }

    void display() {
        if (head == NULL) return;
        Node* temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

int main() {
    DoublyLinkedList dll;
    CircularLinkedList cll;
    int choice, listType, val, target;

    while (true) {
        cout << "\n1. Insert First\n2. Insert Last\n3. Insert After\n4. Delete\n5. Search\n6. Display\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 7) break;

        cout << "Select list (1-DLL, 2-CLL): ";
        cin >> listType;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertFirst(val);
                else cll.insertFirst(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertLast(val);
                else cll.insertLast(val);
                break;
            case 3:
                cout << "Enter target and value: ";
                cin >> target >> val;
                if (listType == 1) dll.insertAfter(target, val);
                else cll.insertAfter(target, val);
                break;
            case 4:
                cout << "Enter value to delete: ";
                cin >> val;
                if (listType == 1) dll.deleteNode(val);
                else cll.deleteNode(val);
                break;
            case 5:
                cout << "Enter value to search: ";
                cin >> val;
                if (listType == 1) cout << (dll.search(val) ? "Found" : "Not Found") << endl;
                else cout << (cll.search(val) ? "Found" : "Not Found") << endl;
                break;
            case 6:
                if (listType == 1) dll.display();
                else cll.display();
                break;
        }
    }
    return 0;
}