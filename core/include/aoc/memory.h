#pragma once

// Heap tracking for the runner. Global operator new / delete are replaced in
// memory.cpp, so every allocation in the process is counted.
// Stack use and static storage are not counted.

#include <cstddef>

namespace aoc::memory
{
	struct Stats
	{
		size_t live_bytes;
		size_t peak_bytes;
		size_t allocations;
	};

	Stats current();

	// Sets the peak back to the current live size, so the next peak read is
	// the high-water mark from this point on.
	void reset_peak();
}
