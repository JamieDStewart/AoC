//\==============================================================================
// Advent of code 2022 Day 9
// Question: https://adventofcode.com/2022/day/9
// Gist:  Rope Bridge - Head and tail of a moving rope, work out which unique positions the tail visits
// Input data: Rope head movement directions in the form of D 10 where D is one of the four cardinal directions
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <cstdlib>
#include <set>
#include <utility>
#include <vector>

namespace
{
	struct vec2
	{
		int32_t x = 0;
		int32_t y = 0;

		bool operator == ( const vec2& rhs ) const
		{
			return ( x == rhs.x && y == rhs.y );
		}

		bool operator != ( const vec2& rhs ) const
		{
			return ( x != rhs.x || y != rhs.y );
		}

		vec2 operator +( const vec2& rhs ) const
		{
			return { x + rhs.x, y + rhs.y };
		}

		vec2 operator +=( const vec2& rhs )
		{
			*this = *this + rhs;
			return *this;
		}

		vec2 operator -( const vec2& rhs ) const
		{
			return { x - rhs.x, y - rhs.y };
		}
	};

	struct command_line
	{
		char command;
		int32_t count;
	};

	vec2 get_direction( const char command )
	{
		//possible commands
		constexpr char up = 'U';
		constexpr char down = 'D';
		constexpr char left = 'L';
		constexpr char right = 'R';

		switch ( command )
		{
		case up:
			{
				return { 0, 1 };
			}
		case down:
			{
				return { 0, -1 };
			}
		case left:
			{
				return { -1,0 };
			}
		case right:
			{
				return { 1,0 };
			}
		default:
			return { 0,0 };
		}
	}

	void move_rope( vec2 direction, std::vector<vec2>& rope, std::set<std::pair<int32_t, int32_t>>& tail_visited_locations )
	{
		*( rope.begin() ) += direction;
		for ( auto iter = rope.begin() + 1; iter != rope.end(); ++iter )
		{
			const vec2 distance = ( *( iter - 1 ) ) - ( *iter );
			//if the distance is greater than 1 in a direction then move the tail in that direction
			if ( abs( distance.x ) > 1 || abs( distance.y ) > 1 )
			{
				if ( distance.x ) { ( *iter ).x += ( distance.x < 0 ) ? -1 : 1; }
				if ( distance.y ) { ( *iter ).y += ( distance.y < 0 ) ? -1 : 1; }
				//tail has moved add now position to
			}
		}
		tail_visited_locations.insert( { ( *( rope.end() - 1 ) ).x, ( *( rope.end() - 1 ) ).y } );
	}

	// Moves a rope of the given number of segments through every command, returning how many positions the tail visited.
	size_t count_tail_positions( const std::vector<command_line>& commands, const size_t rope_length )
	{
		std::vector<vec2> rope( rope_length );
		std::set<std::pair<int32_t, int32_t>> tail_visited_locations;
		tail_visited_locations.insert( { rope[rope.size() - 1].x, rope[rope.size() - 1].y } );
		for ( const command_line& line : commands )
		{
			const vec2 direction = get_direction( line.command );
			for ( int32_t i = 0; i < line.count; ++i )
			{
				move_rope( direction, rope, tail_visited_locations );
			}
		}
		return tail_visited_locations.size();
	}

	std::vector<command_line> parse( std::string_view text )
	{
		std::vector<command_line> commands;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//lines take the form of 'D' 'C' where D is direction and C is count
			const char command = line[0];
			const int32_t count = aoc::to_number<int32_t>( line.substr( line.find_last_of( ' ' ) + 1 ) );
			commands.push_back( { command, count } );
		}
		return commands;
	}

	size_t part_1( const std::vector<command_line>& input )
	{
		//Part 1 rope with two segments a head and a tail
		return count_tail_positions( input, 2 );
	}

	size_t part_2( const std::vector<command_line>& input )
	{
		return count_tail_positions( input, 10 );
	}
}

AOC_DAY( 2022, 9, "Rope Bridge", parse, part_1, part_2 )
