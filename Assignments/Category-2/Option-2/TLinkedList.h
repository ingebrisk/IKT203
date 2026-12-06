#pragma once
#include <type_traits>
#include "FCompare.h"
#include "TOperationSummary.h"

// Node in a singly linked list. Holds a raw pointer to the data, never a copy.
template <typename T>
class TListNode {
private:
	T data;
	TListNode<T>* next;

public:
	TListNode(T aData) {
		data = aData;
		next = nullptr;
	}

	T GetData() const { return data; }
	TListNode<T>* GetNext() const { return next; }
	void SetNext(TListNode<T>* aNext) { next = aNext; }
};

/*
 * Singly linked list of raw pointers (e.g. TLinkedList<TEmployee*>).
 * A singly linked list is enough here: Merge Sort only walks forward (fast/slow split and merge), and a tail pointer keeps Append at O(1).
 * Ownership: if ownsData is true, the destructor deletes the objects the nodes point to.
 * If false, only the nodes are deleted (the list only borrows the objects).
 */
template <typename T>
class TLinkedList {
	static_assert(std::is_pointer_v<T>, "TLinkedList stores raw pointers only, e.g. TLinkedList<TEmployee*>");

private:
	TListNode<T>* head;
	TListNode<T>* tail;
	int count;
	bool ownsData;

	// Fast and slow pointer. fast moves 2 steps, slow moves 1. When fast reaches the end, slow is in the middle.
	// Cuts the chain in two and returns the head of the second half.
    // Merge Sort helpers adapted from Submission 6 (sort.h): made generic with templates + FCompare<T>
	// Time: O(n), Space: O(1)
	TListNode<T>* SplitList(TListNode<T>* aHead) {
		TListNode<T>* slow = aHead;
		TListNode<T>* fast = aHead->GetNext();
		while (fast != nullptr && fast->GetNext() != nullptr) {
			slow = slow->GetNext();
			fast = fast->GetNext()->GetNext();
		}
		TListNode<T>* secondHalf = slow->GetNext();
		slow->SetNext(nullptr);
		return secondHalf;
	}

	// Merges two sorted chains by re-linking the existing nodes (no new nodes are created).
	// Iterative, so a long list does not cause deep recursion. "<= 0" takes from the left first, which keeps the sort stable.
	// Time: O(n + m), Space: O(1)
	TListNode<T>* MergeLists(TListNode<T>* aLeft, TListNode<T>* aRight, FCompare<T> aCompare, TOperationSummary& aSummary) {
		TListNode<T>* mergedHead = nullptr;
		TListNode<T>* mergedTail = nullptr;

		while (aLeft != nullptr && aRight != nullptr) {
			TListNode<T>* nextNode;
			aSummary.comparisons++;
			if (aCompare(aLeft->GetData(), aRight->GetData()) <= 0) {
				nextNode = aLeft;
				aLeft = aLeft->GetNext();
			} else {
				nextNode = aRight;
				aRight = aRight->GetNext();
			}
			if (mergedHead == nullptr) {
				mergedHead = nextNode;
			} else {
				mergedTail->SetNext(nextNode);
			}
			mergedTail = nextNode;
			aSummary.swaps++;	// one node re-linked
		}

		// Whatever is left is already sorted, attach it in one step.
		TListNode<T>* rest = (aLeft != nullptr) ? aLeft : aRight;
		if (mergedHead == nullptr) {
			return rest;
		}
		mergedTail->SetNext(rest);
		return mergedHead;
	}

	// Time: O(n log n), Space: O(log n) for the recursion stack
	TListNode<T>* MergeSortRecursive(TListNode<T>* aHead, FCompare<T> aCompare, TOperationSummary& aSummary) {
		if (aHead == nullptr || aHead->GetNext() == nullptr) {
			return aHead;	// base case: 0 or 1 node is already sorted
		}
		TListNode<T>* secondHalf = SplitList(aHead);
		TListNode<T>* left = MergeSortRecursive(aHead, aCompare, aSummary);
		TListNode<T>* right = MergeSortRecursive(secondHalf, aCompare, aSummary);
		return MergeLists(left, right, aCompare, aSummary);
	}

public:
	TLinkedList(bool aOwnsData) {
		head = nullptr;
		tail = nullptr;
		count = 0;
		ownsData = aOwnsData;
	}

	// Time: O(n), Space: O(1)
	~TLinkedList() {
		TListNode<T>* current = head;
		while (current != nullptr) {
			TListNode<T>* nextNode = current->GetNext();	// save next before deleting the node
			if (ownsData) {
				delete current->GetData();	// delete the object first...
			}
			delete current;					// ...then the node
			current = nextNode;
		}
		head = nullptr;
		tail = nullptr;
	}

	// The list may own its data, so copying it would cause a double delete.
	TLinkedList(const TLinkedList&) = delete;
	TLinkedList& operator=(const TLinkedList&) = delete;

	// Time: O(1), Space: O(1)
	void Append(T aData) {
		TListNode<T>* newNode = new TListNode<T>(aData);
		if (head == nullptr) {
			head = newNode;
		} else {
			tail->SetNext(newNode);
		}
		tail = newNode;
		count++;
	}

	int GetCount() const { return count; }
	bool IsEmpty() const { return count == 0; }
	bool OwnsData() const { return ownsData; }
	const TListNode<T>* GetFirst() const { return head; }

	// Adapted from Submission 6 (sort.h): Sorts the list in place instead of returning a sorted copy
    /* MERGE SORT (linked list)
	 * Split the list in two halves (fast/slow pointers), sort each half recursively, merge the sorted halves.
	 * Only the "next" pointers are changed. No node and no object is copied.
	 * Time:  Best O(n log n), Average O(n log n), Worst O(n log n)
	 * Space: O(log n) for the recursion stack. No extra array is needed (unlike Merge Sort on an array, O(n)).
	 * Stable: equal elements keep their original order.
	 */
	void MergeSort(FCompare<T> aCompare, TOperationSummary& aSummary) {
		TStopwatch stopwatch;
		head = MergeSortRecursive(head, aCompare, aSummary);

		// The old tail is now somewhere in the middle, find the new one.
		tail = head;
		while (tail != nullptr && tail->GetNext() != nullptr) {
			tail = tail->GetNext();
		}
		aSummary.timeSpentMs = stopwatch.GetElapsedMs();
	}

	// Creates a NEW array of pointers in list order. The caller owns the array (delete[]), but NOT the objects in it. They are still owned by whoever owns this list.
	// Time: O(n), Space: O(n)
	T* ToArray() const {
		T* result = new T[count];
		int index = 0;
		for (TListNode<T>* node = head; node != nullptr; node = node->GetNext()) {
			result[index++] = node->GetData();
		}
		return result;
	}
};
