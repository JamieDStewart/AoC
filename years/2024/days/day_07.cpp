//\==============================================================================
// Advent of code 2024 Day 7
// Question: https://adventofcode.com/2024/day/7
// Gist:  Bridge Repair - Insert +, * (and in part 2, concatenation) operators between
//        each calibration's numbers to reach its output value.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <format>
#include <span>
#include <string_view>
#include <vector>

namespace
{
	struct Calibration
	{
		int64_t output{};
		std::vector<int64_t> factors{};
	};

	using Calibrations = std::vector<Calibration>;

	Calibrations parse( std::string_view text )
	{
		Calibrations calibrations = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			Calibration c = {};
			//split into output : <factors>
			const auto line_content = aoc::split( line, ':' );
			c.output = aoc::to_number<int64_t>( line_content[0] );
			for ( const std::string_view factor : aoc::split( line_content[1], ' ' ) )
			{
				if ( !factor.empty() )
				{
					c.factors.push_back( aoc::to_number<int64_t>( factor ) );
				}
			}
			calibrations.push_back( c );
		}
		return calibrations;
	}

	//function to recurse over list and accumulate values
	bool perform_ops( const int64_t target, const int64_t accumulated_val, const std::span<const int64_t> factors, const bool part1 = true )
	{
		if ( accumulated_val > target )
		{
			return false;
		}
		if ( factors.empty() )
		{
			return target == accumulated_val;
		}
		const auto remaining = factors.subspan( 1 );

		if ( part1 )
		{
			return ( perform_ops( target, accumulated_val + factors[0], remaining ) ||
					 perform_ops( target, accumulated_val * factors[0], remaining ) );
		}

		return ( perform_ops( target, accumulated_val + factors[0], remaining, false ) ||
				 perform_ops( target, accumulated_val * factors[0], remaining, false ) ||
				 perform_ops( target, aoc::to_number<int64_t>( std::format( "{}{}", accumulated_val, factors[0] ) ), remaining, false ) );
	}

	// Sums the outputs reachable with + and *, collecting the calibrations that aren't.
	int64_t solve_part_1( const Calibrations& calibrations, std::vector<Calibration>& part2_calibrations )
	{
		int64_t accumulated = 0;
		for ( const auto& c : calibrations )
		{
			if ( perform_ops( c.output, c.factors[0], std::span( c.factors ).subspan( 1 ) ) )
			{
				accumulated += c.output;
			}
			else
			{
				part2_calibrations.push_back( c );
			}
		}
		return accumulated;
	}

	int64_t part_1( const Calibrations& calibrations )
	{
		std::vector<Calibration> part2_calibrations;
		return solve_part_1( calibrations, part2_calibrations );
	}

	int64_t part_2( const Calibrations& input )
	{
		std::vector<Calibration> calibrations;
		int64_t accumulated = solve_part_1( input, calibrations );
		for ( const auto& c : calibrations )
		{
			if ( perform_ops( c.output, c.factors[0], std::span( c.factors ).subspan( 1 ), false ) )
			{
				accumulated += c.output;
			}
		}
		return accumulated;
	}
}

AOC_DAY( 2024, 7, "Bridge Repair", parse, part_1, part_2 )
