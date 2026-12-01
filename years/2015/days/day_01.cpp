//\==============================================================================
// Advent of code 2015 Day 1
// Question: https://adventofcode.com/2015/day/1
// Gist:  Not Quite Lisp - bracket up, bracket down
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <string>

namespace
{
	std::string parse( std::string_view text )
	{
		std::string input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.append( line );
		}
		return input;
	}

	int64_t part_1( const std::string& input )
	{
		//Just use stl count to count the characters in the string and sub the ')' down from the '(' up
		return std::ranges::count( input, '(' ) - std::ranges::count( input, ')' );
	}

	int64_t part_2( const std::string& input )
	{
		//Find the position of the character in the string that causes him to enter the basement
		int64_t floor_number{};
		for ( size_t i = 0; i < input.size(); ++i )
		{
			floor_number += ( input[i] == '(' );
			floor_number -= ( input[i] == ')' );
			if ( floor_number < 0 )
			{
				return static_cast<int64_t>( i + 1 );
			}
		}
		return -1;
	}
}

AOC_DAY( 2015, 1, "Not Quite Lisp", parse, part_1, part_2 )
