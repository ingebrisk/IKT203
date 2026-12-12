# Category 2 – Option 2: Combined Corporate Directory

Option 2 is selected.

The program loads all names from `list_names.txt` with `ReadNamesFromFile`, runs the three tasks, prints a performance summary and opens a menu.

## Menu
| Choice | What it does |
|---|---|
| `1` | Master Roll Call. Shows the merge-sorted linked list. Asks how many employees to show |
| `2` | Organizational Chart. Shows the quick-sorted array grouped by department. Asks how many employees to show per department |
| `3` | Employee Lookup. Asks for a last name and a first name, finds them with Binary Search and compares the cost with a Linear Search |
| `4` | Department Lookup. Lists the departments, then shows everyone in the chosen one with a binary range search |
| `5` | Performance summary. Comparisons, swaps/re-links and time for both sorts, and whether both arrays are sorted correctly |
| `0` | Exits |

## Files
| File | Purpose |
|---|---|
| `app.cpp` | Console UI (menu, input, printing) |
| `TCorporateDirectory.h/.cpp` | Loads data, owns the structures, runs the tasks, holds the compare callbacks |
| `TEmployee.h` | `TEmployee` class and `EDepartment` enum |
| `TLinkedList.h` | Template singly linked list with Merge Sort |
| `TArrayAlgorithms.h` | Template Quick Sort, Binary Search, range search, Linear Search |
| `FCompare.h` | Template compare callback `FCompare<T>` |
| `TOperationSummary.h` | Comparisons, swaps and time per run |

The sorting and search algorithms are adapted from Submission 6 (`sort.h`) and made generic with templates and an `FCompare<T>` callback.

