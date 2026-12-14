//\==============================================================================
// Advent of code 2026 Day 8
// Question: https://adventofcode.com/2026/day/8
// Gist:  Word Pass -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cmath>
#include <cstdint>
#include <ranges>
#include <string>
#include <vector>


namespace
{
	struct Input
	{
		std::string seed;
		uint16_t start;
		uint16_t length;
	};

	Input parse( std::string_view text )
	{
		std::vector<std::string_view> instructions;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto& n = line.find_last_of(' ') + 1;
			if( n != std::string::npos )
			{
				std::string_view vs(line.begin() + n, line.end());
				instructions.push_back(vs);
			}
		}
		if( instructions.size() != 3)
		{
			return {};
		}
		//extract the details from the instruction vector
		Input input = { std::string(instructions[0]), aoc::to_number<uint16_t>(instructions[1]), aoc::to_number<uint16_t>(instructions[2])};
		return input;
	}

	std::string part_1( const Input& input )
	{
		//overall size of output is known
		const std::size_t  length = input.length + input.start;
		std::vector<char> pass_vec;
		pass_vec.reserve(length);

		for( const auto& c : input.seed)
		{
			pass_vec.emplace_back(c);
		}

		for( std::size_t i = 0; pass_vec.size() < length-1; ++i )
		{
			const auto beginning = pass_vec.begin()+i;
			const auto end = beginning + (i+1);
			std::string_view sv( beginning, end);
			for( const auto& vc : sv | std::views::reverse)
			{
				pass_vec.emplace_back(vc);
				if( pass_vec.size() == (length-1) )
				{
					break;
				}
			}	
		}

		std::string_view pwd(pass_vec.end()-(input.length), pass_vec.end());

		return std::string(pwd);
	}

	std::string part_2( const Input& input )
	{
		const uint64_t start_offset = 100000000000000;
		//not going to add that one onto the array as it'll take way way way too long
		//must be a pattern to this right?
		//abcde
		//12345
		//123451 000001
		//12345132 00000122
		//12345132543 00000122333
		//123451325433154 000001223334444
		// (n(n+1))/2 triangle number formula
		// Triangular number formaula from wikipedia: https://en.wikipedia.org/wiki/Triangular_number
		const auto triangle_number = [](uint64_t index) -> uint64_t { return (index*(index+1)) >> 1;};
		const auto triangle_root = [](uint64_t value) -> uint64_t { return static_cast<uint64_t>(std::ceil((std::sqrt(8.0 * value + 1.0) - 1.0) / 2.0)); };
		
		//what index of the triangular number does this start at, seed is before the triangular number start point so subrtact it.
		std::string password;
		password.reserve( input.length );
		for( std::size_t pass_index = 0; pass_index < input.length; pass_index++ )
		{
			auto index = (start_offset + input.start) + pass_index;
			while( index > input.seed.length() )
			{
				//what triangle number is this?
				const auto nth_triangle_number = triangle_root( index - input.seed.length() );
				//what block does that number appear in? add the seed length as an offset remember triangle numbers start as seed +1.
				const auto block_length = triangle_number( nth_triangle_number ) + input.seed.length();
				// the new index is block length - current index plus offset into the block.
				index = nth_triangle_number + block_length - index;
			}
			//found index of character
			password.push_back(input.seed[index-1]);
		}

		return password;
	}
}

AOC_DAY( 2026, 8, "Word Pass", parse, part_1, part_2 )
