#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>

#include "main.h"
#include "bankAccount.h"
#include "singleLinkedList.h"
#include "sort.h"

using namespace std;

const int ARRAY_SIZE = 5000;
// Fixed seed so the run is repeatable and matches the tables in README
// Change to time(0) for a new dataset every run.
const unsigned int RANDOM_SEED = 203;


//// PART 4 - Callback implementations ////

int CompareAccountsName(TBankAccount* a, TBankAccount* b){
	string lastNameA = a->GetOwnerLastName();
	string lastNameB = b->GetOwnerLastName();
	if (lastNameA < lastNameB){
		return -1;
	} else if (lastNameB < lastNameA){
		return 1;
	} else {
		return 0;							// if they are the same
	}
}

int CompareAccountsBalance(TBankAccount* a, TBankAccount* b){
	double balanceA = a->GetBalance();
	double balanceB = b->GetBalance();
	if (balanceA < balanceB){
		return -1;
	} else if (balanceB < balanceA){
		return 1;
	} else {
		return 0;							// if they are the same
	}
}

// Account numbers are unique, so this is used to search for ONE specific account.
int CompareAccountsNumber(TBankAccount* a, TBankAccount* b){
	return a->GetAccountNumber().compare(b->GetAccountNumber());
}

// Linear search from Submission 5 //

TBankAccount* FindAccountByNumber(TBankAccount** accountArray, int arraySize, const string& accountNumber, SearchSummary& summary){
	clock_t start = clock();
	for (int i = 0; i < arraySize; i++){
		summary.comparisons++;
		if (accountArray[i]->GetAccountNumber() == accountNumber){
			clock_t end = clock();
			summary.timeSpentMs = CalculatTimeMs(start, end);
			return accountArray[i];
		}
	}
	clock_t end = clock();
	summary.timeSpentMs = CalculatTimeMs(start, end);
	return nullptr;
}

// Print and check helpers //

void PrintSummary(OperationSummary summary){
	cout << "SUMMARY: " << endl;
	cout << "	Comparisons: " << summary.comparisons << " times" << endl;
	cout << "	Swaps: " << summary.swaps << " times" << endl;
	cout << "	Duration: " << summary.timeSpentMs << " ms." << endl;
}

void PrintSortArray(TBankAccount** sorted, int amount){
	cout << "{ ";
	for (int i = 0; i < amount; i++){
		cout << "[" << sorted[i]->GetOwnerLastName() << ", " << sorted[i]->GetBalance() << "] ";
	}
	cout << "}" << endl;
}

void PrintSortList(TLinkedList* sorted, int amount){
	TBankNode* node = sorted->GetHead();
	int count = 0;
	cout << "{ ";
	while (node != nullptr && count < amount){
		TBankAccount* account = node->GetAccount();
		cout << "[" << account->GetOwnerLastName() << ", " << account->GetBalance() << "] ";
		node = node->GetNext();
		count++;
	}
	cout << "}" << endl;
}

bool IsArraySorted(TBankAccount** anArray, int aSize, FCompareAccounts aCompare){
	for (int i = 0; i < aSize - 1; i++){
		if (aCompare(anArray[i], anArray[i + 1]) > 0) return false;
	}
	return true;
}

bool IsListSorted(TLinkedList* aList, int anExpectedSize, FCompareAccounts aCompare){
	int count = 0;
	TBankNode* node = aList->GetHead();
	while (node != nullptr){
		count++;
		if (node->GetNext() != nullptr && aCompare(node->GetAccount(), node->GetNext()->GetAccount()) > 0) return false;
		node = node->GetNext();
	}
	return count == anExpectedSize;		// also checks that no node was lost
}

void PrintTableHeader(){
	cout << left << setw(26) << "Algorithm" << right << setw(14) << "Comparisons" << setw(14) << "Swaps" << setw(14) << "Time (ms)" << "  Sorted?" << endl;
	cout << string(78, '-') << endl;
}

void PrintTableRow(string aName, OperationSummary aSummary, bool aSorted){
	cout << left << setw(26) << aName << right << setw(14) << aSummary.comparisons << setw(14) << aSummary.swaps
	     << setw(14) << fixed << setprecision(3) << aSummary.timeSpentMs << "  " << (aSorted ? "yes" : "NO") << endl;
	cout.unsetf(ios::fixed);
	cout << setprecision(6);
}

// Runs all four algorithms with the same callback (fair comparison).
void RunSortOff(TSort& aSort, string aTitle, FCompareAccounts aCompare){
	cout << endl << "THE GREAT SORT-OFF: " << aTitle << " (" << ARRAY_SIZE << " accounts)" << endl;

	OperationSummary selArray, selList, bubble, quick, merge;
	TBankAccount** selArrayResult = aSort.SelectionSortArray(aCompare, selArray);
	TLinkedList*   selListResult  = aSort.SelectionSortList(aCompare, selList);
	TBankAccount** bubbleResult   = aSort.BubbleSortArray(aCompare, bubble);
	TBankAccount** quickResult    = aSort.QuickSort(aCompare, quick);
	TLinkedList*   mergeResult    = aSort.MergeSort(aCompare, merge);

	PrintTableHeader();
	PrintTableRow("Selection Sort (array)", selArray, IsArraySorted(selArrayResult, ARRAY_SIZE, aCompare));
	PrintTableRow("Selection Sort (list)",  selList,  IsListSorted(selListResult, ARRAY_SIZE, aCompare));
	PrintTableRow("Bubble Sort (array)",    bubble,   IsArraySorted(bubbleResult, ARRAY_SIZE, aCompare));
	PrintTableRow("Quick Sort (array)",     quick,    IsArraySorted(quickResult, ARRAY_SIZE, aCompare));
	PrintTableRow("Merge Sort (list)",      merge,    IsListSorted(mergeResult, ARRAY_SIZE, aCompare));

	cout << "First 8 from Quick Sort:  ";
	PrintSortArray(quickResult, 8);
	cout << "First 8 from Merge Sort:  ";
	PrintSortList(mergeResult, 8);

	// Only the pointer arrays / list nodes are deleted, the accounts are owned by bankList.
	delete[] selArrayResult;
	delete[] bubbleResult;
	delete[] quickResult;
	delete selListResult;
	delete mergeResult;
}

// UI side of TSort::BinarySearch(): turns the status into a message for the user.
// Returns true if the search actually ran (Found or NotFound).
bool ReportBinarySearchStatus(EBinarySearchStatus aStatus){
	switch (aStatus){
	case EBinarySearchStatus::NotSorted:
		cout << "BinarySearch refused: the array is not sorted. Call a SortArrayBy...() method first." << endl;
		return false;
	case EBinarySearchStatus::WrongCriteria:
		cout << "BinarySearch refused: the array is sorted by a different criteria than the callback." << endl;
		return false;
	default:
		return true;
	}
}

int main(){
	srand(RANDOM_SEED);
	TLinkedList bankList(true);		// owns the accounts
	TBankAccount** accounts = new TBankAccount*[ARRAY_SIZE];
	bool usedNames[70][70] = {};

	// makes accounts for the single linked list and the array (same pointers in both)
	int count = 0;
	while (count < ARRAY_SIZE) {
		int firstNameNumber = rand() % 70;
		int lastNameNumber = rand() % 70;

		while (usedNames[firstNameNumber][lastNameNumber]) {
			firstNameNumber = rand() % 70;
			lastNameNumber = rand() % 70;
		}
		usedNames[firstNameNumber][lastNameNumber] = true;

		string prename = firstNames[firstNameNumber];
		string surname = lastNames[lastNameNumber];
		int accountsTheyOwn = 5 + rand() % 6;
		for (int x = 0; x < accountsTheyOwn; x++){
			if (count == ARRAY_SIZE){
				break;
			}
			TBankAccount* account = GenerateRandomAccounts(prename, surname);
			bankList.Append(account);
			accounts[count] = account;
			count++;
		}
		// Note: the last person may get fewer than 5 accounts, since generation stops at ARRAY_SIZE.
	}

	TSort sort(&bankList, accounts, ARRAY_SIZE);

	// PART 4 //
	RunSortOff(sort, "sort by LAST NAME", CompareAccountsName);
	RunSortOff(sort, "sort by BALANCE", CompareAccountsBalance);

	cout << endl << "Original array is unchanged, first 5: ";
	PrintSortArray(accounts, 5);

	// PART 5 //
	cout << endl << "PART 5: INTEGRATED BINARY SEARCH" << endl;

	// Guard test. Searching before anything is sorted must be refused.
	OperationSummary guardSummary;
	TBankAccount guardKey("", "", "0000.00.00000", EBankAccountType::Checking, 0);
	EBinarySearchStatus guardStatus;
	sort.BinarySearch(&guardKey, CompareAccountsNumber, guardSummary, guardStatus);
	ReportBinarySearchStatus(guardStatus);

	// Demo by last name
	OperationSummary sortNameSummary;
	sort.SortArrayByLastName(CompareAccountsName, sortNameSummary);
	TBankAccount nameKey("", "Nordmann", "", EBankAccountType::Checking, 0);
	OperationSummary nameSearchSummary;
	EBinarySearchStatus nameStatus;
	TBankAccount* nameFound = sort.BinarySearch(&nameKey, CompareAccountsName, nameSearchSummary, nameStatus);
	ReportBinarySearchStatus(nameStatus);
	cout << "Binary search for last name 'Nordmann': ";
	if (nameFound != nullptr){
		cout << nameFound->GetOwnerFirstName() << " " << nameFound->GetOwnerLastName() << " (" << nameFound->GetAccountNumber() << ")";
	} else {
		cout << "not found";
	}
	cout << ", comparisons: " << nameSearchSummary.comparisons << endl;

	// Guard test. Callback does not match the sort criteria
	OperationSummary wrongSummary;
	EBinarySearchStatus wrongStatus;
	sort.BinarySearch(&nameKey, CompareAccountsBalance, wrongSummary, wrongStatus);
	ReportBinarySearchStatus(wrongStatus);

	// Linear vs Binary. Search for the SAME accounts by their unique account number
	OperationSummary sortNumberSummary;
	sort.SortArrayByAccountNumber(CompareAccountsNumber, sortNumberSummary);
	cout << "Internal array sorted by account number (Quick Sort): " << sortNumberSummary.comparisons << " comparisons, "
	     << sortNumberSummary.timeSpentMs << " ms" << endl << endl;

	string targetNames[4] = { "Early (index 10)", "Middle (index 2500)", "Late (index 4990)", "Not existing" };
	string targetNumbers[4] = {
		accounts[10]->GetAccountNumber(),
		accounts[2500]->GetAccountNumber(),
		accounts[4990]->GetAccountNumber(),
		"9999.99.99999x"	// cannot exist (has a letter)
	};

	cout << left << setw(22) << "Target" << setw(16) << "Account no." << right << setw(12) << "Linear" << setw(12) << "Binary" << "  Same result?" << endl;
	cout << string(76, '-') << endl;
	for (int i = 0; i < 4; i++){
		SearchSummary linearSummary;
		TBankAccount* linearFound = FindAccountByNumber(accounts, ARRAY_SIZE, targetNumbers[i], linearSummary);

		TBankAccount key("", "", targetNumbers[i], EBankAccountType::Checking, 0);
		OperationSummary binarySummary;
		EBinarySearchStatus binaryStatus;
		TBankAccount* binaryFound = sort.BinarySearch(&key, CompareAccountsNumber, binarySummary, binaryStatus);
		ReportBinarySearchStatus(binaryStatus);

		cout << left << setw(22) << targetNames[i] << setw(16) << targetNumbers[i] << right << setw(12) << linearSummary.comparisons
		     << setw(12) << binarySummary.comparisons << "  " << (linearFound == binaryFound ? "yes" : "NO") << endl;
	}

	delete[] accounts;		// only the pointer array. BankList deletes the accounts
	return 0;
}
