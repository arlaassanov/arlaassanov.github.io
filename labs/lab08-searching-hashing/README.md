# Lab 8 — Searching and Hashing

CMP2003 Data Structures & Algorithms (C++), Bahçeşehir University, 2026–2027.

## What it does

**Searching** (returns the index of the item, or -1, and counts comparisons):
- **Sequential search** — checks every element in turn. O(n)
- **Binary search** — sorted array; looks at the middle and drops half each step. O(log n)
- **Interpolation search** — sorted array; guesses the position from the value. About O(log log n) on evenly spread data

**Hashing** with `hash(key) = key % HTSize`:
- **Linear probing** — on a collision, try the next slot `(index + 1) % HTSize`
- **Chaining** — every slot holds a linked list; new keys go to the front

On 1000 evenly spread numbers: sequential needs up to 1000 comparisons, binary 10, interpolation 1.

## Run

```bash
g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
```

Result: 100/100 on the course autograder (22/22 checks).
