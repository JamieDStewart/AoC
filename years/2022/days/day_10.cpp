//\==============================================================================
// Advent of code 2022 Day 10
// Question: https://adventofcode.com/2022/day/10
// Gist:  Cathode-Ray Tube - work out the signal strength of items from noop/addx opcodes and
// render some characters
// Input data: sequence of opcodes noop/addx
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	namespace opcodes
	{
		const std::string noop{ "noop" };
		const std::string addx{ "addx" };
	};

	int32_t get_signal_strength( const std::vector<int32_t>& register_values, int32_t cycle_count )
	{
		return cycle_count * register_values[cycle_count];
	}

	std::string render_image( const std::vector<int32_t>& x_register )
	{
		constexpr int32_t pix_per_line = 40;
		constexpr int32_t total_pixels = pix_per_line * 6;

		std::string image;
		int32_t offset = 0;

		for ( int32_t i = 1; i <= total_pixels; ++i )
		{
			const int32_t sprite_pos = x_register[i];
			const int32_t crt_pos = i - offset;
			const char out_char = ( crt_pos >= ( sprite_pos ) && crt_pos < ( sprite_pos + 3 ) ) ? '#' : ' ';
			image.push_back( out_char );

			if ( i % 40 == 0 )
			{
				offset += pix_per_line;
				if ( i < total_pixels )
				{
					image.push_back( '\n' );
				}
			}
		}
		return image;
	}

	// The X register value during each cycle; index 0 is the starting value.
	std::vector<int32_t> parse( std::string_view text )
	{
		int32_t x_value{ 1 };
		std::vector<int32_t> x_register;
		x_register.push_back( { 1 } );
		for ( const std::string_view line_view : aoc::lines( text ) )
		{
			const std::string line( line_view );
			size_t separator_location = line.find_first_of( ' ' );
			std::string op_code = line.substr( 0, separator_location );
			//Carry out an operation
			if ( op_code == opcodes::noop )
			{
				//add 1 cycle x value remains
				x_register.push_back( x_value );
			}
			else if ( op_code == opcodes::addx )
			{
				const int32_t value = aoc::to_number<int32_t>( line.substr( separator_location + 1 ) );
				x_register.push_back( x_value );
				x_register.push_back( x_value );
				x_value += value;
			}
		}
		return x_register;
	}

	int32_t part_1( const std::vector<int32_t>& x_register )
	{
		//Sum of the signal strengths
		return get_signal_strength( x_register, 20 ) +
			get_signal_strength( x_register, 60 ) +
			get_signal_strength( x_register, 100 ) +
			get_signal_strength( x_register, 140 ) +
			get_signal_strength( x_register, 180 ) +
			get_signal_strength( x_register, 220 );
	}

	std::string part_2( const std::vector<int32_t>& x_register )
	{
		return render_image( x_register );
	}
}

AOC_DAY( 2022, 10, "Cathode-Ray Tube", parse, part_1, part_2 )
