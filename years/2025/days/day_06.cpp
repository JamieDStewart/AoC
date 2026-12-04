//\==============================================================================
// Advent of code 2025 Day 6
// Question: https://adventofcode.com/2025/day/6
// Gist:  Trash Compactor -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <numeric>
#include <vector>

namespace
{
	struct Part1
	{
		std::vector<std::vector<uint64_t>> digits;			
	};
	struct Part2
	{
		std::vector<std::vector<uint64_t>> digits;
	};

	struct Input
	{ 
		Part1 part_1;
		Part2 part_2;	
		std::vector<char> operators;
	};

	Input parse( std::string_view text )
	{
		Input input;
		const auto lines = aoc::lines( text );
		for ( auto i = 0; i < lines.size(); i++ )
		{
			//each line other than the last line is a row of space separated numbers
			if( i != lines.size()-1)
			{				
				const auto digits = aoc::split(lines[i], ' ');
				std::vector<uint64_t> row_digits;
				row_digits.reserve(digits.size());
				for( const auto digit : digits)
				{			
					if ( digit.empty() ){continue;}		
					row_digits.emplace_back( aoc::to_number(digit));
				}
				input.part_1.digits.emplace_back(row_digits);
			}
			else
			{
				//the last line is a row of mathematical symbols
				const auto symbols = aoc::split(lines[i], ' ');
				for( const auto& c : symbols )
				{
					if ( c.empty() ){continue;}		
					input.operators.emplace_back(c.front());
				}
			}						
		}
		// now iterate through the input file from end to start creating a series of vectors out of the input columns
		std::vector<uint64_t> column_vars;
		uint64_t number_of_columns = lines[0].size();
		for(uint64_t column = 0; column < number_of_columns; column++)
		{
			std::string column_string;
			for( int i = 0; i < lines.size()-1; ++i)
			{
				column_string.push_back(lines[i][column]);
			}
			//convert column string to number
			std::erase( column_string, ' ');
			if( column_string.empty() )
			{
				//this is the space between one sum and the next
				input.part_2.digits.emplace_back( column_vars );
				column_vars.clear();
			}
			else
			{
				column_vars.push_back( aoc::to_number(column_string));
			}
		}
		//append the final digits 
		input.part_2.digits.emplace_back( column_vars );
		column_vars.clear();
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		std::vector<uint64_t> output;
		output.reserve(input.operators.size());

		uint64_t index = 0;
		for( const auto& op : input.operators)
		{
			switch ( op )
			{
				case '*':
				{
					uint64_t product = 1;
					for( const auto& digit : input.part_1.digits)
					{
						product *= digit[index];
					}
					output.emplace_back(product);
					break;
				}
				case '+':
				{
					uint64_t sum = 0;
					for( const auto& digit : input.part_1.digits)
					{
						sum += digit[index];
					}
					output.emplace_back(sum);
					break;
				}
				default:
					break;
			}
			++index;
		}

		uint64_t summed_results = std::accumulate(output.begin(), output.end(), uint64_t{0} );
		return summed_results;
	}

	uint64_t part_2( const Input& input )
	{
		std::vector<uint64_t> output;
		output.reserve(input.operators.size());
		
		uint64_t index = 0;
		for( const auto& op : input.operators)
		{
			const auto digits = input.part_2.digits[index];
			switch ( op )
			{
				case '*':
				{
					uint64_t product = 1;
					for( const auto& digit : digits)
					{
						product *= digit;
					}
					output.emplace_back(product);
					break;
				}
				case '+':
				{
					uint64_t sum = 0;
					for( const auto& digit : digits)
					{
						sum += digit;
					}
					output.emplace_back(sum);
					break;
				}
				default:
					break;
			}
			++index;
		}

		uint64_t summed_results = std::accumulate(output.begin(), output.end(), uint64_t{0} );
		return summed_results;
	}
}

AOC_DAY( 2025, 6, "Trash Compactor", parse, part_1, part_2 )
