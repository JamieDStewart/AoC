//\==============================================================================
// Advent of code 2026 Day 5
// Question: https://adventofcode.com/2026/day/5
// Gist:  Rhythmic Factory -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <numeric>
#include <set>
#include <string>
#include <vector>

namespace
{
	struct Operation
	{
		uint64_t value;
		uint64_t swap;
		uint64_t (*fn)(const Operation&, uint64_t);

		uint64_t operator()(uint64_t operand) const 
		{
			return fn(*this, operand);
		}
	};

	//list the operations that can take place
	uint64_t add( const Operation& op, uint64_t operand)
	{ 
		return operand * 10 + op.value; 
	}
	uint64_t mul( const Operation& op, uint64_t operand)
	{ 
		return operand * op.value; 
	}
	uint64_t div( const Operation& op, uint64_t operand)
	{ 
		return operand / op.value; 
	}
	//swap occurances of value in operand with op.swap
	uint64_t swap( const Operation& op, uint64_t operand)
	{ 
		uint64_t result = 0; 
		uint64_t multiplier = 1;

		while( operand / 10 > 0)
		{
			//get the value of the lowest digit
			uint64_t low_digit = operand % 10;
			//if this is a swap digit swap it
			if( low_digit == op.value)
			{
				result += op.swap * multiplier;
			}
			else
			{
				result += low_digit * multiplier;
			}
			multiplier *= 10;
			operand /= 10;
		}
		if( operand == op.value)
		{
			result += op.swap * multiplier;
		}
		else
		{
			result += operand * multiplier;
		}
		return result; 
	}
	//convert the value passed in to octal
	uint64_t to_oct(const Operation& op, uint64_t operand)
	{ 
		(void)op;
		uint64_t result = 0;
		uint64_t multiplier = 1;
		while( operand  != 0 )
		{
			const auto lower_three_bits = operand & 0x7;
			result += lower_three_bits * multiplier;
			operand = operand >> 3;
			multiplier *= 10;			
		}
		return result;
	}
	// remove a character in operand (div by 10).
	uint64_t bksp( const Operation& op, uint64_t operand){ (void)op; return operand/10LL;}


	using Input = std::vector<Operation>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//strip the ' ' characters from the line to get an array of inputs
			const auto buttons = aoc::split( line, ' ');
			for( const auto& button : buttons )
			{
				// only process non-empty strings
				if( button.empty() ){continue;}
				const char selector = button[1];
				Operation op;
				switch( selector )
				{
					case '*':
					{
						op = { static_cast<uint64_t>(button[2] - '0'), 0, mul};
						break;
					}
					case '/':
					{
						op = { static_cast<uint64_t>(button[2] - '0'), 0, div};						
						break;
					}
					case 'o':
					{
						op = { 0, 0, to_oct};
						break;
					}
					case 'b':
					{
						op = { 0, 0, bksp};
						break;
					}
					default:
					{
						// button length 3 is [x] where x is digit
						if( button.length() == 3 )
						{
							op =  { static_cast<uint64_t>(selector - '0'), 0, add };							
						}
						else
						{
							op = { static_cast<uint64_t>(selector - '0'), static_cast<uint64_t>(button[4] - '0'), swap};
						}
						break;
					}
				}
				input.emplace_back(op);
			}
			
		}
		return input;
	}
	
	uint64_t part_1( const Input& input )
	{
		std::set<uint64_t> result_set;
		for( std::size_t i = 0; i < input.size(); ++i )
		{
			for( std::size_t j = 0; j < input.size(); ++j )
			{
				for( std::size_t k = 0; k < input.size(); ++k )
				{
					uint64_t value = input[k](0);
					value = input[j](value);
					value = input[i](value);
					result_set.insert(value);
				}
			}
		}
		//accumulate all values in the set
		uint64_t summed_results = std::accumulate( result_set.begin(), result_set.end(),uint64_t{0} );
		return summed_results;
	}

	uint64_t part_2( const Input& input )
	{
		constexpr uint64_t max_display = 9999;
		std::vector<uint64_t> results;
		//pressing no buttons gives 0 so add it to the results already
		results.push_back(0);
		//there are 0 - 9999 values that can be displayed at most (but not all will be)
		//keep track of values that have been seen
		std::vector<bool> display_value_seen( max_display + 1, false);
		display_value_seen[0] = true;
		//pressing a button will produce a result, adding that result to a vector as we iterate along it, like a snake that grows as buttons are pressed
		//teh results vector will grow for a new result value that is produced. Starting at 0, the only button to produce a value is the one that just adds a number [x]
		//then this gets added, and all buttons are pressed to produce [xx] [x*x] etc... and they are added to the array.
		//loop over the results vector, until it is exhausted -- if we get to the end condition head == results.size() then there are no new display values
		for( std::size_t i = 0; i < results.size(); ++i)
		{
			const uint64_t current_display = results[i];
			for( const Operation& op : input )
			{
				const uint64_t display_after_press = op( current_display );
				// if the next display value is lower than the maximum and we haven't already seen it then add it to the results vector
				if( display_after_press <= max_display && !display_value_seen[display_after_press] )
				{
					display_value_seen[display_after_press] = true;
					results.push_back( display_after_press );
				}
			}
		}
		//accumulate all values in the set
		uint64_t summed_results = std::accumulate( results.begin(), results.end(),uint64_t{0} );
		return summed_results;
	}
}

AOC_DAY( 2026, 5, "Rhythmic Factory", parse, part_1, part_2 )
