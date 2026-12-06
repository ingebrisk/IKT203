#pragma once
#include <chrono>

// Performance metrics for one sort or search run (same idea as OperationSummary in Task 6).
struct TOperationSummary {
	long long comparisons = 0;
	long long swaps = 0;		// array: pointer swaps. list: node re-links
	double timeSpentMs = 0.0;

	void Reset() {
		comparisons = 0;
		swaps = 0;
		timeSpentMs = 0.0;
	}
};

// steady_clock gives sub-millisecond resolution, so fast sorts do not show up as "0 ms".
class TStopwatch {
private:
	std::chrono::steady_clock::time_point startTime;

public:
	TStopwatch() {
		startTime = std::chrono::steady_clock::now();
	}

	double GetElapsedMs() const {
		return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - startTime).count();
	}
};
