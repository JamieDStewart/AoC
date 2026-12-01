//\==============================================================================
// Advent of code 2022 Day 4
// Question: https://adventofcode.com/2022/day/4
// Gist:  Camp Cleanup - Elves need to clean up, they have been assigned overlapping sections to clean
//		  Part 1 - Find areas that completely overlap
//		  Part 2 - find areas that partially overlap
// Input data: assigned cleaning areas "x-y,x-y"
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <vector>

namespace
{
	struct cleaning_area
	{
		int32_t start;
		int32_t end;
		int32_t range;
	};

	bool compare_by_start( const cleaning_area& a, const cleaning_area& b )
	{
		//if the cleaning ranges start on the same area sort based off the one that covers the largest range
		if ( a.start == b.start )
		{
			return a.range > b.range;
		}
		return a.start < b.start;
	}

	std::vector<std::vector<cleaning_area>> parse( std::string_view text )
	{
		std::vector<std::vector<cleaning_area>> assignments;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			std::vector<cleaning_area> cleaning_areas{};
			//split the input string on the ',' character
			for ( const std::string_view temp_string : aoc::split( line, ',' ) )
			{
				//string is now in format xx-xx where x are numbers
				const std::size_t dash_pos = temp_string.find( '-' );
				const int32_t start = aoc::to_number<int32_t>( temp_string.substr( 0, dash_pos ) );
				const int32_t end = aoc::to_number<int32_t>( temp_string.substr( dash_pos + 1 ) );
				cleaning_areas.push_back( { start, end, end - start } );
			}
			//sorting the vector will put the cleaning areas in for form of min -> max for starting values
			std::sort( cleaning_areas.begin(), cleaning_areas.end(), compare_by_start );
			assignments.push_back( cleaning_areas );
		}
		return assignments;
	}

	uint32_t part_1( const std::vector<std::vector<cleaning_area>>& input )
	{
		uint32_t number_of_completely_overlapped_areas{};
		for ( const auto& cleaning_areas : input )
		{
			//as sorted based on minimum we already know that cleaning_areas[0].start <= cleaning_areas[1].start for all areas
			//Basic box collision test if area 0 fully contains area 1
			if ( cleaning_areas[0].end >= cleaning_areas[1].end )
			{
				//fully overlapped
				number_of_completely_overlapped_areas++;
			}
		}
		//Part 1 - How many cleaning areas are overlapped
		return number_of_completely_overlapped_areas;
	}

	uint32_t part_2( const std::vector<std::vector<cleaning_area>>& input )
	{
		uint32_t partially_overlapped_areas{};
		for ( const auto& cleaning_areas : input )
		{
			//test for any overlap if area 1 starts before area 0 ends
			if ( cleaning_areas[1].start <= cleaning_areas[0].end )
			{
				partially_overlapped_areas++;
			}
		}
		//part 2 - partially overlapped areas
		return partially_overlapped_areas;
	}
}

AOC_DAY( 2022, 4, "Camp Cleanup", parse, part_1, part_2 )
