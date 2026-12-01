//\==============================================================================
// Advent of code 2024 Day 14
// Question: https://adventofcode.com/2024/day/14
// Gist:  Restroom Redoubt - Robots wrap around a 101x103 grid (11x7 for the example); count them per quadrant, then find the Christmas tree frame.
// Input data: Each line is "p=0,4 v=3,-3" p is position, v is velocity
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
	struct Robot
	{
		std::pair<int32_t, int32_t> position{ 0, 0 };
		std::pair<int32_t, int32_t> velocity{ 0, 0 };
	};

	struct Input
	{
		std::vector<Robot> robots;
		int32_t map_width;
		int32_t map_height;
	};

	//the puzzle gives the example a smaller room than the real one
	constexpr int32_t puzzle_map_width = 101;
	constexpr int32_t puzzle_map_height = 103;
	constexpr int32_t sample_map_width = 11;
	constexpr int32_t sample_map_height = 7;

	// Every signed integer in the line, in order (the C# used the regex (-?\d+)).
	std::vector<int32_t> matches( std::string_view line )
	{
		std::vector<int32_t> values;
		size_t start = line.find_first_of( "-0123456789" );
		while ( start != std::string_view::npos )
		{
			size_t end = line.find_first_not_of( "0123456789", start + 1 );
			if ( end == std::string_view::npos )
			{
				end = line.size();
			}
			values.push_back( aoc::to_number<int32_t>( line.substr( start, end - start ) ) );
			start = line.find_first_of( "-0123456789", end );
		}
		return values;
	}

	Input parse( std::string_view text, const aoc::InputKind kind )
	{
		const bool is_sample = kind == aoc::InputKind::sample;
		Input input{ {}, is_sample ? sample_map_width : puzzle_map_width, is_sample ? sample_map_height : puzzle_map_height };
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//get the positive or negative integer values from the line
			const auto m = matches( line );
			input.robots.push_back( { { m[0], m[1] }, { m[2], m[3] } } );
		}
		return input;
	}

	int64_t part_1( const Input& input )
	{
		const int32_t map_width = input.map_width;
		const int32_t map_height = input.map_height;
		int64_t quadrant_1 = 0;
		int64_t quadrant_2 = 0;
		int64_t quadrant_3 = 0;
		int64_t quadrant_4 = 0;
		const int32_t half_width = map_width / 2;
		const int32_t half_height = map_height / 2;
		for ( const auto& robot : input.robots )
		{
			//100 seconds of iteration
			constexpr int32_t cycles = 100;
			int32_t x = ( robot.position.first + ( robot.velocity.first * cycles ) ) % map_width;
			int32_t y = ( robot.position.second + ( robot.velocity.second * cycles ) ) % map_height;

			//adjust if heading in negative direction
			if ( x < 0 ) { x = map_width + x; } if ( y < 0 ) { y = map_height + y; }

			if ( x < half_width && y < half_height ) { quadrant_1++; }
			if ( x > half_width && y < half_height ) { quadrant_2++; }
			if ( x < half_width && y > half_height ) { quadrant_3++; }
			if ( x > half_width && y > half_height ) { quadrant_4++; }
		}

		const int64_t part_1_total = quadrant_1 * quadrant_2 * quadrant_3 * quadrant_4;
		return part_1_total;
	}

	struct PairHash
	{
		size_t operator()( const std::pair<int32_t, int32_t>& p ) const
		{
			return std::hash<int64_t>{}( ( static_cast<int64_t>( p.first ) << 32 ) ^ static_cast<uint32_t>( p.second ) );
		}
	};

	int64_t part_2( const Input& input )
	{
		const int32_t map_width = input.map_width;
		const int32_t map_height = input.map_height;
		// The robots move every frame, so work on a copy.
		std::vector<Robot> robots = input.robots;
		int64_t part_2_total = 0;
		size_t most_seen = 0;
		//When the christmas tree is visible this requires the most number of robots to be visible
		std::unordered_set<std::pair<int32_t, int32_t>, PairHash> positions;
		//take the highest number of different frames as mapWidth * mapHeight
		//After frames width*height all robots are back in their starting positions
		for ( int64_t c = 1; c <= static_cast<int64_t>( map_height ) * map_width; ++c )
		{
			//create a grid for the robots
			for ( auto& robot : robots )
			{
				int32_t x = ( robot.position.first + robot.velocity.first ) % map_width;
				int32_t y = ( robot.position.second + robot.velocity.second ) % map_height;
				//adjust if heading in negative direction
				if ( x < 0 ) { x = map_width + x; }
				if ( y < 0 ) { y = map_height + y; }

				robot.position.first = x;
				robot.position.second = y;
				positions.insert( { x, y } );
			}

			const size_t total_shown = positions.size();
			if ( total_shown > most_seen )
			{
				most_seen = total_shown;
				part_2_total = c;
			}
			positions.clear();
			if ( total_shown == robots.size() ) break;
		}

		return part_2_total;
	}
}

AOC_DAY( 2024, 14, "Restroom Redoubt", parse, part_1, part_2 )
