# 06 - Threads and mutex

Four threads add to the same counter. Without a mutex some additions are lost. With a mutex the result is always right.

```
g++ -std=c++17 -Wall -pthread -o threads.out threads.cpp
./threads.out
```
