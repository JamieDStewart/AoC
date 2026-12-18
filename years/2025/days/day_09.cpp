//\==============================================================================
// Advent of code 2025 Day 9
// Question: https://adventofcode.com/2025/day/9
// Gist:  Movie Theater -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/math.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	using V2 = math::V2<int32_t>;
	using Input = std::vector<V2>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto parts = aoc::split( line, ',' );
			input.push_back( { aoc::to_number<int32_t>( parts[0] ), aoc::to_number<int32_t>( parts[1] ) } );
		}
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		//This is the largest rectangle that can be made from the coordinates of the input vectors manhattan distance
		uint64_t largest_rectangle{};
		for( std::size_t i = 0; i < input.size(); ++i )
		{
			for( std::size_t j = i + 1; j < input.size(); ++j )
			{
				const int64_t width = std::abs( static_cast<int64_t>( input[j].x ) - input[i].x ) + 1;
				const int64_t height = std::abs( static_cast<int64_t>( input[j].y ) - input[i].y ) + 1;
				largest_rectangle = std::max( largest_rectangle, static_cast<uint64_t>( width * height ) );
			}
		}
		return largest_rectangle;
	}

	struct Rect
	{
		int32_t min_x;
		int32_t max_x;
		int32_t min_y;
		int32_t max_y;
	};

	Rect make_rect( const V2& a, const V2& b )
	{
		return { std::min( a.x, b.x ), std::max( a.x, b.x ), std::min( a.y, b.y ), std::max( a.y, b.y ) };
	}

	// An edge lying along the rectangle's border is fine (border tiles are red/green);
	// only an edge reaching strictly inside means part of the rectangle is outside.
	bool edge_crosses_rect( const Input& input, const Rect& rect )
	{
		const std::size_t len = input.size();
		for( std::size_t e = 0; e < len; ++e )
		{
			const V2& p = input[e];
			const V2& q = input[( e + 1 ) % len];
			//make edge p - q works as all rectangles are axis aligned. 
			if( std::max( p.x, q.x ) > rect.min_x && std::min( p.x, q.x ) < rect.max_x &&
				std::max( p.y, q.y ) > rect.min_y && std::min( p.y, q.y ) < rect.max_y )
			{
				return true;
			}
		}
		return false;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t largest_rectangle{};
		const std::size_t len = input.size();
		for( std::size_t i = 0; i < len; ++i )
		{
			for( std::size_t j = i + 1; j < len; ++j )
			{
				const Rect rect = make_rect( input[i], input[j] );
				const int64_t width = static_cast<int64_t>( rect.max_x ) - rect.min_x + 1;
				const int64_t height = static_cast<int64_t>( rect.max_y ) - rect.min_y + 1;
				const uint64_t area = static_cast<uint64_t>( width * height );
				//if any edges of the larger shape cross the edges of teh rectangle then it's invalid as some of the points covered will be outside the shape
				if( area <= largest_rectangle || edge_crosses_rect( input, rect ) )
				{
					continue;
				}
				largest_rectangle = area;
			}
		}
		return largest_rectangle;
	}
}

AOC_DAY( 2025, 9, "Movie Theater", parse, part_1, part_2 )
