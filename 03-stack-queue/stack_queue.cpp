#include <stdio.h>

const int MAX = 5;

// Stack: a fixed array. "top" is how many items are in it
struct Stack {
    int items[MAX];
    int top;
};

void initStack(Stack& s) {
    s.top = 0;
}

bool stackIsEmpty(Stack& s) {
    return s.top == 0;
}

// Returns false if the stack is full
bool push(Stack& s, int value) {
    if (s.top == MAX) {
        return false;
    }
    s.items[s.top] = value;
    s.top++;
    return true;
}

// Returns false if the stack is empty. Otherwise the value goes in "value"
bool pop(Stack& s, int& value) {
    if (stackIsEmpty(s)) {
        return false;
    }
    s.top--;
    value = s.items[s.top];
    return true;
}

// Queue: a linked list. We keep the first node and the last one
struct Node {
    int value;
    Node* next;
};

struct Queue {
    Node* front;
    Node* back;
};

void initQueue(Queue& q) {
    q.front = nullptr;
    q.back = nullptr;
}

bool queueIsEmpty(Queue& q) {
    return q.front == nullptr;
}

// Add at the back
void enqueue(Queue& q, int value) {
    Node* n = new Node;
    n->value = value;
    n->next = nullptr;
    if (q.back == nullptr) {
        q.front = n;
    } else {
        q.back->next = n;
    }
    q.back = n;
}

// Remove from the front. Returns false if the queue is empty
bool dequeue(Queue& q, int& value) {
    if (queueIsEmpty(q)) {
        return false;
    }
    Node* old = q.front;
    value = old->value;
    q.front = old->next;
    if (q.front == nullptr) {
        q.back = nullptr;
    }
    delete old;
    return true;
}

void freeQueue(Queue& q) {
    int value;
    while (dequeue(q, value)) {
    }
}

int main() {
    int x;

    printf("Stack\n");
    Stack s;
    initStack(s);
    for (int i = 1; i <= 6; i++) {
        if (push(s, i * 10)) {
            printf("push %d\n", i * 10);
        } else {
            printf("stack is full, cannot push %d\n", i * 10);
        }
    }
    while (!stackIsEmpty(s)) {
        pop(s, x);
        printf("pop %d\n", x);
    }
    if (!pop(s, x)) {
        printf("stack is empty, cannot pop\n");
    }

    printf("\nQueue\n");
    Queue q;
    initQueue(q);
    for (int i = 1; i <= 4; i++) {
        enqueue(q, i * 10);
        printf("enqueue %d\n", i * 10);
    }
    dequeue(q, x);
    printf("dequeue %d\n", x);
    dequeue(q, x);
    printf("dequeue %d\n", x);

    freeQueue(q);
    return 0;
}
