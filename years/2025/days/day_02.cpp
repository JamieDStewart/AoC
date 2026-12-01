//\==============================================================================
// Advent of code 2025 Day 2
// Question: https://adventofcode.com/2025/day/2
// Gist:  Gift Shop - Something something, duplicate items
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <utility>
#include <vector>

namespace
{
	using Ranges = std::vector<std::pair<int64_t, int64_t>>;

	// One line of comma-separated "first-last" ranges.
	Ranges parse( std::string_view text )
	{
		Ranges input_data;
		for ( const std::string_view range : aoc::split( aoc::trim( text ), ',' ) )
		{
			if ( !range.empty() )
			{
				const auto ends = aoc::split( range, '-' );
				input_data.emplace_back( aoc::to_number( ends[0] ), aoc::to_number( ends[1] ) );
			}
		}
		return input_data;
	}

	aoc::Unsolved part_1( const Ranges& )
	{
		return aoc::unsolved;
	}

	aoc::Unsolved part_2( const Ranges& )
	{
		return aoc::unsolved;
	}
}

AOC_DAY( 2025, 2, "Gift Shop", parse, part_1, part_2 )
