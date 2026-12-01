//\==============================================================================
// Advent of code 2015 Day 6
// Question: https://adventofcode.com/2015/day/6
// Gist:  Probably a Fire Hazard - Turning lights on or off
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <array>
#include <bit>
#include <cstdint>
#include <vector>

namespace
{
	struct Instruction
	{
		int32_t state{}; //0 = off, 1 = on, 2 = toggle
		int32_t s_x{}; //Start X Location
		int32_t s_y{}; //Start Y Location
		int32_t e_x{}; //End X Location
		int32_t e_y{}; //End Y Location
	};

	std::vector<Instruction> parse( std::string_view text )
	{
		std::vector<Instruction> input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto split_line = aoc::split( line, ' ' );
			Instruction i;
			// "toggle a,b through c,d" has one word fewer than "turn on/off a,b through c,d"
			size_t first_corner = 2;
			if ( split_line[0] == "toggle" )
			{
				i.state = 2;
				first_corner = 1;
			}
			else if ( split_line[1] == "on" )
			{
				i.state = 1;
			}
			else
			{
				i.state = 0;
			}
			const auto start_lights = aoc::split( split_line[first_corner], ',' );
			const auto end_lights = aoc::split( split_line[first_corner + 2], ',' );
			i.s_x = aoc::to_number<int32_t>( start_lights[0] );
			i.s_y = aoc::to_number<int32_t>( start_lights[1] );
			i.e_x = aoc::to_number<int32_t>( end_lights[0] );
			i.e_y = aoc::to_number<int32_t>( end_lights[1] );
			input.push_back( i );
		}
		return input;
	}

	uint64_t part_1( const std::vector<Instruction>& input )
	{
		std::array<std::array<uint64_t, 16>, 1000> grid{}; // this give a grid of 1024 by 1000 bits
		constexpr uint64_t mask = 0xFFFFFFFFFFFFFFFF;
		constexpr uint64_t bit_width = 64;
		for ( const auto in : input )
		{
			const auto start_grid = in.s_x / bit_width;
			const auto start_x_bit = in.s_x % bit_width;

			const auto end_grid = in.e_x / bit_width;
			const auto end_x_bit = in.e_x % bit_width;

			const auto state = in.state;

			for ( int32_t y = in.s_y; y <= in.e_y; ++y ) //Row are straight forward
			{
				//for any bits in the grid spaces between start and end
				for ( auto x = start_grid + 1; x < end_grid; ++x )
				{
					if ( state != 2 ) // turn off or on
					{
						grid[y][x] = state ? mask : 0;
					}
					else // toggle bits
					{
						grid[y][x] ^= mask;
					}
				}
				//handle the top and tail of the bits to change
				if ( state == 0 )
				{
					grid[y][start_grid] &= mask >> start_x_bit;
					grid[y][end_grid] &= mask << end_x_bit;
				}
				else if ( state == 1 )
				{
					grid[y][start_grid] |= mask << start_x_bit;
					grid[y][end_grid] |= mask >> ( bit_width - end_x_bit );
				}
				else
				{
					grid[y][start_grid] ^= mask << start_x_bit;
					grid[y][end_grid] ^= mask >> ( bit_width - end_x_bit );
				}
			}
			break;
		}

		uint64_t total_bits{};
		for ( const auto& row : grid )
		{
			for ( const uint64_t bits : row )
			{
				total_bits += std::popcount( bits );
			}
		}
		return total_bits;
	}

	aoc::Unsolved part_2( const std::vector<Instruction>& )
	{
		return aoc::unsolved;
	}
}

AOC_DAY( 2015, 6, "Fire Hazard", parse, part_1, part_2 )
