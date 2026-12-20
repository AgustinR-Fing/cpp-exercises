# cpp-exercises

C++ exercises to practice data structures, memory, sorting and threads.
You need g++ with C++17. Each folder has a README with the commands to build and run it.

- `01-linked-list/`: a linked list. Pointers and dynamic memory.
- `02-bst/`: a binary search tree. Recursion and the three traversals.
- `03-stack-queue/`: a stack with an array and a queue with a linked list.
- `04-memory/`: my own `new` and `delete` on top of a fixed buffer.
- `05-sorting/`: mergesort, quicksort and heapsort, timed with `chrono`.
- `06-threads/`: threads and a mutex. A race condition and how to fix it.

## Commits

I follow [Conventional Commits](https://www.conventionalcommits.org/): `type: short description`. The goal is a history that is simple and easy to read.

| Type | Use |
|---|---|
| `feat` | something new |
| `fix` | a bug fix |
| `docs` | documentation only |
| `chore` | dependencies and config |
| `refactor` | change the code, same behavior |
| `style` | format or comments |
| `test` | tests |
