#include "aoc/day.h"

#include <algorithm>
#include <tuple>
#include <vector>

namespace
{
	struct Registry
	{
		std::vector<aoc::DayInfo> days;
		bool sorted = false;
	};

	// Function-local so it exists before any day file's static registrar runs.
	Registry& registry()
	{
		static Registry instance;
		return instance;
	}
}

void aoc::register_day( const DayInfo& info )
{
	Registry& reg = registry();
	reg.days.push_back( info );
	reg.sorted = false;
}

std::span<const aoc::DayInfo> aoc::registered_days()
{
	Registry& reg = registry();
	if ( !reg.sorted )
	{
		std::ranges::sort( reg.days, [] ( const DayInfo& a, const DayInfo& b ) { return std::tie( a.year, a.day ) < std::tie( b.year, b.day ); } );
		reg.sorted = true;
	}
	return reg.days;
}
