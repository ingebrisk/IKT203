# IKT203 - Submission 6: The Algorithmic Organizer

## Build and run

```
cmake -S . -B build
cmake --build build
./build/Task-6 
```

## Part 4 - The Great Sort-Off

5000 accounts, all algorithms using the same callback (`CompareAccountsName`, sort by last name).

| Algorithm | Comparisons | Swaps | Time (ms) |
|---|---:|---:|---:|
| Selection Sort (array) | 12 497 500 | 4 891 | 183.7 |
| Selection Sort (list) | 12 497 500 | 5 000 | 200.6 |
| Bubble Sort (array) | 12 454 135 | 6 395 496 | 235.7 |
| Quick Sort (array) | 240 931 | 34 746 | 3.2 |
| Merge Sort (list) | 50 921 | 50 921 | 1.1 |

### Analysis

With n = 5000, n²/2 is about 12.5 million and n·log₂(n) is about 61 000, and the results match this almost exactly. Selection Sort always does n(n-1)/2 = 12 497 500 comparisons, and Bubble Sort does about the same plus about 6.4 million swaps. Merge Sort needs only about 51 000 comparisons and Quick Sort about 241 000, which is 50 to 250 times fewer, and the time drops from hundreds of milliseconds to a few milliseconds. If n were doubled, the O(n²) sorts would take about four times as long, while the O(n log n) sorts would take just over twice as long, so the gap keeps growing with bigger data. Selection Sort was harder on a list than on an array because a singly linked list has no indexes and no back pointers. On an array, moving the smallest element is one swap: `sorted[i] <-> sorted[minIndex]`. On a list you have to remember the node before the smallest one while walking, handle the special case where the smallest node is the head, and keep a tail pointer for the sorted chain, and every re-link must be done in the right order or the rest of the list is lost. The list version is also slower (200 ms vs 184 ms) with the same number of comparisons, because every step follows a pointer to somewhere else in memory, while an array is one continuous block that the CPU cache handles well.

## Part 5 - Linear search vs binary search

The same accounts searched for by account number. Linear search is `FindAccountByNumber()` from Submission 4; binary search is `TSort::BinarySearch()` on the array sorted by account number.

| Target | Linear search | Binary search |
|---|---:|---:|
| Early (index 10) | 11 | 12 |
| Middle (index 2500) | 2501 | 11 |
| Late (index 4990) | 4991 | 12 |
| Not existing | 5000 | 13 |