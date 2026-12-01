//\==============================================================================
// Advent of code 2025 Day 1
// Question: https://adventofcode.com/2025/day/1
// Gist:  Secret Entrance - Twist a dial on the safe left and right
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <utility>
#include <vector>

namespace
{
	enum Ops : uint8_t
	{
		add,
		sub,
	};

	using Turns = std::vector<std::pair<Ops, int64_t>>;

	Turns parse( std::string_view text )
	{
		Turns input_data;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const Ops operand = ( line[0] == 'L' ) ? sub : add;
			input_data.emplace_back( operand, aoc::to_number( line.substr( 1 ) ) );
		}
		return input_data;
	}

	int64_t modulo( int64_t val, const int64_t mod )
	{
		return ( ( val %= mod ) < 0 ) ? val + mod : val;
	}

	int64_t part_1( const Turns& input )
	{
		//count the number of times that the value equals '0' after an operation
		int64_t current_value = 50;
		int64_t accumulator = 0;
		for ( const auto& [op, amount] : input )
		{
			switch ( op )
			{
			case Ops::add:
				current_value += amount;
				break;
			case Ops::sub:
				current_value -= amount;
				break;
			}
			current_value = modulo( current_value, 100 );
			if ( current_value == 0 )
			{
				++accumulator;
			}
		}
		return accumulator;
	}

	int64_t part_2( const Turns& input )
	{
		//count the number of times that the dial passes 0
		int64_t current_value = 50;
		int64_t previous_value = 50;
		int64_t accumulator = 0;
		int64_t initial_bucket = 0;
		int64_t final_bucket = 0;
		for ( const auto& [op, amount] : input )
		{
			switch ( op )
			{
			case Ops::add:
				current_value += amount;
				initial_bucket = static_cast<int64_t>( std::floor( previous_value / 100.0 ) );
				final_bucket = static_cast<int64_t>( std::floor( current_value / 100.0 ) );
				break;
			case Ops::sub:
				current_value -= amount;
				initial_bucket = static_cast<int64_t>( std::ceil( previous_value / 100.0 ) );
				final_bucket = static_cast<int64_t>( std::ceil( current_value / 100.0 ) );
				break;
			}
			accumulator += std::abs( final_bucket - initial_bucket );
			current_value = modulo( current_value, 100 );
			previous_value = current_value;
		}
		return accumulator;
	}
}

AOC_DAY( 2025, 1, "Secret Entrance", parse, part_1, part_2 )
