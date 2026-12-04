//\==============================================================================
// Advent of code 2025 Day 7
// Question: https://adventofcode.com/2025/day/7
// Gist:  Laboratories -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <ranges>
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
			auto splitter = line.find_first_not_of('.');
			 // don't keep rows that don't have a splitter or the start in them.
			if( splitter != std::string::npos)
			{
				input.emplace_back( line );
			}
		}
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		uint64_t total_splits = 0;
		//iterate through the map keeping a row of '|' if one of these hits a '^' populate either side of the '|' with a new '|' and turn the current one back to a '.'
		//evey second row of the input can be skipped as those rows are empty.
		const auto row_length = input[0].length();
		//get the starting point
		const auto start = input[0].find( 'S' );
		std::string tachyon_locations(row_length, '.');
		tachyon_locations[start] = '|';
		//ok row is configured for the start, starting from row 1.
		for( std::size_t i = 1; i < input.size(); i++)
		{
			const auto& current_row = input[i];
			//find the first and last '^' for the search window
			auto start_pos = current_row.find_first_of('^');
			auto end_pos = current_row.find_last_of('^');
			for( std::size_t p = start_pos; p <= end_pos; ++p )
			{
				if( current_row[p] != '^') {continue;}
				if( tachyon_locations[p] == '|' )
				{
					if( p > 0 ){ tachyon_locations[p-1] = '|'; }
					if( p+1 < row_length ){ tachyon_locations[p+1] = '|'; }
					tachyon_locations[p] = '.';
					total_splits++;
				}
			}
		}
		return total_splits;
	}

	uint64_t part_2( const Input& input )
	{
		//go through the grid in the reverse from the bottom up
		//count the number of times that a splitter is hit, getting to the top should be the column with the maximum number
		const auto row_length = input[0].length();
		//get the starting point
		std::vector<uint64_t> potential_splits( row_length, 1);
		
		for( const auto& current_row : input | std::views::reverse )
		{
			auto start_pos = current_row.find_first_not_of('.');
			auto end_pos = current_row.find_last_not_of('.');
			for( std::size_t p = start_pos; p <= end_pos; ++p )
			{
				if( current_row[p] != '^') {continue;}
				const auto left = ( p > 0 ) ? potential_splits[p-1] : 0;
				const auto right = (p+1 < row_length) ? potential_splits[p+1] : 0;
				potential_splits[p] = left + right;
			}
		}
		//get start position
		const auto start = input[0].find( 'S' );
		return potential_splits[start];
	}
}

AOC_DAY( 2025, 7, "Laboratories", parse, part_1, part_2 )
