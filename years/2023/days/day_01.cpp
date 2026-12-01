//\==============================================================================
// Advent of code 2023 Day 1
// Question: https://adventofcode.com/2023/day/1
// Gist:  Trebuchet?! - Elves Tebucheting you into sky, calibration values all muddled up in input
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <sstream>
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

	/**
	 * @brief function to solve part 1 of the problem for day 1.
	 *        Solution requires finding the first and last digit in the string
	 *        and adding these to a running total
	 * @param input a vector of strings that contain numerical digits
	 * @return the sum total of all combined first & last digits in the input string vector
	 */
	uint32_t part_1( const Input& input )
	{
		//keep track of the accumulated total for the calibration values
		uint32_t calibration_value_sum = {};
		uint32_t calibration_value = {};
		const std::string digits = "0123456789";

		for ( const auto& line : input )
		{
			const size_t first = line.find_first_of( digits );		//find the first integer value in the string
			const size_t last = line.find_last_of( digits );			//find the last integer value in the string

			const std::string calibration_value_string = std::string( line, first, 1 ) + std::string( line, last, 1 );
			std::stringstream ss( calibration_value_string );
			ss >> calibration_value;
			calibration_value_sum += calibration_value;
		}
		return calibration_value_sum;
	}

	/**
	 * @brief Function to solve part 2 of the question
	 *        This time the input needs to be scanned for the written number values as well as the decimal values
	 * @param input vector of strings that contain written and decimal number values
	 * @return the sum total of all combined first and last numbers found in each input string from the input vector
	 */
	uint32_t part_2( const Input& input )
	{
		//the lines are modified in place, so work on a copy
		Input lines = input;
		//Two vectors one of number words, the other of number digits. The indices of these vectors match up
		const std::vector<std::string> search_strings = { "one", "two", "three", "four", "five", "six", "seven", "eight", "nine" };
		const std::vector<char> search_values = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
		//for each line in the input vector find number strings and swap their second character for a digital representation
		//second digit is swapped for the case of where 'twone4one' is the input this will become 't2o1e4o1e' if the first
		//character was modified this would be incorrectly modified to 'tw1ne41ne' giving an incorrect value.
		for ( auto& line : lines )
		{
			uint32_t index = 0;
			for ( auto& number : search_strings )
			{
				size_t location = line.find( number );
				while ( location != std::string::npos )
				{
					line[location + 1] = search_values[index];
					location = line.find( number, location + 1 );
				}
				++index;
			}
		}
		//now that the string has been modified to contain the relevant digits just call part 1 to solve.
		return part_1( lines );
	}
}

AOC_DAY( 2023, 1, "Trebuchet?!", parse, part_1, part_2 )
