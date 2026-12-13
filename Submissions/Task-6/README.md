# IKT203 - Submission 6: The Algorithmic Organizer

## Part 4 - The Great Sort-Off

5000 accounts, Release build, Windows/MSVC. All algorithms using the same callback (`CompareAccountsName`, sort by last name).

| Algorithm | Comparisons | Swaps | Time (ms) |
|---|---:|---:|---:|
| Selection Sort (array) | 12 497 500 | 4 897 | 165.1 |
| Selection Sort (list) | 12 497 500 | 5 000 | 197.7 |
| Bubble Sort (array) | 12 445 819 | 6 265 354 | 181.1 |
| Quick Sort (array) | 232 355 | 27 722 | 3.8 |
| Merge Sort (list) | 50 774 | 50 774 | 2.9 |

### Analysis

With n = 5000, n²/2 is about 12.5 million and n·log₂(n) is about 61 000, and the results match this almost exactly. Selection Sort always does n(n-1)/2 = 12 497 500 comparisons, and Bubble Sort does about the same plus about 6.3 million swaps. Merge Sort needs about 51 000 comparisons and Quick Sort about 232 000. It is 50 to 250 times fewer, and the time drops from hundreds of milliseconds to a few milliseconds. If n were doubled, the O(n²) sorts would take about four times as long, while the O(n log n) sorts would take just over twice as long, so the gap keeps growing with bigger data. Selection Sort was harder on a list than on an array because a singly linked list has no indexes and no back pointers. On an array, moving the smallest element is one swap: `sorted[i] <-> sorted[minIndex]`. On a list you have to remember the node before the smallest one while walking, handle the special case where the smallest node is the head, and keep a tail pointer for the sorted chain, and every re-link must be done in the right order or the rest of the list is lost. The list version is also slower (198 ms vs 165 ms) with the same number of comparisons, because every step follows a pointer to somewhere else in memory, while an array is one continuous block that the CPU cache handles well.

## Part 5 - Linear search vs binary search

The same accounts searched for by account number. Linear search is `FindAccountByNumber()` from Submission 4. Binary search is `TSort::BinarySearch()` on the array sorted by account number.

| Target | Linear search | Binary search |
|---|---:|---:|
| Early (index 10) | 11 | 13 |
| Middle (index 2500) | 2501 | 12 |
| Late (index 4990) | 4991 | 8 |
| Not existing | 5000 | 13 |

### Separation of Concerns
`TSort` never prints anything. `BinarySearch()` returns the account (or `nullptr`) and sets an `EBinarySearchStatus`
(`Found`, `NotFound`, `NotSorted` or `WrongCriteria`). `main.cpp` reads the status and decides which message to show,
so all console output stays in main.
