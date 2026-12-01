//\==============================================================================
// Advent of code 2021 Day 1
// Question: https://adventofcode.com/2021/day/1
// Gist:  Sonar Sweep
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <vector>

namespace
{
	std::vector<int32_t> parse( std::string_view text )
	{
		std::vector<int32_t> depths;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			depths.push_back( aoc::to_number<int32_t>( line ) );
		}
		return depths;
	}

	aoc::Unsolved part_1( const std::vector<int32_t>& depths )
	{
		( void )depths;
		return aoc::unsolved;
	}

	int32_t part_2( const std::vector<int32_t>& depths )
	{
		int32_t increased = 0;
		if ( depths.size() > 0 )
		{
			size_t a = 0; size_t b = 1;
			while ( b < depths.size() - 2 )
			{
				int32_t aSum = depths[a] + depths[a + 1] + depths[a + 2];
				int32_t bSum = depths[b] + depths[b + 1] + depths[b + 2];

				if ( bSum > aSum )
				{
					++increased;
				}
				++a; ++b;
			}
		}
		return increased;
	}
}

AOC_DAY( 2021, 1, "Sonar Sweep", parse, part_1, part_2 )
