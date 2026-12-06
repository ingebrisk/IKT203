#pragma once
#include <string>
#include <random>
#include "TEmployee.h"
#include "TLinkedList.h"
#include "TArrayAlgorithms.h"
#include "TOperationSummary.h"

/*
 * The data/processing side of the Combined Corporate Directory (See app.cpp for the UI).
 *
 * MEMORY OWNERSHIP:
 *  - masterList  OWNS every TEmployee (ownsData = true). Its destructor deletes them.
 *  - masterArray only BORROWS the same pointers. The directory deletes the array itself (delete[]), never the employees.
 *  - searchArray only BORROWS the same pointers as well (built from the sorted list in Task 3). So every TEmployee is created once with new and deleted exactly once.
 */
class TCorporateDirectory {
private:
	TLinkedList<TEmployee*> masterList;		// owner of all employees, sorted by name in Task 1
	TEmployee** masterArray;				// borrowed pointers, sorted by department/name in Task 2
	int arraySize;
	int arrayCapacity;
	TEmployee** searchArray;				// borrowed pointers, copy of the sorted list for Task 3
	int searchSize;

	bool isListSorted;
	bool isArraySorted;
	TOperationSummary mergeSortSummary;
	TOperationSummary quickSortSummary;

	std::mt19937 randomEngine;
	int nextEmployeeID;

	// Callback for ReadNamesFromFile: creates one employee and adds it to BOTH master structures.
	bool OnNameRead(const int aIndex, const int aTotalCount, const std::string& aFirstName, const std::string& aLastName);

	// Makes room for more pointers in masterArray (doubling), in case the file has more names than the header says.
	void GrowArray(int aMinCapacity);

	EDepartment GetRandomDepartment();

public:
	TCorporateDirectory();
	~TCorporateDirectory();

	// The directory owns arrays (and through masterList, the employees), so copying would cause a double delete.
	TCorporateDirectory(const TCorporateDirectory&) = delete;
	TCorporateDirectory& operator=(const TCorporateDirectory&) = delete;

	// Reads list_names.txt. Returns the number of employees loaded.
	int LoadEmployees();

	// Task 1: Merge Sort of the master linked list by last name, then first name.
	void SortMasterList();

	// Task 2: Quick Sort of the master array (in-place) by department, last name, first name.
	void SortMasterArray();

	// Task 3 (step 1): copies the alphabetically sorted list into a new, separate array for Binary Search.
	// Returns false if the list has not been sorted yet.
	bool BuildSearchArray();

	// Task 3 (step 2): Binary Search on the search array. Returns every employee with exactly this name (case-insensitive).
	TSearchRange FindEmployee(const std::string& aLastName, const std::string& aFirstName, TOperationSummary& aSummary) const;

	// Same lookup as FindEmployee, but with Linear Search, to compare the number of comparisons.
	int FindEmployeeLinear(const std::string& aLastName, const std::string& aFirstName, TOperationSummary& aSummary) const;

	// Extra: Binary range search on the org chart array. Returns everybody in the department.
	TSearchRange FindDepartment(EDepartment aDepartment, TOperationSummary& aSummary) const;

	// Verification of the sort results (O(n) each).
	bool VerifyMasterArraySorted() const;
	bool VerifySearchArraySorted() const;

	// Read-only access for the UI.
	int GetEmployeeCount() const { return masterList.GetCount(); }
	const TLinkedList<TEmployee*>& GetMasterList() const { return masterList; }
	const TEmployee* GetMasterArrayAt(int aIndex) const;
	const TEmployee* GetSearchArrayAt(int aIndex) const;
	int GetSearchArraySize() const { return searchSize; }
	bool IsListSorted() const { return isListSorted; }
	bool IsArraySorted() const { return isArraySorted; }
	bool IsSearchArrayReady() const { return searchArray != nullptr; }
	const TOperationSummary& GetMergeSortSummary() const { return mergeSortSummary; }
	const TOperationSummary& GetQuickSortSummary() const { return quickSortSummary; }
};
