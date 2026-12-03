//\==============================================================================
// Advent of code 2025 Day 3
// Question: https://adventofcode.com/2025/day/3
// Gist:  Lobby -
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
			input.emplace_back( std::string( line ) );
		}
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		uint64_t total = 0;
		//iterate over the input rows, finding the largest possible 2 digit number that can be formed by the first two digits of each row
		for( const auto& row : input )
		{
			//row is string data so convert to integer values for comparison
			auto leading_digit = row[0] - '0';
			auto second_digit = 0;
			auto last_digit_index = row.size()-1;
			for( int i = 1; i < row.size(); ++i )
			{
				//convert character to integer value for comparison
				auto row_digit = row[i] - '0';
				//if we have a larger digit check if there's still space left for a second
				if( row_digit > leading_digit && i != last_digit_index )
				{
					leading_digit = row_digit;
					second_digit = 0;
					continue;
				}
				if( row_digit > second_digit )
				{
					second_digit = row_digit;					
				}
			}
			uint64_t num = leading_digit * 10 + second_digit;
			total += num;
		}
		return total;
	}

	size_t get_next_largest_digit_index( const std::string& row, std::size_t start_index, std::size_t end_index, std::size_t must_have_trailing_spaces )
	{
		size_t largest_digit_index = 0;
		uint8_t largest_digit = 0;
		const std::size_t search_end = end_index - must_have_trailing_spaces + 1;
		for( std::size_t i = start_index; i < search_end; ++i )
		{
			uint8_t row_digit = row[i] - '0';
			if( row_digit > largest_digit )
			{
				largest_digit = row_digit;
				largest_digit_index = i;
				if( largest_digit == 9) {break;}
			}
		}
		return largest_digit_index;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t total = 0;
		//Similar principal to part one, just now the number is 12 digits long not 2, so we need to find 
		//the largest 12 digit number that can be formed by the first 12 digits of each row
		for( const auto& row : input )
		{
			//row is string data so convert to integer values for comparison
			std::vector<uint8_t> digits;
			size_t current_digit_index = 0;
			uint64_t row_value = 0;
			for( std::size_t i = 0; i < 12; ++i )
			{
				current_digit_index = get_next_largest_digit_index( row, current_digit_index, row.size(), 12 - i );
				digits.push_back( row[current_digit_index] - '0' );
				row_value = row_value * 10 + (row[current_digit_index] - '0');
				current_digit_index++;
			}
			total += row_value;
			
		}
		return total;
	}
}

AOC_DAY( 2025, 3, "Lobby", parse, part_1, part_2 )
