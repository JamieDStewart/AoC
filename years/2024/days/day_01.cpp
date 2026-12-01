//\==============================================================================
// Advent of code 2024 Day 1
// Question: https://adventofcode.com/2024/day/1
// Gist:  Historian Hysteria - map column A to column B
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <vector>

namespace
{
	/**
	* For part 1 we need to read in data as two vectors
	*/
	struct Input
	{
		std::vector<int64_t> column_1;
		std::vector<int64_t> column_2;
	};

	Input parse( std::string_view text )
	{
		Input input_data = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			std::vector<int64_t> values;
			for ( const std::string_view value : aoc::split( line, ' ' ) )
			{
				if ( !value.empty() )
				{
					values.push_back( aoc::to_number<int64_t>( value ) );
				}
			}
			input_data.column_1.push_back( values[0] );
			input_data.column_2.push_back( values[1] );
		}
		return input_data;
	}

	/**
	 * @brief function to solve part 1 of the problem for day 1.
	 *
	 */
	uint64_t part_1( const Input& input_data )
	{
		Input input = input_data;
		//sort the two input columns then calculate the difference between each pair
		std::sort( input.column_1.begin(), input.column_1.end() );
		std::sort( input.column_2.begin(), input.column_2.end() );

		int64_t total_distance{};
		for ( size_t i = 0; i < input.column_1.size(); ++i )
		{
			total_distance += std::abs( input.column_1[i] - input.column_2[i] );
		}
		return total_distance;
	}

	/**
	 * @brief Function to solve part 2 of the question
	 *
	 */
	uint64_t part_2( const Input& input )
	{
		//for part 2 use a map to track frequency of values in second column
		std::map<int64_t, int64_t> value_frequency;
		for ( auto val : input.column_2 )
		{
			value_frequency[val]++;
		}
		//frequencies calculated now work out similarity score
		int64_t similarity_score{};
		for ( auto val : input.column_1 )
		{
			similarity_score += val * value_frequency[val];
		}
		return similarity_score;
	}
}

AOC_DAY( 2024, 1, "Historian Hysteria", parse, part_1, part_2 )
