#pragma once
#include <string>
#include <cstdlib>
#include <chrono>
#include "bankAccount.h"
#include "singleLinkedList.h"
using namespace std;


//// PART 1 - The Sorting Toolkit ////

// Returns < 0 if a comes before b, 0 if equal, > 0 if a comes after b.
typedef int (*FCompareAccounts)(TBankAccount* a, TBankAccount* b);

// Result of TSort::BinarySearch(). TSort only reports what happened.
// The UI (main.cpp) decides what to print. This keeps console output out of the sorting engine.
enum class EBinarySearchStatus {
	Found,			// the key was found
	NotFound,		// the search ran, but the key is not in the array
	NotSorted,		// refused: no SortArrayBy...() method has been called yet
	WrongCriteria	// refused: the callback is not the one the array was sorted with
};

struct OperationSummary {
	long long comparisons = 0;
	long long swaps = 0;		// array: pointer swaps. list: node re-links
	double timeSpentMs = 0.0;
};

// steady_clock gives sub-millisecond resolution, clock() is only 1 ms on Windows, which would make Quick Sort / Merge Sort show up as "0 ms".
typedef chrono::steady_clock TTimer;

double ElapsedMs(TTimer::time_point aStart){
	return chrono::duration<double, milli>(TTimer::now() - aStart).count();
}


class TSort{
private:
	TLinkedList* listPtr;		// original list (not owned)
	TBankAccount** arrayPtr;	// original array (not owned)
	int arraySize;

	// Internal state for Part 5 (owned by TSort)
	TBankAccount** sortedArray;
	bool isArraySorted;
	FCompareAccounts sortedWith;	// which callback the internal array is sorted by

	// New array of pointers to the ORIGINAL accounts (no account is copied).
	TBankAccount** CopyArray(){
		TBankAccount** copy = new TBankAccount*[arraySize];
		for (int i = 0; i < arraySize; i++){
			copy[i] = arrayPtr[i];
		}
		return copy;
	}

	// New node chain with pointers to the ORIGINAL accounts. The original list is untouched.
	TBankNode* CopyListNodes(){
		TLinkedList temp(false);
		TBankNode* node = listPtr->GetHead();
		while (node != nullptr){
			temp.Append(node->GetAccount());
			node = node->GetNext();
		}
		return temp.ReleaseNodes();	// temp is now empty, so its destructor frees nothing
	}

	void Swap(TBankAccount** anArray, int a, int b, OperationSummary& aSummary){
		TBankAccount* temp = anArray[a];
		anArray[a] = anArray[b];
		anArray[b] = temp;
		aSummary.swaps++;
	}

	// Quick Sort helpers //

	// Lomuto partition. The middle element is used as pivot (moved to the end first), so already sorted input does not trigger the O(n^2) worst case.
	int Partition(TBankAccount** anArray, int aLow, int aHigh, FCompareAccounts aCompare, OperationSummary& aSummary){
		int middle = aLow + (aHigh - aLow) / 2;
		Swap(anArray, middle, aHigh, aSummary);
		TBankAccount* pivot = anArray[aHigh];

		int i = aLow - 1;	// last index of the "smaller than pivot" area
		for (int j = aLow; j < aHigh; j++){
			aSummary.comparisons++;
			if (aCompare(anArray[j], pivot) < 0){
				i++;
				if (i != j){
					Swap(anArray, i, j, aSummary);
				}
			}
		}
		Swap(anArray, i + 1, aHigh, aSummary);	// pivot to its final place
		return i + 1;
	}

	void QuickSortRecursive(TBankAccount** anArray, int aLow, int aHigh, FCompareAccounts aCompare, OperationSummary& aSummary){
		if (aLow < aHigh){
			int pivotIndex = Partition(anArray, aLow, aHigh, aCompare, aSummary);
			QuickSortRecursive(anArray, aLow, pivotIndex - 1, aCompare, aSummary);
			QuickSortRecursive(anArray, pivotIndex + 1, aHigh, aCompare, aSummary);
		}
	}

	// Merge Sort helpers //

	// Fast and slow pointer. Fast moves 2 steps, slow moves 1. When fast reaches the end, slow is in the middle. Cuts the chain in two and returns the head of the second half.
	TBankNode* SplitList(TBankNode* aHead){
		TBankNode* slow = aHead;
		TBankNode* fast = aHead->GetNext();
		while (fast != nullptr && fast->GetNext() != nullptr){
			slow = slow->GetNext();
			fast = fast->GetNext()->GetNext();
		}
		TBankNode* secondHalf = slow->GetNext();
		slow->SetNext(nullptr);
		return secondHalf;
	}

	// Merges two sorted chains by re-linking nodes (no new nodes). Iterative, so a long list does not cause a deep recursion. "<= 0" keeps it stable.
	TBankNode* MergeLists(TBankNode* aLeft, TBankNode* aRight, FCompareAccounts aCompare, OperationSummary& aSummary){
		TBankNode* head = nullptr;
		TBankNode* tail = nullptr;

		while (aLeft != nullptr && aRight != nullptr){
			TBankNode* next;
			aSummary.comparisons++;
			if (aCompare(aLeft->GetAccount(), aRight->GetAccount()) <= 0){
				next = aLeft;
				aLeft = aLeft->GetNext();
			} else {
				next = aRight;
				aRight = aRight->GetNext();
			}
			if (head == nullptr){
				head = next;
			} else {
				tail->SetNext(next);
			}
			tail = next;
			aSummary.swaps++;	// one node re-linked
		}
		// Whatever is left is already sorted. Attach it in one step.
		TBankNode* rest = (aLeft != nullptr) ? aLeft : aRight;
		if (head == nullptr){
			return rest;
		}
		tail->SetNext(rest);
		return head;
	}

	TBankNode* MergeSortRecursive(TBankNode* aHead, FCompareAccounts aCompare, OperationSummary& aSummary){
		if (aHead == nullptr || aHead->GetNext() == nullptr){
			return aHead;	// 0 or 1 node is already sorted
		}
		TBankNode* secondHalf = SplitList(aHead);
		TBankNode* left = MergeSortRecursive(aHead, aCompare, aSummary);
		TBankNode* right = MergeSortRecursive(secondHalf, aCompare, aSummary);
		return MergeLists(left, right, aCompare, aSummary);
	}

	// Binary Search helper //

	TBankAccount* BinarySearchRecursive(TBankAccount* aKey, int aLow, int aHigh, FCompareAccounts aCompare, OperationSummary& aSummary){
		if (aLow > aHigh){
			return nullptr;	// not found
		}
		int middle = aLow + (aHigh - aLow) / 2;
		aSummary.comparisons++;
		int result = aCompare(aKey, sortedArray[middle]);
		if (result == 0){
			return sortedArray[middle];
		} else if (result < 0){
			return BinarySearchRecursive(aKey, aLow, middle - 1, aCompare, aSummary);
		} else {
			return BinarySearchRecursive(aKey, middle + 1, aHigh, aCompare, aSummary);
		}
	}

	// Sorts a copy with Quick Sort and stores it as the internal sorted array.
	void StoreSortedArray(FCompareAccounts aCompare, OperationSummary& aSummary){
		TBankAccount** newSorted = QuickSort(aCompare, aSummary);
		delete[] sortedArray;	// only the pointer array, never the accounts
		sortedArray = newSorted;
		sortedWith = aCompare;
		isArraySorted = true;
	}

public:
	TSort(TLinkedList* aList, TBankAccount** anArray, int aSize){
		listPtr = aList;
		arrayPtr = anArray;
		arraySize = aSize;
		sortedArray = nullptr;
		isArraySorted = false;
		sortedWith = nullptr;
	}

	~TSort(){
		delete[] sortedArray;
	}

	// TSort owns sortedArray, so copying would cause a double delete.
	TSort(const TSort&) = delete;
	TSort& operator=(const TSort&) = delete;

	// All sort methods below return a NEW array/list that the caller must delete (delete[] for arrays, delete for lists). The lists are created with ownsData = false, so deleting them never deletes the original accounts.


	//// PART 2 - The Simple Sorts O(n^2) ////

	/* SELECTION SORT (array)
	 * Finds the smallest element in the unsorted part and swaps it to the front.
	 * Time:  Best O(n^2), Average O(n^2), Worst O(n^2)
	 *        Always n(n-1)/2 comparisons, even if the data is already sorted.
	 *        At most n-1 swaps, which is the strength of this algorithm.
	 * Space: O(1) extra for the algorithm (in-place). O(n) for the returned copy.
	 */
	TBankAccount** SelectionSortArray(FCompareAccounts aCompare, OperationSummary& aSummary){
		TTimer::time_point start = TTimer::now();
		TBankAccount** sorted = CopyArray();
		for (int i = 0; i < arraySize - 1; i++){
			int minIndex = i;
			for (int h = i + 1; h < arraySize; h++){
				aSummary.comparisons++;
				if (aCompare(sorted[h], sorted[minIndex]) < 0){
					minIndex = h;
				}
			}
			if (minIndex != i){
				Swap(sorted, i, minIndex, aSummary);
			}
		}
		aSummary.timeSpentMs = ElapsedMs(start);
		return sorted;
	}

	/* SELECTION SORT (linked list)
	 * Same idea, but no indexes. Walk the unsorted chain to find the smallest node while remembering the node BEFORE it, unlink it, and link it to the tail of the sorted chain.
	 * Only pointers are changed, no node or account is copied during the sort.
	 * Time:  Best O(n^2), Average O(n^2), Worst O(n^2)  (n(n-1)/2 comparisons)
	 * Space: O(1) extra for the algorithm. O(n) for the new list nodes that are returned.
	 */
	TLinkedList* SelectionSortList(FCompareAccounts aCompare, OperationSummary& aSummary){
		TTimer::time_point start = TTimer::now();
		TBankNode* unsorted = CopyListNodes();
		TBankNode* sortedHead = nullptr;
		TBankNode* sortedTail = nullptr;

		while (unsorted != nullptr){
			TBankNode* minNode = unsorted;
			TBankNode* beforeMin = nullptr;		// nullptr means minNode is the head
			TBankNode* previous = unsorted;
			TBankNode* iter = unsorted->GetNext();

			while (iter != nullptr){
				aSummary.comparisons++;
				if (aCompare(iter->GetAccount(), minNode->GetAccount()) < 0){
					minNode = iter;
					beforeMin = previous;
				}
				previous = iter;
				iter = iter->GetNext();
			}

			// Unlink minNode from the unsorted chain
			if (beforeMin == nullptr){
				unsorted = minNode->GetNext();
			} else {
				beforeMin->SetNext(minNode->GetNext());
			}
			minNode->SetNext(nullptr);

			// Link it to the end of the sorted chain
			if (sortedHead == nullptr){
				sortedHead = minNode;
			} else {
				sortedTail->SetNext(minNode);
			}
			sortedTail = minNode;
			aSummary.swaps++;	// one node moved
		}

		TLinkedList* sortedList = new TLinkedList(false);
		sortedList->AdoptNodes(sortedHead);
		aSummary.timeSpentMs = ElapsedMs(start);
		return sortedList;
	}

	/* BUBBLE SORT (array)
	 * Repeatedly swaps neighbours that are in the wrong order. The largest element "bubbles" to the end in every pass. Stops early if a pass makes no swaps.
	 * Time:  Best O(n) (already sorted, one pass), Average O(n^2), Worst O(n^2) (reversed)
	 *        Up to n(n-1)/2 swaps, which makes it the slowest of the simple sorts in practice.
	 * Space: O(1) extra for the algorithm (in-place). O(n) for the returned copy.
	 */
	TBankAccount** BubbleSortArray(FCompareAccounts aCompare, OperationSummary& aSummary){
		TTimer::time_point start = TTimer::now();
		TBankAccount** sorted = CopyArray();
		for (int i = 0; i < arraySize - 1; i++){
			bool swapped = false;
			for (int j = 0; j < arraySize - i - 1; j++){
				aSummary.comparisons++;
				if (aCompare(sorted[j], sorted[j + 1]) > 0){
					Swap(sorted, j, j + 1, aSummary);
					swapped = true;
				}
			}
			if (!swapped){
				break;
			}
		}
		aSummary.timeSpentMs = ElapsedMs(start);
		return sorted;
	}


	//// PART 3 - The Advanced Sorts O(n log n) ////

	/* QUICK SORT (array)
	 * Picks a pivot, partitions so smaller elements are left and the rest right, then sorts both sides recursively.
	 * Time:  Best O(n log n), Average O(n log n),
	 *        Worst O(n^2) (pivot is always the smallest/largest; unlikely with a middle pivot)
	 * Space: O(log n) average for the recursion stack, O(n) worst case.
	 *        O(n) for the returned copy. Not stable.
	 */
	TBankAccount** QuickSort(FCompareAccounts aCompare, OperationSummary& aSummary){
		TTimer::time_point start = TTimer::now();
		TBankAccount** sorted = CopyArray();
		QuickSortRecursive(sorted, 0, arraySize - 1, aCompare, aSummary);
		aSummary.timeSpentMs = ElapsedMs(start);
		return sorted;
	}

	/* MERGE SORT (linked list)
	 * Splits the list in half (fast/slow pointer), sorts both halves recursively and merges them by re-linking nodes.
	 * Time:  Best O(n log n), Average O(n log n), Worst O(n log n) (always splits in half)
	 * Space: O(log n) for the recursion stack. On a list the merge needs no extra buffer
	 *        (an array version needs O(n)). O(n) for the returned list nodes. Stable.
	 */
	TLinkedList* MergeSort(FCompareAccounts aCompare, OperationSummary& aSummary){
		TTimer::time_point start = TTimer::now();
		TBankNode* head = CopyListNodes();
		head = MergeSortRecursive(head, aCompare, aSummary);
		TLinkedList* sortedList = new TLinkedList(false);
		sortedList->AdoptNodes(head);
		aSummary.timeSpentMs = ElapsedMs(start);
		return sortedList;
	}


	//// PART 5 - Integrated Binary Search ////

	// These sort into the INTERNAL array (owned by TSort) using Quick Sort.
	void SortArrayByLastName(FCompareAccounts aCompare, OperationSummary& aSummary){
		StoreSortedArray(aCompare, aSummary);
	}

	void SortArrayByBalance(FCompareAccounts aCompare, OperationSummary& aSummary){
		StoreSortedArray(aCompare, aSummary);
	}

	void SortArrayByAccountNumber(FCompareAccounts aCompare, OperationSummary& aSummary){
		StoreSortedArray(aCompare, aSummary);
	}

	bool IsArraySorted() const {
		return isArraySorted;
	}

	TBankAccount** GetSortedArray() const {
		return sortedArray;
	}

	/* BINARY SEARCH (on the internal sorted array)
	 * Compares the key with the middle element and throws away the half that cannot contain it.
	 * Time:  Best O(1) (found in the middle), Average O(log n), Worst O(log n)
	 * Space: O(log n) for the recursion stack (an iterative version would be O(1)).
	 * aKey is an account that holds the value we look for (e.g. only the account number).
	 * The callback must be the same one the array was sorted with, otherwise the "throw away half" logic is wrong.
	 */
	// aStatus tells the caller why nullptr was returned.
	// The class prints nothing: the caller handles the message.
	TBankAccount* BinarySearch(TBankAccount* aKey, FCompareAccounts aCompare, OperationSummary& aSummary, EBinarySearchStatus& aStatus){
		if (!isArraySorted || sortedArray == nullptr){
			aStatus = EBinarySearchStatus::NotSorted;
			return nullptr;
		}
		if (aCompare != sortedWith){
			aStatus = EBinarySearchStatus::WrongCriteria;
			return nullptr;
		}
		TTimer::time_point start = TTimer::now();
		TBankAccount* found = BinarySearchRecursive(aKey, 0, arraySize - 1, aCompare, aSummary);
		aSummary.timeSpentMs = ElapsedMs(start);
		aStatus = (found != nullptr) ? EBinarySearchStatus::Found : EBinarySearchStatus::NotFound;
		return found;
	}
};
