//\==============================================================================
// Advent of code 2023 Day 22
// Question: https://adventofcode.com/2023/day/22
// Gist:  Disintegrating Bricks -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	using Input = std::vector<std::string>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.emplace_back( line );
		}
		return input;
	}

	aoc::Unsolved part_1( const Input& input )
	{
		( void )input;
		return aoc::unsolved;
	}

	aoc::Unsolved part_2( const Input& input )
	{
		( void )input;
		return aoc::unsolved;
	}
}

AOC_DAY( 2023, 22, "Disintegrating Bricks", parse, part_1, part_2 )
