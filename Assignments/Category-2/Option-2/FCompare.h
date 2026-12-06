#pragma once
#include <string>
#include <cctype>

// Generic comparison callback (template type alias, as in Submission 1, Step 3).
// Returns < 0 if a comes before b, 0 if they are equal, > 0 if a comes after b.
// Used by Merge Sort, Quick Sort and Binary Search, so every algorithm can sort/search on any key.
// Generic version of FCompareAccounts from Submission 6
template <typename T>
using FCompare = int (*)(const T a, const T b);

// Case-insensitive, alphabetical comparison of two strings.
// Makes the sort order independent of capitalisation, so the user can type "smith" and still find "Smith".
// Time: O(min(n, m)), Space: O(1)
inline int CompareTextIgnoreCase(const std::string& aLeft, const std::string& aRight) {
	size_t length = aLeft.size() < aRight.size() ? aLeft.size() : aRight.size();
	for (size_t i = 0; i < length; i++) {
		int left = std::tolower(static_cast<unsigned char>(aLeft[i]));
		int right = std::tolower(static_cast<unsigned char>(aRight[i]));
		if (left != right) {
			return left - right;
		}
	}
	// One string is a prefix of the other: the shorter one comes first.
	if (aLeft.size() == aRight.size()) return 0;
	return aLeft.size() < aRight.size() ? -1 : 1;
}
