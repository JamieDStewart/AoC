//\==============================================================================
// Advent of code 2015 Day 2
// Question: https://adventofcode.com/2015/day/2
// Gist:  I Was Told There Would Be No Math - wrapping paper and ribbon for presents
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <vector>

namespace
{
	struct Dimensions
	{
		uint64_t l;
		uint64_t w;
		uint64_t h;
	};

	std::vector<Dimensions> parse( std::string_view text )
	{
		std::vector<Dimensions> dimensions;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto split_str = aoc::split( line, 'x' );
			dimensions.push_back( { aoc::to_number<uint64_t>( split_str[0] ), aoc::to_number<uint64_t>( split_str[1] ), aoc::to_number<uint64_t>( split_str[2] ) } );
		}
		return dimensions;
	}

	uint64_t part_1( const std::vector<Dimensions>& input )
	{
		//formula for surface area = 2*l*w + 2*w*h + 2*h*l + smallest(l*w, w*h, h*l)
		uint64_t amount_of_paper{};
		for ( const auto [l, w, h] : input )
		{
			const auto lw = l * w;
			const auto wh = w * h;
			const auto hl = h * l;
			const auto min = std::min( { lw, wh, hl } );
			amount_of_paper += ( 2 * lw + 2 * wh + 2 * hl ) + min;
		}
		return amount_of_paper;
	}

	uint64_t part_2( const std::vector<Dimensions>& input )
	{
		uint64_t amount_of_ribbon{};
		//formula for ribbon is 2*min[0]+2*min[1] + l*w*h
		for ( const auto [l, w, h] : input )
		{
			const auto min = std::min( w, h ) * 2 + std::min( std::max( w, h ), l ) * 2;
			amount_of_ribbon += l * w * h + min;
		}
		return amount_of_ribbon;
	}
}

AOC_DAY( 2015, 2, "No Math Wrapping", parse, part_1, part_2 )
