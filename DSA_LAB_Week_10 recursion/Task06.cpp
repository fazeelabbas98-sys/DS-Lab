
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;

    Node(int value) {
        data = value;
        next = NULL;
        prev = NULL;
    }
};

void displayForward(Node* head) {
    if (head == NULL) {
        cout << "NULL" << endl;
        return;
    }

    cout << head->data << " ";
    displayForward(head->next);
}

void displayBackward(Node* tail) {
    if (tail == NULL) {
        cout << "NULL" << endl;
        return;
    }

    cout << tail->data << " ";
    displayBackward(tail->prev);
}

Node* insertBeginning(Node* head, int value) {
    Node* newNode = new Node(value);

    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }

    return newNode;
}

Node* insertEnd(Node* head, int value) {
    if (head == NULL) {
        return new Node(value);
    }

    head->next = insertEnd(head->next, value);

    head->next->prev = head;

    return head;
}

Node* insertPosition(Node* head, int value, int pos) {
    if (pos < 1) {
        return head;
    }

    if (pos == 1) {
        return insertBeginning(head, value);
    }

    if (head == NULL) {
        return head;
    }

    head->next = insertPosition(head->next, value, pos - 1);

    if (head->next != NULL) {
        head->next->prev = head;
    }

    return head;
}

Node* deleteValue(Node* head, int value) {
    if (head == NULL) {
        return NULL;
    }

    if (head->data == value) {
        Node* temp = head->next;

        if (temp != NULL) {
            temp->prev = NULL;
        }

        delete head;
        return temp;
    }

    head->next = deleteValue(head->next, value);

    if (head->next != NULL) {
        head->next->prev = head;
    }

    return head;
}

Node* deletePosition(Node* head, int pos) {
    if (head == NULL || pos < 1) {
        return head;
    }

    if (pos == 1) {
        return deleteValue(head, head->data);
    }

    head->next = deletePosition(head->next, pos - 1);

    if (head->next != NULL) {
        head->next->prev = head;
    }

    return head;
}

int search(Node* head, int value, int pos = 1) {
    if (head == NULL) {
        return -1;
    }

    if (head->data == value) {
        return pos;
    }

    return search(head->next, value, pos + 1);
}

Node* getTail(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    return getTail(head->next);
}

bool isPalindrome(Node* left, Node* right) {
    if (left == NULL || right == NULL) {
        return true;
    }

    if (left == right || left->next == right) {
        return left->data == right->data;
    }

    if (left->data != right->data) {
        return false;
    }

    return isPalindrome(left->next, right->prev);
}

int main() {
    Node* head = NULL;

    head = insertBeginning(head, 10);
    head = insertEnd(head, 20);
    head = insertEnd(head, 30);
    head = insertEnd(head, 20);
    head = insertEnd(head, 10);

    cout << "Forward: ";
    displayForward(head);

    Node* tail = getTail(head);

    cout << "Backward: ";
    displayBackward(tail);

    cout << "Search 30: " << search(head, 30) << endl;

    cout << "Palindrome: ";

    if (isPalindrome(head, tail)) {
        cout << "Yes";
    }
    else {
        cout << "No";
    }

    cout << endl;

    head = insertPosition(head, 15, 3);

    cout << "After Insertion: ";
    displayForward(head);

    head = deleteValue(head, 15);

    cout << "After Value Deletion: ";
    displayForward(head);

    head = deletePosition(head, 2);

    cout << "After Position Deletion: ";
    displayForward(head);

    return 0;
}
