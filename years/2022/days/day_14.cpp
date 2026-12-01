//\==============================================================================
// Advent of code 2022 Day 14
// Question: https://adventofcode.com/2022/day/14
// Gist:  Regolith Reservoir - Sand piles up on grain at a time, likes to move down, then down left, else down right
// Input data: a map of a cave with x,y coordinates then end or next x,y coordinate
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include "vec2.h"

#include <algorithm>
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace
{
	void reformat_input_line( std::string& line )
	{
		//replace all commas with spaces
		std::replace( line.begin(), line.end(), ',', ' ' );
		//replace any '->' symbols with blank space
		size_t start_pos = 0;
		while ( ( start_pos = line.find( "->", start_pos ) ) != std::string::npos )
		{
			line.replace( start_pos, 2, " " );
			++start_pos;
		}
	}

	struct line_v2
	{
		vec2 start;
		vec2 end;
	};

	std::vector< line_v2 > parse( std::string_view text )
	{
		std::vector< line_v2 > lines;
		for ( const std::string_view line_view : aoc::lines( text ) )
		{
			std::string line( line_view );
			//A line consists of a pair of comma separated numbers followed by a ' -> ' then the end point of the line
			//There may be multiple -> before the end of the line (lines can snake around)
			reformat_input_line( line );
			//read integer values from line into vector of vec2
			std::vector<vec2> input_vec2;
			std::stringstream ss( line );
			int32_t x{};
			int32_t y{};
			while ( !ss.eof() )
			{
				ss >> x >> y;
				input_vec2.push_back( { x,y } );
			}
			//convert the vec2 positions into lines (start, end)
			for ( auto iter = input_vec2.begin(); iter < input_vec2.end() - 1; ++iter )
			{
				line_v2 l{ ( *iter ), ( *( iter + 1 ) ) };
				lines.push_back( l );
			}
		}
		return lines;
	}

	aoc::Unsolved part_1( const std::vector< line_v2 >& input )
	{
		( void )input;
		return aoc::unsolved;
	}

	aoc::Unsolved part_2( const std::vector< line_v2 >& input )
	{
		( void )input;
		return aoc::unsolved;
	}
}

AOC_DAY( 2022, 14, "Regolith Reservoir", parse, part_1, part_2 )
