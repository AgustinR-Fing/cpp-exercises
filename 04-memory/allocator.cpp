#include <stdio.h>

const int BUFFER_SIZE = 256;

// All blocks start with a header. The memory for the user comes after it
struct Header {
    int size;     // bytes available
    bool free;
};

const int HEADER = sizeof(Header);

// All the memory we can give out
alignas(8) char buffer[BUFFER_SIZE];

// At the start there is only one big free block
void initAllocator() {
    Header* h = (Header*)buffer;
    h->size = BUFFER_SIZE - HEADER;
    h->free = true;
}

// Like new, but only gives memory. Returns nullptr if there is no space
void* myNew(int size) {
    if (size <= 0) {
        return nullptr;
    }
    // round up to a multiple of 8
    if (size % 8 != 0) {
        size = size + 8 - size % 8;
    }

    int pos = 0;
    while (pos < BUFFER_SIZE) {
        Header* h = (Header*)(buffer + pos);
        if (h->free && h->size >= size) {
            // if there is space for another block, split this one
            if (h->size >= size + HEADER + 8) {
                Header* next = (Header*)(buffer + pos + HEADER + size);
                next->size = h->size - size - HEADER;
                next->free = true;
                h->size = size;
            }
            h->free = false;
            return buffer + pos + HEADER;
        }
        pos = pos + HEADER + h->size;
    }
    return nullptr;
}

// Like delete. The block becomes free and joins the free blocks next to it
void myDelete(void* p) {
    if (p == nullptr) {
        return;
    }
    Header* h = (Header*)((char*)p - HEADER);
    h->free = true;

    int pos = 0;
    while (pos < BUFFER_SIZE) {
        Header* a = (Header*)(buffer + pos);
        int nextPos = pos + HEADER + a->size;
        if (a->free && nextPos < BUFFER_SIZE) {
            Header* b = (Header*)(buffer + nextPos);
            if (b->free) {
                a->size = a->size + HEADER + b->size;
                continue;
            }
        }
        pos = nextPos;
    }
}

// Show every block of the buffer
void printBlocks() {
    int pos = 0;
    while (pos < BUFFER_SIZE) {
        Header* h = (Header*)(buffer + pos);
        printf("  at %3d: size %3d, %s\n", pos, h->size, h->free ? "free" : "used");
        pos = pos + HEADER + h->size;
    }
}

int main() {
    initAllocator();
    printf("start\n");
    printBlocks();

    int* a = (int*)myNew(4 * sizeof(int));
    char* b = (char*)myNew(48);
    int* c = (int*)myNew(40);
    for (int i = 0; i < 4; i++) {
        a[i] = i * 10;
    }
    printf("\nafter three myNew\n");
    printBlocks();
    printf("a has: %d %d %d %d\n", a[0], a[1], a[2], a[3]);

    myDelete(b);
    printf("\nafter myDelete(b)\n");
    printBlocks();

    int* d = (int*)myNew(8);
    printf("\nafter myNew(8): it uses the hole of b\n");
    printBlocks();

    myDelete(a);
    myDelete(d);
    printf("\nafter myDelete(a) and myDelete(d)\n");
    printBlocks();

    myDelete(c);
    printf("\nafter myDelete(c)\n");
    printBlocks();

    if (myNew(1000) == nullptr) {
        printf("\nmyNew(1000): not enough memory\n");
    }
    return 0;
}
