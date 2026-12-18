//\==============================================================================
// Advent of code 2023 Day 21
// Question: https://adventofcode.com/2023/day/21
// Gist:  Garden Plots - Visiting Garden plots within so many steps, it's a little bit dijkstras
// Input data: a map of garden plots, rocks and a starting point
//\==============================================================================

#include "aoc/day.h"
#include "aoc/math.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace
{
	//step counts the puzzle asks for (the sample's worked examples use 6 steps for part 1)
	constexpr uint64_t PART_1_STEPS = 64;
	constexpr uint64_t PART_2_STEPS = 26501365;

	struct Map
	{
		std::vector<std::string> map;
		math::V2<int64_t> pos;
	};

	Map parse( std::string_view text )
	{
		Map garden_map = {};

		for ( const std::string_view line_view : aoc::lines( text ) )
		{
			std::string line( line_view );
			if ( const auto start_pos = line.find_first_of( 'S' ); start_pos != std::string::npos )
			{
				garden_map.pos = { static_cast<int64_t>( start_pos ), static_cast<int64_t>( garden_map.map.size() ) };
				line[start_pos] = '.';
			}
			garden_map.map.push_back( line );
		}

		return garden_map;
	}

	std::vector<math::V2<int64_t>> get_valid_neighbours( const math::V2<int64_t>& p, const Map& map )
	{
		std::vector<math::V2<int64_t>> neighbours = {};
		//cardinal directions
		constexpr math::V2<int64_t> cardinals[4] = { {0,1}, {0,-1}, {1, 0}, {-1,0} };
		for ( const auto dir : cardinals )
		{
			const math::V2<int64_t> n_p = p + dir;
			if ( n_p.x >= 0 && n_p.x < static_cast<int64_t>( map.map[0].length() ) &&
				n_p.y >= 0 && n_p.y < static_cast<int64_t>( map.map.size() ) )
			{
				//valid position
				if ( map.map[n_p.y][n_p.x] != '#' )
				{
					neighbours.push_back( { n_p } );
				}
			}
		}
		return neighbours;
	}

	uint64_t part_1( const Map& garden_map )
	{
		const uint64_t steps = PART_1_STEPS;
		//with each step append more targets onto the list of reachable plots
		//starting at start point add neighbour plots for each odd/even step the same plots previously visited become available
		//as well as additional plots one step further out

		//custom set comparitor
		struct custom_com
		{
			bool operator()( const math::V2<int64_t>& lhs, const math::V2<int64_t>& rhs ) const
			{
				if ( lhs == rhs ) { return false; }
				if ( lhs.x < rhs.x ) { return true; }
				if ( lhs.x == rhs.x && lhs.y < rhs.y ) { return true; }
				return false;
			}
		};

		std::map<math::V2<int64_t>, bool, custom_com> even_steps = { {garden_map.pos, false } };
		std::map<math::V2<int64_t>, bool, custom_com> odd_steps = {};


		for ( uint64_t i = 1; i <= steps; ++i )
		{
			auto* active_step = ( i % 2 == 0 ) ? &even_steps : &odd_steps;
			auto* non_active_step = ( i % 2 == 0 ) ? &odd_steps : &even_steps;

			for ( auto r_iter = non_active_step->rbegin(); r_iter != non_active_step->rend(); ++r_iter )
			{
				auto& p = ( *r_iter );
				if ( !p.second )
				{
					const std::vector<math::V2<int64_t>> neighbours = get_valid_neighbours( p.first, garden_map );
					for ( auto& n : neighbours )
					{
						active_step->insert( std::make_pair( n, false ) );
					}
					p.second = true;
				}
			}

		}

		auto* available_plots = ( steps % 2 == 0 ) ? &even_steps : &odd_steps;

		return available_plots->size();
	}

	std::vector<math::V2<int64_t>> get_neighbours( const math::V2<int64_t>& p, const Map& map )
	{
		const auto width = static_cast<int64_t>( map.map[0].length() );
		const auto height = static_cast<int64_t>( map.map.size() );

		std::vector<math::V2<int64_t>> neighbours = {};
		//cardinal directions
		constexpr math::V2<int64_t> cardinals[4] = { {0,1}, {0,-1}, {1, 0}, {-1,0} };
		for ( const auto dir : cardinals )
		{
			const math::V2<int64_t> n_p = p + dir;
			math::V2<int64_t> constrained_look_up = n_p;
			if ( constrained_look_up.x < 0 ) { constrained_look_up.x = ( width + ( constrained_look_up.x % width ) ) % width; }
			if ( constrained_look_up.x >= width ) { constrained_look_up.x = constrained_look_up.x % width; }
			if ( constrained_look_up.y < 0 ) { constrained_look_up.y = ( height + ( constrained_look_up.y % height ) ) % height; }
			if ( constrained_look_up.y >= height ) { constrained_look_up.y = constrained_look_up.y % height; }

			if ( map.map[constrained_look_up.y][constrained_look_up.x] != '#' )
			{
				neighbours.push_back( { n_p } );
			}
		}
		return neighbours;
	}

	//brute force over the repeating map, fine for small step counts but far too slow for PART_2_STEPS
	[[maybe_unused]] uint64_t count_plots_on_infinite_map( const Map& garden_map, const uint64_t steps )
	{
		//with each step append more targets onto the list of reachable plots
		//starting at start point add neighbour plots for each odd/even step the same plots previously visited become available
		//as well as additional plots one step further out

		//custom set comparitor
		struct custom_com
		{
			bool operator()( const math::V2<int64_t>& lhs, const math::V2<int64_t>& rhs ) const
			{
				if ( lhs == rhs ) { return false; }
				if ( lhs.x < rhs.x ) { return true; }
				if ( lhs.x == rhs.x && lhs.y < rhs.y ) { return true; }
				return false;
			}
		};

		std::map<math::V2<int64_t>, bool, custom_com> even_steps = { {garden_map.pos, false} };
		std::map<math::V2<int64_t>, bool, custom_com> odd_steps = {};


		for ( uint64_t i = 1; i <= steps; ++i )
		{
			auto* active_step = ( i % 2 == 0 ) ? &even_steps : &odd_steps;
			auto* non_active_step = ( i % 2 == 0 ) ? &odd_steps : &even_steps;

			for ( auto r_iter = non_active_step->rbegin(); r_iter != non_active_step->rend(); ++r_iter )
			{
				auto& p = ( *r_iter );
				if ( !p.second )
				{
					const std::vector<math::V2<int64_t>> neighbours = get_neighbours( p.first, garden_map );
					for ( auto& n : neighbours )
					{
						active_step->insert( std::make_pair( n, false ) );
					}
					p.second = true;
				}
			}

		}

		auto* available_plots = ( steps % 2 == 0 ) ? &even_steps : &odd_steps;

		return available_plots->size();
	}

	aoc::Unsolved part_2( const Map& )
	{
		//unfinished: count_plots_on_infinite_map can't reach PART_2_STEPS, see the notes at the end of the file
		return aoc::unsolved;
	}
}

AOC_DAY( 2023, 21, "Garden Plots", parse, part_1, part_2 )

/*
 *https://github.com/villuna/aoc23/wiki/A-Geometric-solution-to-advent-of-code-2023,-day-21
 * it is: p0 + n*(p1 - p0) + (n*(n-1)/2) * (p2 - p1)

where n = 26501365/131

26501365 are the steps to take and 131 is the total number of lines.

Eventually, we are solving a quadratic equation of the form ax^2 + bx + c

run the part 1 code for steps = 65, 196 and 327 and solve the equation to get the answer:

a := (polynomial[2] + polynomial[0] - 2*polynomial[1]) / 2
b := polynomial[1] - polynomial[0] - a c := polynomial[0]
n := total / len(lines)
result := ann + b*n + c
You will get the same result as with the equation on the top.*/
