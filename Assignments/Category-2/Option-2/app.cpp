// Option 2 (Advanced): Combined Corporate Directory.
// This file is the console UI only. All data handling, sorting and searching lives in TCorporateDirectory.

#include <iostream>
#include <iomanip>
#include <string>
#include "app.h"
#include "TCorporateDirectory.h"

using namespace std;

namespace {

	const int DefaultRowCount = 20;

	// Input helpers. getline is used everywhere so names and numbers never mix in the input buffer. //

	// Returns false when the input stream is closed.
	bool ReadLine(const string& aPrompt, string& aResult) {
		cout << aPrompt;
		if (!getline(cin, aResult)) {
			return false;
		}
		// Trim spaces at both ends.
		size_t start = aResult.find_first_not_of(" \t\r");
		size_t end = aResult.find_last_not_of(" \t\r");
		aResult = (start == string::npos) ? "" : aResult.substr(start, end - start + 1);
		return true;
	}

	// Reads an integer. Empty input returns aDefault, invalid input returns -1.
	int ReadNumber(const string& aPrompt, int aDefault) {
		string text;
		if (!ReadLine(aPrompt, text)) return -1;
		if (text.empty()) return aDefault;
		try {
			size_t used = 0;
			int value = stoi(text, &used);
			return (used == text.size()) ? value : -1;
		} catch (...) {
			return -1;
		}
	}


	// Output helpers //

	void PrintHeader(const string& aTitle) {
		cout << "\n==================================================================" << endl;
		cout << "  " << aTitle << endl;
		cout << "==================================================================" << endl;
	}

	void PrintTableHeader() {
		cout << "  " << left << setw(6) << "#" << setw(8) << "ID" << setw(20) << "Last name"
			<< setw(16) << "First name" << "Department" << right << endl;
		cout << "  " << string(62, '-') << endl;
	}

	void PrintEmployeeRow(int aRowNumber, const TEmployee* aEmployee) {
		cout << "  " << left << setw(6) << aRowNumber << setw(8) << aEmployee->GetEmployeeID()
			<< setw(20) << aEmployee->GetLastName() << setw(16) << aEmployee->GetFirstName()
			<< aEmployee->GetDepartmentName() << right << endl;
	}

	void PrintSummary(const string& aName, const TOperationSummary& aSummary) {
		cout << "  " << left << setw(28) << aName << right
			<< setw(12) << aSummary.comparisons << " comparisons"
			<< setw(10) << aSummary.swaps << " swaps/re-links"
			<< setw(11) << fixed << setprecision(3) << aSummary.timeSpentMs << " ms\n";
	}


	// Menu actions //

	// Task 1 result: walks the sorted master linked list.
	void ShowMasterRollCall(const TCorporateDirectory& aDirectory) {
		int rows = ReadNumber("How many employees to show? (Enter = " + to_string(DefaultRowCount) + ", 0 = all): ", DefaultRowCount);
		if (rows < 0) {
			cout << "Invalid number." << endl;
			return;
		}
		if (rows == 0) rows = aDirectory.GetEmployeeCount();

		PrintHeader("Task 1 - Master Roll Call (Merge Sort on linked list: last name, first name)");
		PrintTableHeader();
		int rowNumber = 1;
		for (const TListNode<TEmployee*>* node = aDirectory.GetMasterList().GetFirst();
			node != nullptr && rowNumber <= rows; node = node->GetNext()) {
			PrintEmployeeRow(rowNumber++, node->GetData());
		}
		cout << "  Showing " << (rowNumber - 1) << " of " << aDirectory.GetEmployeeCount() << " employees." << endl;
	}

	// Task 2 result: walks the master array, printing a heading every time the department changes.
	void ShowOrganizationalChart(const TCorporateDirectory& aDirectory) {
		int rowsPerDepartment = ReadNumber("Employees to show per department? (Enter = 5, 0 = all): ", 5);
		if (rowsPerDepartment < 0) {
			cout << "Invalid number." << endl;
			return;
		}

		PrintHeader("Task 2 - Organizational Chart (Quick Sort on array: department, last name, first name)");
		int index = 0;
		const TEmployee* employee = aDirectory.GetMasterArrayAt(index);
		while (employee != nullptr) {
			EDepartment department = employee->GetDepartment();
			int shown = 0;
			int total = 0;
			cout << endl << "  [" << employee->GetDepartmentName() << "]" << endl;
			PrintTableHeader();
			while (employee != nullptr && employee->GetDepartment() == department) {
				if (rowsPerDepartment == 0 || shown < rowsPerDepartment) {
					PrintEmployeeRow(index + 1, employee);
					shown++;
				}
				total++;
				employee = aDirectory.GetMasterArrayAt(++index);
			}
			if (shown < total) {
				cout << "  ... and " << (total - shown) << " more (" << total << " in total)" << endl;
			}
		}
	}

	// Task 3: prompt for a name and Binary Search the alphabetically sorted search array.
	void LookupEmployee(const TCorporateDirectory& aDirectory) {
		PrintHeader("Task 3 - Employee Lookup (Binary Search on alphabetical array)");
		string lastName;
		string firstName;
		if (!ReadLine("Enter last name : ", lastName)) return;
		if (!ReadLine("Enter first name: ", firstName)) return;
		if (lastName.empty() || firstName.empty()) {
			cout << "Both last name and first name are required." << endl;
			return;
		}

		TOperationSummary binarySummary;
		TSearchRange range = aDirectory.FindEmployee(lastName, firstName, binarySummary);

		if (!range.IsFound()) {
			cout << endl << "  No employee named \"" << firstName << " " << lastName << "\" was found." << endl;
		} else {
			cout << endl << "  Found " << range.GetCount() << " employee(s):" << endl;
			PrintTableHeader();
			for (int i = range.first; i <= range.last; i++) {
				PrintEmployeeRow(i + 1, aDirectory.GetSearchArrayAt(i));
			}
		}

		// Same search with Linear Search, to show why sorting first pays off.
		TOperationSummary linearSummary;
		aDirectory.FindEmployeeLinear(lastName, firstName, linearSummary);
		cout << endl << "  Search cost on " << aDirectory.GetSearchArraySize() << " employees:" << endl;
		PrintSummary("Binary Search (first+last)", binarySummary);
		PrintSummary("Linear Search (first hit)", linearSummary);
	}

	// Extra search: list a whole department with a binary range search on the org chart array.
	void ShowDepartment(const TCorporateDirectory& aDirectory) {
		PrintHeader("Extra - Department Lookup (Binary range search on org chart array)");
		int departmentCount = static_cast<int>(EDepartment::Count);
		for (int i = 0; i < departmentCount; i++) {
			cout << "  " << (i + 1) << ". " << DepartmentToString(static_cast<EDepartment>(i)) << endl;
		}
		int choice = ReadNumber("Choose department: ", -1);
		if (choice < 1 || choice > departmentCount) {
			cout << "Invalid department." << endl;
			return;
		}

		TOperationSummary summary;
		TSearchRange range = aDirectory.FindDepartment(static_cast<EDepartment>(choice - 1), summary);
		if (!range.IsFound()) {
			cout << "  Nobody works in this department." << endl;
			return;
		}
		PrintTableHeader();
		for (int i = range.first; i <= range.last; i++) {
			PrintEmployeeRow(i + 1, aDirectory.GetMasterArrayAt(i));
		}
		cout << endl << "  " << range.GetCount() << " employees found at index " << range.first << " - " << range.last << "." << endl;
		PrintSummary("Binary range search", summary);
	}

	void ShowPerformance(const TCorporateDirectory& aDirectory) {
		PrintHeader("Performance summary (" + to_string(aDirectory.GetEmployeeCount()) + " employees)");
		PrintSummary("Merge Sort (linked list)", aDirectory.GetMergeSortSummary());
		PrintSummary("Quick Sort (array)", aDirectory.GetQuickSortSummary());
		cout << "  Org chart array sorted correctly : " << (aDirectory.VerifyMasterArraySorted() ? "yes" : "NO") << endl;
		cout << "  Search array sorted correctly    : " << (aDirectory.VerifySearchArraySorted() ? "yes" : "NO") << endl;
	}

	void PrintMenu() {
		cout << endl << "---------------- Corporate Directory ----------------" << endl;
		cout << "  1. Master Roll Call       (Task 1 - Merge Sort)" << endl;
		cout << "  2. Organizational Chart   (Task 2 - Quick Sort)" << endl;
		cout << "  3. Employee Lookup        (Task 3 - Binary Search)" << endl;
		cout << "  4. Department Lookup      (Extra  - Binary range search)" << endl;
		cout << "  5. Performance summary" << endl;
		cout << "  0. Exit" << endl;
	}
}

int RunApp(int argc, char* argv[]) {
	(void)argc;
	(void)argv;

	TCorporateDirectory directory;	// on the stack. Its destructor frees everything when RunApp returns

	// Data pipeline: load, then run all three tasks once //
	int count = directory.LoadEmployees();
	if (count == 0) {
		cout << "No employees were loaded. Check that list_names.txt exists in the Structure folder." << endl;
		return 1;
	}
	cout << endl << "Loaded " << count << " employees into the master linked list and the master array." << endl;

	directory.SortMasterList();
	directory.SortMasterArray();
	directory.BuildSearchArray();
	ShowPerformance(directory);

	// --- Menu ---
	bool running = true;
	while (running) {
		PrintMenu();
		int choice = ReadNumber("Choice: ", -1);
		if (!cin) break;	// input closed

		switch (choice) {
		case 1: ShowMasterRollCall(directory); break;
		case 2: ShowOrganizationalChart(directory); break;
		case 3: LookupEmployee(directory); break;
		case 4: ShowDepartment(directory); break;
		case 5: ShowPerformance(directory); break;
		case 0: running = false; break;
		default: cout << "Invalid choice, try again." << endl; break;
		}
	}

	cout << "Goodbye!" << endl;
	return 0;
}
