//\==============================================================================
// Advent of code 2015 Day 3
// Question: https://adventofcode.com/2015/day/3
// Gist:  Perfectly Spherical Houses in a Vacuum - How many houses get a present
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <set>
#include <string>
#include <utility>

namespace
{
	using Position = std::pair<int32_t, int32_t>;

	std::string parse( std::string_view text )
	{
		std::string input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.append( line );
		}
		return input;
	}

	Position move( Position& pos, const char dir )
	{
		if ( dir == '^' ) { ++pos.second; }
		if ( dir == 'v' ) { --pos.second; }
		if ( dir == '>' ) { ++pos.first; }
		if ( dir == '<' ) { --pos.first; }
		return pos;
	}

	uint64_t part_1( const std::string& input )
	{
		Position santa_pos{ 0, 0 };
		std::set<Position> visited_locations = { santa_pos };
		for ( const char c : input )
		{
			visited_locations.insert( move( santa_pos, c ) );
		}
		return visited_locations.size();
	}

	uint64_t part_2( const std::string& input )
	{
		Position santa_pos{ 0, 0 };
		Position robo_pos{ 0, 0 };
		std::set<Position> visited_locations = { robo_pos };
		size_t i = 0;
		for ( const char c : input )
		{
			visited_locations.insert( ( i % 2 == 0 ) ? move( santa_pos, c ) : move( robo_pos, c ) );
			++i;
		}
		return visited_locations.size();
	}
}

AOC_DAY( 2015, 3, "Spherical Houses", parse, part_1, part_2 )
