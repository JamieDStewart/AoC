//\==============================================================================
// Advent of code 2026 Day 4
// Question: https://adventofcode.com/2026/day/4
// Gist:  Perilous Pier -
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
	constexpr char Wildcard = '?';

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.emplace_back( line );
		}
		return input;
	}

	uint64_t min_length_repeating_instruction(const std::string& barcode )
	{
		std::size_t box_size = 1;
		//Using a box to capture the instruction length starting with size 1 see if that can repeat across the barcode 
		for( ; box_size < barcode.length(); ++box_size )
		{
			bool valid_pattern = true;	
			//using a string of wildcard '?' patterns to fill the box then replace with chars as they are located
			std::string pattern( box_size, Wildcard );
			//move each character through the pattern box, using modulo box length to get the char at the right place in the box
			for( std::size_t i = 0; i < barcode.length(); ++i)
			{
				const char instruction = barcode[i];
				// if this is a wildcard then skip over as it works with everything
				if( instruction == Wildcard){continue;}
				//the position of this character in the pattern box is it's index modulo the box size
				char& pattern_instruction = pattern[i % box_size];
				//if the pattern instruction is still a wildcard replace it with the instruction
				if( pattern_instruction == Wildcard ){ pattern_instruction = instruction; }
				// otherwise test to see if the pattern instruction matches the current instruction
				if( pattern_instruction != instruction )
				{ 
					//no match break out of the loop 
					valid_pattern = false; 
					break; 
				}
			}
			if( valid_pattern )
			{
				break;
			}
		}
		return box_size;
	}

	uint64_t part_1( const Input& input )
	{
		uint64_t total_cost = 0;
		// Each string in the input vector is a barcode there are missing spaces '?' that can be replaced with any of the colours existing in the barcode already
		// The pattern of letters in the barcode should be repetitive to reduce cost, though may not always be the case.
		for( const auto& barcode : input )
		{
			total_cost += min_length_repeating_instruction(barcode);
		}
		return total_cost;
	}

	uint64_t part_2( const Input& input )
	{
		//the input is one long barcode -- so stitch it together and run part 1 again.
		std::ostringstream os;
		std::copy( input.begin(), input.end(), std::ostream_iterator<std::string>( os ) );
		const std::string massive_barcode(os.str());
		return min_length_repeating_instruction(massive_barcode);		
	}
}

AOC_DAY( 2026, 4, "Perilous Pier", parse, part_1, part_2 )
