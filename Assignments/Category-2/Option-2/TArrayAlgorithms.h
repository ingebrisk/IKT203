#pragma once
#include "FCompare.h"
#include "TOperationSummary.h"

// Result of a range search. All matches are at [first, last]. Both are -1 when nothing was found.
struct TSearchRange {
	int first = -1;
	int last = -1;

	bool IsFound() const { return first != -1; }
	int GetCount() const { return IsFound() ? last - first + 1 : 0; }
};

/*
 * Sorting and searching algorithms for arrays of raw pointers (e.g. TEmployee**).
 * The algorithms only move pointers around, they never copy or delete the objects.
 * Every algorithm takes an FCompare<T> callback, so the same code can sort/search on any key.
 * Public methods call private recursive helpers (public/private recursion pattern).
 */
template <typename T>
class TArrayAlgorithms {
private:
    // Quick Sort helpers adapted from Submission 6 (sort.h): made generic with templates + FCompare<T>
	static void Swap(T* aArray, int a, int b, TOperationSummary& aSummary) {
		T temp = aArray[a];
		aArray[a] = aArray[b];
		aArray[b] = temp;
		aSummary.swaps++;
	}

	// Lomuto partition. The middle element is used as pivot (moved to the end first),
	// so input that is already sorted does not trigger the O(n^2) worst case.
	// Time: O(n), Space: O(1)
	static int Partition(T* aArray, int aLow, int aHigh, FCompare<T> aCompare, TOperationSummary& aSummary) {
		int middle = aLow + (aHigh - aLow) / 2;
		Swap(aArray, middle, aHigh, aSummary);
		T pivot = aArray[aHigh];

		int i = aLow - 1;	// last index of the "smaller than pivot" area
		for (int j = aLow; j < aHigh; j++) {
			aSummary.comparisons++;
			if (aCompare(aArray[j], pivot) < 0) {
				i++;
				if (i != j) {
					Swap(aArray, i, j, aSummary);
				}
			}
		}
		Swap(aArray, i + 1, aHigh, aSummary);	// pivot to its final place
		return i + 1;
	}

	// Recurses into the SMALLER partition and loops on the larger one.
	// This keeps the recursion depth at O(log n) even in a bad case.
	static void QuickSortRecursive(T* aArray, int aLow, int aHigh, FCompare<T> aCompare, TOperationSummary& aSummary) {
		while (aLow < aHigh) {
			int pivotIndex = Partition(aArray, aLow, aHigh, aCompare, aSummary);
			if (pivotIndex - aLow < aHigh - pivotIndex) {
				QuickSortRecursive(aArray, aLow, pivotIndex - 1, aCompare, aSummary);
				aLow = pivotIndex + 1;
			} else {
				QuickSortRecursive(aArray, pivotIndex + 1, aHigh, aCompare, aSummary);
				aHigh = pivotIndex - 1;
			}
		}
	}

	// Finds the FIRST (leftmost) index where aCompare(element, key) == 0, or -1.
	// When a match is found we remember it and keep searching to the left.
    // Adapted from Submission 6 (sort.h) BinarySearchRecursive: made generic, and finds the first match (duplicate names)
	// Time: O(log n), Space: O(log n) recursion
	static int FindFirstRecursive(T* aArray, int aLow, int aHigh, const T aKey, FCompare<T> aCompare, int aFoundIndex, TOperationSummary& aSummary) {
		if (aLow > aHigh) {
			return aFoundIndex;	// base case. Search space is empty
		}
		int middle = aLow + (aHigh - aLow) / 2;
		aSummary.comparisons++;
		int result = aCompare(aArray[middle], aKey);
		if (result == 0) {
			return FindFirstRecursive(aArray, aLow, middle - 1, aKey, aCompare, middle, aSummary);
		} else if (result < 0) {
			return FindFirstRecursive(aArray, middle + 1, aHigh, aKey, aCompare, aFoundIndex, aSummary);
		}
		return FindFirstRecursive(aArray, aLow, middle - 1, aKey, aCompare, aFoundIndex, aSummary);
	}

	// Mirror of FindFirstRecursive: finds the LAST (rightmost) matching index, or -1.
	// Time: O(log n), Space: O(log n) recursion
	static int FindLastRecursive(T* aArray, int aLow, int aHigh, const T aKey, FCompare<T> aCompare, int aFoundIndex, TOperationSummary& aSummary) {
		if (aLow > aHigh) {
			return aFoundIndex;
		}
		int middle = aLow + (aHigh - aLow) / 2;
		aSummary.comparisons++;
		int result = aCompare(aArray[middle], aKey);
		if (result == 0) {
			return FindLastRecursive(aArray, middle + 1, aHigh, aKey, aCompare, middle, aSummary);
		} else if (result < 0) {
			return FindLastRecursive(aArray, middle + 1, aHigh, aKey, aCompare, aFoundIndex, aSummary);
		}
		return FindLastRecursive(aArray, aLow, middle - 1, aKey, aCompare, aFoundIndex, aSummary);
	}

public:
	// Only static algorithms, no state. The class is never instantiated.
	TArrayAlgorithms() = delete;

	/* QUICK SORT (array, in-place)
	 * Pick a pivot, partition the array so smaller elements are left of it and larger ones right of it, then sort both sides recursively (Divide and Conquer).
	 * Time:  Best O(n log n), Average O(n log n), Worst O(n^2) (very unbalanced partitions every time. The middle pivot makes this unlikely for sorted / reverse-sorted input).
	 * Space: O(log n) for the recursion stack (we always recurse into the smaller part). In-place, no extra array.
	 * Not stable, which does not matter here because the multi-key compare decides every tie.
	 */
	static void QuickSort(T* aArray, int aSize, FCompare<T> aCompare, TOperationSummary& aSummary) {
		TStopwatch stopwatch;
		if (aArray != nullptr && aSize > 1) {
			QuickSortRecursive(aArray, 0, aSize - 1, aCompare, aSummary);
		}
		aSummary.timeSpentMs = stopwatch.GetElapsedMs();
	}

	/* BINARY SEARCH (array must be sorted with a compare that agrees with aCompare)
	 * Compare with the middle element and throw away the half that cannot contain the key.
	 * Returns the index of the FIRST match, or -1. Returning the first match means duplicate names (two people called "John Smith") are all reachable by walking forward from the result.
	 * Time:  Best O(log n) (we keep halving even after a hit to find the first one), Average O(log n), Worst O(log n)
	 * Space: O(log n) for the recursion stack
	 */
	static int BinarySearch(T* aArray, int aSize, const T aKey, FCompare<T> aCompare, TOperationSummary& aSummary) {
		TStopwatch stopwatch;
		int index = FindFirstRecursive(aArray, 0, aSize - 1, aKey, aCompare, -1, aSummary);
		aSummary.timeSpentMs = stopwatch.GetElapsedMs();
		return index;
	}

	/* BINARY RANGE SEARCH (extra search)
	 * Two binary searches. one for the first and one for the last match.
	 * Finds ALL elements that are "equal" according to aCompare, e.g. everybody in one department.
	 * Time:  O(log n) to find the range (+ O(k) if the caller prints the k matches)
	 * Space: O(log n) for the recursion stack
	 */
	static TSearchRange BinarySearchRange(T* aArray, int aSize, const T aKey, FCompare<T> aCompare, TOperationSummary& aSummary) {
		TStopwatch stopwatch;
		TSearchRange range;
		range.first = FindFirstRecursive(aArray, 0, aSize - 1, aKey, aCompare, -1, aSummary);
		if (range.first != -1) {
			range.last = FindLastRecursive(aArray, range.first, aSize - 1, aKey, aCompare, -1, aSummary);
		}
		aSummary.timeSpentMs = stopwatch.GetElapsedMs();
		return range;
	}

	/* LINEAR SEARCH (used only to compare against Binary Search)
	 * Time:  Best O(1), Average O(n), Worst O(n)
	 * Space: O(1)
	 */
	static int LinearSearch(T* aArray, int aSize, const T aKey, FCompare<T> aCompare, TOperationSummary& aSummary) {
		TStopwatch stopwatch;
		for (int i = 0; i < aSize; i++) {
			aSummary.comparisons++;
			if (aCompare(aArray[i], aKey) == 0) {
				aSummary.timeSpentMs = stopwatch.GetElapsedMs();
				return i;
			}
		}
		aSummary.timeSpentMs = stopwatch.GetElapsedMs();
		return -1;
	}

	// Verifies the sort result: true if no element comes after its right neighbour.
	// Time: O(n), Space: O(1)
	static bool IsSorted(T* aArray, int aSize, FCompare<T> aCompare) {
		for (int i = 1; i < aSize; i++) {
			if (aCompare(aArray[i - 1], aArray[i]) > 0) {
				return false;
			}
		}
		return true;
	}
};
