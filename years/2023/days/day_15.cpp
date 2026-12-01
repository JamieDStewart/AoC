//\==============================================================================
// Advent of code 2023 Day 15
// Question: https://adventofcode.com/2023/day/15
// Gist:  Hash Function - use the provided hash function to has a big ass string
// Input data: a long string that needs hashing, delimiter is ',' for each substring to hash ignore '\n'
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

namespace
{
	std::vector<std::string> parse( std::string_view text )
	{
		std::vector<std::string> steps;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//split the input string on the ',' character
			for ( const std::string_view set_string : aoc::split( line, ',' ) )
			{
				steps.emplace_back( set_string );
			}
		}
		return steps;
	}

	uint64_t Holiday_ASCII_String_Helper( const std::string& str )
	{
		uint64_t v = 0;
		for ( const auto& c : str )
		{
			v += static_cast<uint64_t>( c );
			v *= 17;
			v %= 256;
		}
		return v;
	}

	uint64_t part_1( const std::vector<std::string>& steps )
	{
		std::vector<uint64_t> hashed_steps = {};
		for ( const auto& step : steps )
		{
			hashed_steps.push_back( Holiday_ASCII_String_Helper( step ) );
		}
		return std::accumulate( hashed_steps.begin(), hashed_steps.end(), 0LLU );
	}

	uint64_t part_2( const std::vector<std::string>& steps )
	{
		struct Box
		{
			std::vector<std::pair< std::string, uint64_t>> lenses;
		};
		//there are 256 boxes
		Box boxes[256] = {};

		for ( const auto& step : steps )
		{
			//find the first instance of '=' or '-' in the step
			std::string lens_id = step.substr( 0, step.find_first_of( "-=" ) );
			const uint64_t box_id = Holiday_ASCII_String_Helper( lens_id );
			//if string contains a digit add it to the box if not remove the
			auto& lenses = boxes[box_id].lenses;
			auto lens = std::ranges::find( lenses, lens_id, &std::pair<std::string, uint64_t>::first );

			if ( step[step.length() - 1] == '-' )
			{
				if ( lens != lenses.end() ) { lenses.erase( lens ); } // If the lens is in the box then remove it
			}
			else
			{
				const auto focal_length = static_cast<uint64_t>( step[step.length() - 1] - '0' );
				if ( lens != lenses.end() ) { lens->second = focal_length; continue; } //lens already in box replace lens value
				boxes[box_id].lenses.emplace_back( std::make_pair( lens_id, focal_length ) );
			}
		}
		//accumulate the values in the boxes using the explained method
		uint64_t total = {};
		uint64_t box_index = 1;
		for ( const auto& box : boxes )
		{
			uint64_t lens_index = 1;
			for ( const auto& lens : box.lenses | std::views::values )
			{
				total += ( box_index * lens_index * lens );
				++lens_index;
			}
			++box_index;
		}
		return total;
	}
}

AOC_DAY( 2023, 15, "Hash Function", parse, part_1, part_2 )
