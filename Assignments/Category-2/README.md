# Category 2 – Option 2: Combined Corporate Directory

Option 2 is selected in `Category-2/CMakeLists.txt` (`BUILD_CATEGORY_2_OPTION_1` = `OFF`).

The program loads all names from `list_names.txt` with `ReadNamesFromFile`, runs the three tasks, prints a performance summary and opens a menu.

## Tasks
| Task | Algorithm | Data | Sort key |
|---|---|---|---|
| 1. Master Roll Call | Merge Sort | Master linked list | Last name, first name |
| 2. Organizational Chart | Quick Sort (in-place) | Master array | Department, last name, first name |
| 3. Employee Lookup | Binary Search | New array copied from the sorted list | Last name, first name (user input) |
| Extra: Department Lookup | Binary range search | Master array | Department |

Name lookups are case-insensitive. Binary Search returns the first match, so employees with duplicate names are all shown.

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

