//\==============================================================================
// Advent of code 2022 Day 1
// Question: https://adventofcode.com/2022/day/1
// Gist:  Calorie Counting - Elves on the expedition carry x number of calories, which elf(ves) have the most
// Input data: calorie values, elves separated by blank line
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <numeric>
#include <vector>

namespace
{
	std::vector<uint32_t> parse( std::string_view text )
	{
		//vector to store the total quantity of calories that an elf is carrying
		std::vector<uint32_t> calories;

		//read line by line like std::getline: a trailing newline doesn't make an extra empty line
		std::vector<std::string_view> file_lines = aoc::split( text, '\n' );
		if ( !file_lines.empty() && file_lines.back().empty() )
		{
			file_lines.pop_back();
		}

		//keep track of the total number of calories for the current elf
		uint32_t total_calories = 0;

		//process each line of the file
		for ( std::string_view line : file_lines )
		{
			if ( !line.empty() && line.back() == '\r' )
			{
				line.remove_suffix( 1 );
			}

			if ( line.length() > 0 )
			{
				//get the value from the line as an integer
				const uint32_t val = aoc::to_number<uint32_t>( line );
				//add this value to the total calories
				total_calories += val;
			}
			else
			{
				//if the line is empty then we're onto the next elf
				//so stick the calorie total into the vector and reset the counter
				calories.push_back( total_calories );
				total_calories = 0;
			}
		}
		//the last elf has no blank line after them so add their total too
		calories.push_back( total_calories );
		return calories;
	}

	uint32_t part_1( const std::vector<uint32_t>& input )
	{
		//sort the array to find the elf with the most calories
		std::vector<uint32_t> calories = input;
		std::sort( calories.begin(), calories.end(), std::greater<>() );
		//Part 1 - How many calories does the elf with the highest amount of calories have
		return calories[0];
	}

	uint32_t part_2( const std::vector<uint32_t>& input )
	{
		std::vector<uint32_t> calories = input;
		std::sort( calories.begin(), calories.end(), std::greater<>() );
		//Part 2 - what is the calorie total for the three elves with the most calories.
		//accumulate the first three elements of the vector
		return std::accumulate( calories.begin(), calories.begin() + 3, 0u );
	}
}

AOC_DAY( 2022, 1, "Calorie Counting", parse, part_1, part_2 )
