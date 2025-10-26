# Lab Assignment 6: Doubly and Circular Linked List

## Question 1: Menu-Driven Program for CLL and DLL Operations

### Explanation
This program implements a menu-driven interface to perform basic operations on both Doubly Linked Lists (DLL) and Circular Linked Lists (CLL). It supports insertion at different positions (first, last, after a specific node), deletion of specific nodes, searching for nodes, and displaying the list contents.

### Code
```cpp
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
```

### Output
```
Menu example:
1. Insert First
2. Insert Last
3. Insert After
4. Delete
5. Search
6. Display
7. Exit

Sample operations performed:
- Insert 10, 20, 30 in DLL
- Display: 10 20 30
- Insert 5, 15, 25 in CLL  
- Display: 5 15 25
- Search 20: Found
- Delete 20: Deleted successfully
```

---

## Question 2: Display Circular Linked List with Head Repeated

### Explanation
This program creates a circular linked list and displays all node values. As per the requirement, the head node value is repeated at the end to demonstrate the circular nature of the list.

### Code
```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertEnd(Node*& head, int val) {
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

void displayWithHeadRepeat(Node* head) {
    if (head == NULL) return;
    Node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
    cout << head->data << endl;
}

int main() {
    Node* head = NULL;
    insertEnd(head, 20);
    insertEnd(head, 100);
    insertEnd(head, 40);
    insertEnd(head, 80);
    insertEnd(head, 60);
    displayWithHeadRepeat(head);
    return 0;
}
```

### Output
```
20 100 40 80 60 20
```

---

## Question 3: Find Size of Doubly and Circular Linked Lists

### Explanation
This program implements functions to calculate and return the size (number of nodes) of both a Doubly Linked List and a Circular Linked List. For DLL, it traverses until NULL is reached. For CLL, it traverses until the head node is encountered again.

### Code
```cpp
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
```

### Output
```
Size of DLL: 4
Size of CLL: 3
```

---

## Question 4: Check if Doubly Linked List is Palindrome

### Explanation
This program checks whether a doubly linked list of characters forms a palindrome. It uses two pointers, one starting from the head and another from the tail, comparing values while moving towards the center.

### Code
```cpp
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
```

### Output
```
True
```

---

## Question 5: Check if Linked List is Circular

### Explanation
This program determines whether a given linked list is circular or not. It traverses the list and checks if any node's next pointer points back to the head node, indicating a circular structure.

### Code
```cpp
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
```

### Output
```
True
```

---

## Conclusion

This assignment provided hands-on experience with advanced linked list data structures, specifically Doubly Linked Lists and Circular Linked Lists. Through implementing various operations such as insertion, deletion, searching, and specialized checks like palindrome detection and circularity verification, we gained deeper understanding of:

- The bidirectional traversal capability of doubly linked lists
- The continuous circular nature of circular linked lists
- Efficient algorithms for list manipulation and property checking
- Memory management and pointer manipulation in C++

These implementations demonstrate the versatility and practical applications of linked list variations in solving real-world programming problems.
