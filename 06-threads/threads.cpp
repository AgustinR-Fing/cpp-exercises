#include <stdio.h>
#include <thread>
#include <mutex>

const int THREADS = 4;
const int TIMES = 1000000;

// The variable all the threads share
int counter = 0;
std::mutex counterLock;

void addWithoutLock() {
    for (int i = 0; i < TIMES; i++) {
        counter++;
    }
}

void addWithLock() {
    for (int i = 0; i < TIMES; i++) {
        counterLock.lock();
        counter++;
        counterLock.unlock();
    }
}

// Starts the threads, waits for all of them and returns the final counter
int run(void (*work)()) {
    counter = 0;

    std::thread threads[THREADS];
    for (int i = 0; i < THREADS; i++) {
        threads[i] = std::thread(work);
    }
    for (int i = 0; i < THREADS; i++) {
        threads[i].join();
    }
    return counter;
}

int main() {
    printf("%d threads, each one adds 1 to the counter %d times\n", THREADS, TIMES);
    printf("Expected result: %d\n\n", THREADS * TIMES);

    printf("Without mutex: %d\n", run(addWithoutLock));
    printf("With mutex:    %d\n", run(addWithLock));
    return 0;
}
