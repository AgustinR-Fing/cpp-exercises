#include <stdio.h>

struct Node {
    int value;
    Node* next;
};

// Add a node at the start of the list
void insertFront(Node*& head, int value) {
    Node* node = new Node;
    node->value = value;
    node->next = head;
    head = node;
}

// Add a node at the end of the list
void insertBack(Node*& head, int value) {
    Node* node = new Node;
    node->value = value;
    node->next = nullptr;

    if (head == nullptr) {
        head = node;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = node;
}

// Delete the first node with this value. Returns false if it is not in the list
bool removeValue(Node*& head, int value) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr && current->value != value) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;
    return true;
}

bool search(Node* head, int value) {
    Node* current = head;
    while (current != nullptr) {
        if (current->value == value) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("null\n");
}

// Delete all the nodes
void freeList(Node*& head) {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    Node* head = nullptr;

    insertBack(head, 2);
    insertBack(head, 3);
    insertFront(head, 1);
    insertBack(head, 4);
    printList(head);

    printf("Is 3 in the list? %s\n", search(head, 3) ? "yes" : "no");
    printf("Is 9 in the list? %s\n", search(head, 9) ? "yes" : "no");

    removeValue(head, 1);   // the first one
    printList(head);
    removeValue(head, 3);   // one in the middle
    printList(head);
    removeValue(head, 4);   // the last one
    printList(head);

    printf("Remove 42: %s\n", removeValue(head, 42) ? "done" : "not found");

    freeList(head);
    printList(head);
    return 0;
}
