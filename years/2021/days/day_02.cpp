//\==============================================================================
// Advent of code 2021 Day 2
// Question: https://adventofcode.com/2021/day/2
// Gist:  Dive!
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace
{
	using Commands = std::vector<std::pair<std::string, int32_t>>;

	Commands parse( std::string_view text )
	{
		Commands commands;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto parts = aoc::split( line, ' ' );
			commands.emplace_back( parts[0], aoc::to_number<int32_t>( parts[1] ) );
		}
		return commands;
	}

	aoc::Unsolved part_1( const Commands& commands )
	{
		( void )commands;
		return aoc::unsolved;
	}

	int32_t part_2( const Commands& commands )
	{
		int32_t lateral = 0;
		int32_t aim = 0;
		int32_t depth = 0;

		for ( const auto& [direction, val] : commands )
		{
			if ( direction == "forward" )
			{
				lateral += val;
				depth += aim * val;
			}
			else if ( direction == "down" )
			{
				aim += val;
			}
			else
			{
				aim -= val;
			}
		}
		return lateral * depth;
	}
}

AOC_DAY( 2021, 2, "Dive!", parse, part_1, part_2 )
