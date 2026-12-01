//\==============================================================================
// Advent of code 2024 Day 13
// Question: https://adventofcode.com/2024/day/13
// Gist:  Claw Contraption - Solve two linear equations per claw machine by inverting a 2x2 matrix.
// Input data: Button A / Button B offsets and the prize location for each machine
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cmath>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	struct Rules
	{
		std::pair<int64_t, int64_t> button_a;
		std::pair<int64_t, int64_t> button_b;
		std::pair<int64_t, int64_t> prize;
	};

	using Input = std::vector<Rules>;

	// Every run of digits in the line, in order (the C# used the regex (\d+)).
	std::vector<int32_t> matches( std::string_view line )
	{
		std::vector<int32_t> values;
		size_t start = line.find_first_of( "0123456789" );
		while ( start != std::string_view::npos )
		{
			size_t end = line.find_first_not_of( "0123456789", start );
			if ( end == std::string_view::npos )
			{
				end = line.size();
			}
			values.push_back( aoc::to_number<int32_t>( line.substr( start, end - start ) ) );
			start = line.find_first_of( "0123456789", end );
		}
		return values;
	}

	Input parse( std::string_view text )
	{
		//Input Example
		//Button A: X+94, Y+34
		//Button B: X+22, Y+67
		//Prize: X =8400, Y=5400
		Input rules;
		const std::vector<std::string_view> lines = aoc::lines( text );
		for ( size_t l = 0; l + 2 < lines.size(); l += 3 )
		{
			//get the Button1 values from the line
			auto m = matches( lines[l] );
			const std::pair<int64_t, int64_t> button_a{ m[0], m[1] };
			//get button 2 values
			m = matches( lines[l + 1] );
			const std::pair<int64_t, int64_t> button_b{ m[0], m[1] };
			//get prize location
			m = matches( lines[l + 2] );
			const std::pair<int64_t, int64_t> prize{ m[0], m[1] };

			rules.push_back( { button_a, button_b, prize } );
		}
		return rules;
	}

	struct Matrix
	{
		double a;
		double b;
		double c;
		double d;
	};

	// C#'s Math.Round rounds half to even; nearbyint does the same in the default rounding mode.
	double round_half_even( const double value )
	{
		return std::nearbyint( value );
	}

	// The button presses that win the prize, or nothing when the solved counts aren't whole, non-negative numbers of presses.
	std::optional<std::pair<int64_t, int64_t>> whole_presses( const Rules& r, const int64_t px, const int64_t py, const double a, const double b )
	{
		const auto press_a = static_cast<int64_t>( round_half_even( a ) );
		const auto press_b = static_cast<int64_t>( round_half_even( b ) );
		if ( press_a < 0 || press_b < 0 )
		{
			return std::nullopt;
		}
		//the rounded counts are only whole solutions if they land exactly on the prize
		if ( press_a * r.button_a.first + press_b * r.button_b.first != px || press_a * r.button_a.second + press_b * r.button_b.second != py )
		{
			return std::nullopt;
		}
		return std::make_pair( press_a, press_b );
	}

	int64_t part_1( const Input& rules )
	{
		int64_t part_1_total = 0;
		for ( const auto& r : rules )
		{
			// m*x1 + n*x2 = p1
			// m*y1 + n*y2 = p2

			//This is a matrix problem we need to get the inverse of the matrix
			// [ x1, x2 ]
			// [ y1, y2 ]
			const Matrix m{ static_cast<double>( r.button_a.first ), static_cast<double>( r.button_b.first ), static_cast<double>( r.button_a.second ), static_cast<double>( r.button_b.second ) };
			const auto [px, py] = r.prize;
			const double denominator = m.a * m.d - m.b * m.c;
			if ( denominator != 0 )
			{
				//This is solvable
				const double determinant = 1.0 / denominator;
				const Matrix inverse_m{ m.d * determinant, -m.b * determinant, -m.c * determinant, m.a * determinant };
				const double a = static_cast<double>( px ) * inverse_m.a + static_cast<double>( py ) * inverse_m.b;
				const double b = static_cast<double>( px ) * inverse_m.c + static_cast<double>( py ) * inverse_m.d;
				if ( const auto presses = whole_presses( r, px, py, a, b ) )
				{
					part_1_total += 3 * presses->first + presses->second;
				}
			}
		}
		return part_1_total;
	}

	uint64_t part_2( const Input& rules )
	{
		constexpr int64_t prize_offset = 10000000000000LL;
		uint64_t part_2_total = 0;
		for ( const auto& r : rules )
		{
			// m*x1 + n*x2 = p1
			// m*y1 + n*y2 = p2

			//This is a matrix problem we need to get the inverse of the matrix
			// [ x1, x2 ]
			// [ y1, y2 ]
			const Matrix m{ static_cast<double>( r.button_a.first ), static_cast<double>( r.button_b.first ), static_cast<double>( r.button_a.second ), static_cast<double>( r.button_b.second ) };
			const int64_t px = r.prize.first + prize_offset;
			const int64_t py = r.prize.second + prize_offset;
			const double denominator = m.a * m.d - m.b * m.c;
			if ( denominator != 0 )
			{
				//This is solvable
				const double determinant = 1.0 / denominator;
				const Matrix inverse_m{ m.d * determinant, -m.b * determinant, -m.c * determinant, m.a * determinant };
				const double a = static_cast<double>( px ) * inverse_m.a + static_cast<double>( py ) * inverse_m.b;
				const double b = static_cast<double>( px ) * inverse_m.c + static_cast<double>( py ) * inverse_m.d;
				if ( const auto presses = whole_presses( r, px, py, a, b ) )
				{
					part_2_total += static_cast<uint64_t>( 3 * presses->first + presses->second );
				}
			}
		}
		return part_2_total;
	}
}

AOC_DAY( 2024, 13, "Claw Contraption", parse, part_1, part_2 )
