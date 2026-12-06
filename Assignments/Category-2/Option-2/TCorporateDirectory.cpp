#include "TCorporateDirectory.h"
#include "StructureReader.h"

// Comparison callbacks (FCompare<TEmployee*>). They are only used inside this file.
namespace {

	// Task 1 and Task 3 key. 1. last name, 2. first name.
	// Time: O(L) where L is the length of the names, Space: O(1)
	int CompareByName(TEmployee* const a, TEmployee* const b) {
		int result = CompareTextIgnoreCase(a->GetLastName(), b->GetLastName());
		if (result != 0) {
			return result;
		}
		return CompareTextIgnoreCase(a->GetFirstName(), b->GetFirstName());
	}

	// Compares only the department NAME (alphabetical), not the enum value.
	// Time: O(1) (department names are short and fixed), Space: O(1)
	int CompareByDepartment(TEmployee* const a, TEmployee* const b) {
		return CompareTextIgnoreCase(a->GetDepartmentName(), b->GetDepartmentName());
	}

	// Task 2 multi-key. 1. department, 2. last name, 3. first name.
	// Reuses the two callbacks above (DRY). only when the department is equal do we look at the name.
	// Time: O(L), Space: O(1)
	int CompareByDepartmentThenName(TEmployee* const a, TEmployee* const b) {
		int result = CompareByDepartment(a, b);
		if (result != 0) {
			return result;
		}
		return CompareByName(a, b);
	}
}

// TCorporateDirectory

TCorporateDirectory::TCorporateDirectory()
	: masterList(true),		// the master list owns the employees
	randomEngine(std::random_device{}()) {
	masterArray = nullptr;
	arraySize = 0;
	arrayCapacity = 0;
	searchArray = nullptr;
	searchSize = 0;
	isListSorted = false;
	isArraySorted = false;
	nextEmployeeID = 1000;
}

TCorporateDirectory::~TCorporateDirectory() {
	// Only the pointer arrays are deleted here. The employees are deleted by masterList's destructor, which runs automatically after this destructor body.
	delete[] searchArray;
	delete[] masterArray;
}

EDepartment TCorporateDirectory::GetRandomDepartment() {
	std::uniform_int_distribution<int> distribution(0, static_cast<int>(EDepartment::Count) - 1);
	return static_cast<EDepartment>(distribution(randomEngine));
}

// Time: O(n), Space: O(n)
void TCorporateDirectory::GrowArray(int aMinCapacity) {
	int newCapacity = arrayCapacity > 0 ? arrayCapacity : 16;
	while (newCapacity < aMinCapacity) {
		newCapacity *= 2;
	}
	TEmployee** newArray = new TEmployee*[newCapacity];
	for (int i = 0; i < arraySize; i++) {
		newArray[i] = masterArray[i];
	}
	delete[] masterArray;	// old pointer array only, never the employees
	masterArray = newArray;
	arrayCapacity = newCapacity;
}

// Time: O(1) amortized, Space: O(1) per employee
bool TCorporateDirectory::OnNameRead(const int aIndex, const int aTotalCount, const std::string& aFirstName, const std::string& aLastName) {
	// First call. The file header tells us how many names there are, so allocate the array once.
	if (aIndex == 0 && aTotalCount > arrayCapacity) {
		GrowArray(aTotalCount);
	}
	if (arraySize >= arrayCapacity) {
		GrowArray(arraySize + 1);
	}

	TEmployee* employee = new TEmployee(nextEmployeeID++, aFirstName, aLastName, GetRandomDepartment());
	masterList.Append(employee);			// owner
	masterArray[arraySize++] = employee;	// same pointer, borrowed
	return true;	// keep reading
}

// Time: O(n), Space: O(n)
int TCorporateDirectory::LoadEmployees() {
	if (masterList.IsEmpty()) {
		ReadNamesFromFile(this, &TCorporateDirectory::OnNameRead);
	}
	return masterList.GetCount();
}

// Time: O(n log n), Space: O(log n)
void TCorporateDirectory::SortMasterList() {
	mergeSortSummary.Reset();
	masterList.MergeSort(CompareByName, mergeSortSummary);
	isListSorted = true;
}

// Time: O(n log n) average, Space: O(log n)
void TCorporateDirectory::SortMasterArray() {
	quickSortSummary.Reset();
	TArrayAlgorithms<TEmployee*>::QuickSort(masterArray, arraySize, CompareByDepartmentThenName, quickSortSummary);
	isArraySorted = true;
}

// Time: O(n), Space: O(n)
bool TCorporateDirectory::BuildSearchArray() {
	if (!isListSorted) {
		return false;	// Binary Search needs sorted data
	}
	delete[] searchArray;	// in case it is rebuilt
	searchArray = masterList.ToArray();
	searchSize = masterList.GetCount();
	return true;
}

// Time: O(log n), Space: O(log n)
TSearchRange TCorporateDirectory::FindEmployee(const std::string& aLastName, const std::string& aFirstName, TOperationSummary& aSummary) const {
	if (searchArray == nullptr) {
		return TSearchRange();
	}
	// Temporary search key on the stack. It is never stored in a data structure, only compared against.
	TEmployee key(0, aFirstName, aLastName, EDepartment::Count);
	return TArrayAlgorithms<TEmployee*>::BinarySearchRange(searchArray, searchSize, &key, CompareByName, aSummary);
}

// Time: O(n), Space: O(1)
int TCorporateDirectory::FindEmployeeLinear(const std::string& aLastName, const std::string& aFirstName, TOperationSummary& aSummary) const {
	if (searchArray == nullptr) {
		return -1;
	}
	TEmployee key(0, aFirstName, aLastName, EDepartment::Count);
	return TArrayAlgorithms<TEmployee*>::LinearSearch(searchArray, searchSize, &key, CompareByName, aSummary);
}

// Time: O(log n), Space: O(log n)
TSearchRange TCorporateDirectory::FindDepartment(EDepartment aDepartment, TOperationSummary& aSummary) const {
	if (!isArraySorted) {
		return TSearchRange();
	}
	// The array is sorted by department first, so all employees of one department are next to each other.
	TEmployee key(0, "", "", aDepartment);
	return TArrayAlgorithms<TEmployee*>::BinarySearchRange(masterArray, arraySize, &key, CompareByDepartment, aSummary);
}

bool TCorporateDirectory::VerifyMasterArraySorted() const {
	return TArrayAlgorithms<TEmployee*>::IsSorted(masterArray, arraySize, CompareByDepartmentThenName);
}

bool TCorporateDirectory::VerifySearchArraySorted() const {
	return TArrayAlgorithms<TEmployee*>::IsSorted(searchArray, searchSize, CompareByName);
}

const TEmployee* TCorporateDirectory::GetMasterArrayAt(int aIndex) const {
	if (aIndex < 0 || aIndex >= arraySize) {
		return nullptr;
	}
	return masterArray[aIndex];
}

const TEmployee* TCorporateDirectory::GetSearchArrayAt(int aIndex) const {
	if (aIndex < 0 || aIndex >= searchSize) {
		return nullptr;
	}
	return searchArray[aIndex];
}
