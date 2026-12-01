//\==============================================================================
// Advent of code 2023 Day 18
// Question: https://adventofcode.com/2023/day/18
// Gist:  Diggin' a Lava Pit! - Dig out a trench from coordinates and fill it in
// Input data: Coordinates to dig
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <numeric>
#include <string>
#include <vector>

namespace
{
	struct V2
	{
		int64_t x;
		int64_t y;
		bool operator ==( const V2& r ) const
		{
			return ( x == r.x && y == r.y );
		}

		V2& operator +=( const V2& r )
		{
			x += r.x; y += r.y;
			return *this;
		}

		V2 operator *( const int64_t s ) const
		{
			return { x * s, y * s };
		}
	};

	struct Instruction
	{
		V2 direction;
		int64_t distance;
		std::string color;
	};

	V2 get_direction( const char c )
	{
		switch ( c )
		{
		case 'U': case '3': return {0, 1};
		case 'D': case '1': return {0, -1};
		case 'L': case '2': return {-1, 0};
		default: return { 1, 0 };
		}
	}

	std::vector<Instruction> parse( std::string_view text )
	{
		std::vector<Instruction> instructions = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//read first character convert to direction
			const V2 direction = get_direction( line[0] );
			const std::size_t brace_pos = line.find_first_of( '(' );
			const auto distance = aoc::to_number<int64_t>( line.substr( 2, brace_pos - 2 ) );
			std::string color( line.substr( brace_pos + 2, 6 ) );
			instructions.push_back( { direction, distance, color } );
		}
		return instructions;
	}

	uint64_t shoelace( const std::vector<V2>& vertices )
	{
		int64_t left = {}; int64_t right = {};
		for ( size_t i = 0; i < vertices.size() - 1; ++i )
		{
			left += vertices[i].x * vertices[i + 1].y;
			right += vertices[i].y * vertices[i + 1].x;
		}
		return std::abs( left - right ) >> 1;
	}

	uint64_t part_1( const std::vector<Instruction>& instructions )
	{
		//work out the volume of a shape from it's vertices
		V2 pos = { 0,0 };
		std::vector<V2> vertices = { 1, pos };
		for ( const auto& [direction, distance, color] : instructions )
		{
			pos += ( direction * distance );
			vertices.push_back( pos );
		}
		//make sure start and end points are the same
		if ( vertices[0] != vertices[vertices.size() - 1] )
		{
			vertices.push_back( vertices[0] );
		}
		const uint64_t perimeter = std::accumulate( instructions.begin(), instructions.end(), uint64_t{ 0 }, []( uint64_t total, const Instruction& i )
													{
														return total += static_cast<uint64_t>( i.distance );
													} );

		return shoelace( vertices ) + perimeter / 2 + 1;
	}

	uint64_t part_2( const std::vector<Instruction>& instructions )
	{
		//instructions were wrong as elves are, well.... elves.
		//convert colour parameter of instructions to dig code first 5 values are distance to dig, last digit is direction
		std::vector<Instruction> decoded_instructions = {};
		for ( const auto& [direction, distance, color] : instructions )
		{
			int64_t decoded_distance = {};
			std::from_chars( color.data(), color.data() + color.length() - 1, decoded_distance, 16 );
			const V2 decoded_dir = get_direction( color[color.length() - 1] );
			decoded_instructions.push_back( { decoded_dir, decoded_distance, color } );
		}
		//work out the volume of a shape from it's vertices
		V2 pos = { 0,0 };
		std::vector<V2> vertices = { 1, pos };
		for ( const auto& [direction, distance, color] : decoded_instructions )
		{
			pos += ( direction * distance );
			vertices.push_back( pos );
		}
		//make sure start and end points are the same
		if ( vertices[0] != vertices[vertices.size() - 1] )
		{
			vertices.push_back( vertices[0] );
		}
		const uint64_t perimeter = std::accumulate( decoded_instructions.begin(), decoded_instructions.end(), uint64_t{ 0 }, []( uint64_t total, const Instruction& i )
													{
														return total += static_cast<uint64_t>( i.distance );
													} );

		return shoelace( vertices ) + perimeter / 2 + 1;
	}
}

AOC_DAY( 2023, 18, "Diggin' a Lava Pit!", parse, part_1, part_2 )
