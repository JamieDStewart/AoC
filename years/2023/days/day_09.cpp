//\==============================================================================
// Advent of code 2023 Day 9
// Question: https://adventofcode.com/2023/day/9
// Gist:  Mirage Maintenance - Use your OASIS tool to process environmental readings, get next item in sequence
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <string>
#include <vector>

namespace
{
	struct Reading
	{
		std::vector<int64_t> reading;
		std::vector<std::vector<int64_t>> differences;
	};

	std::vector<Reading> parse( std::string_view text )
	{
		std::vector<Reading> readings = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//each line is a series of reasings simply add to a vector and pass into readings vector
			std::vector<int64_t> reading = {};
			for ( const std::string_view value : aoc::split( line, ' ' ) )
			{
				if ( !value.empty() )
				{
					reading.push_back( aoc::to_number<int64_t>( value ) );
				}
			}
			//generate differences for each reading vector
			std::vector<std::vector<int64_t>> differences = {};
			std::vector<int64_t> difference = reading;
			bool all_zero = false;
			do
			{
				//use std::adjacent_difference to get the differences and substitute these into the current vector
				std::adjacent_difference( difference.begin(), difference.end(), difference.begin() );
				difference.erase( difference.begin() );
				differences.push_back( difference );
				all_zero = std::all_of( difference.begin(), difference.end(), [] ( const int64_t d ) { return d == 0; } );
			}
			while ( !all_zero );

			readings.push_back( { reading, differences } );
		}
		return readings;
	}

	int64_t part_1( const std::vector<Reading>& readings )
	{
		//for each set of readings we need to get the next value in the sequence then accumulate these values
		std::vector<int64_t> next_values_in_sequence = {};
		for ( const auto& [reading, differences] : readings )
		{
			//we've now got the differences down to zero, so add the final value onto all final values
			int64_t next_value_in_sequence = 0;
			for ( const auto& diff : differences )
			{
				next_value_in_sequence += diff[diff.size() - 1];
			}
			next_values_in_sequence.push_back( next_value_in_sequence + reading[reading.size() - 1] );
		}
		return std::accumulate( next_values_in_sequence.begin(), next_values_in_sequence.end(), int64_t{ 0 } );
	}

	int64_t part_2( const std::vector<Reading>& readings )
	{
		//for each set of readings we need to get the previous value in the sequence then accumulate these values
		std::vector<int64_t> next_values_in_sequence = {};
		for ( const auto& [reading, differences] : readings )
		{
			//we've now got the differences down to zero, iterate over the differences in reverse and subtract them from the initial difference value
			int64_t next_value_in_sequence = 0;
			for ( auto iter = differences.rbegin(); iter != differences.rend(); ++iter )
			{
				next_value_in_sequence = ( *iter )[0] - next_value_in_sequence;
			}
			next_values_in_sequence.push_back( reading[0] - next_value_in_sequence );
		}
		return std::accumulate( next_values_in_sequence.begin(), next_values_in_sequence.end(), int64_t{ 0 } );
	}
}

AOC_DAY( 2023, 9, "OASIS Predictions", parse, part_1, part_2 )
