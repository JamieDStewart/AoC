//\==============================================================================
// Advent of code 2024 Day 18
// Question: https://adventofcode.com/2024/day/18
// Gist:  RAM Run - Find a way across a 71x71 grid (7x7 for the example) as bytes fall into it, then the first byte that cuts the exit off.
// Input data: One "x,y" falling byte position per line
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <array>
#include <cstdint>
#include <format>
#include <queue>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::pair<int32_t, int32_t>> bytes;
		int32_t grid_size;
		size_t byte_count_part_1;
	};

	//the puzzle gives the example a smaller grid and fewer fallen bytes than the real one
	constexpr int32_t puzzle_grid_size = 71;
	constexpr size_t puzzle_byte_count_part_1 = 1024;
	constexpr int32_t sample_grid_size = 7;
	constexpr size_t sample_byte_count_part_1 = 12;

	// Lines as a line reader returns them: '\r' dropped, empty lines kept, no extra line after a final newline.
	std::vector<std::string_view> read_lines( std::string_view text )
	{
		std::vector<std::string_view> result = aoc::split( text, '\n' );
		if ( !result.empty() && result.back().empty() )
		{
			result.pop_back();
		}
		for ( auto& line : result )
		{
			if ( !line.empty() && line.back() == '\r' )
			{
				line.remove_suffix( 1 );
			}
		}
		return result;
	}

	Input parse( std::string_view text, const aoc::InputKind kind )
	{
		const bool is_sample = kind == aoc::InputKind::sample;
		Input input{ {}, is_sample ? sample_grid_size : puzzle_grid_size, is_sample ? sample_byte_count_part_1 : puzzle_byte_count_part_1 };
		for ( const std::string_view line : read_lines( text ) )
		{
			//Process reading in the falling bytes
			const auto coordinates = aoc::split( line, ',' );
			input.bytes.emplace_back( aoc::to_number<int32_t>( coordinates.at( 0 ) ), aoc::to_number<int32_t>( coordinates.at( 1 ) ) );
		}
		return input;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr std::array<Direction, 4> directions{ { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } } };

	using Map = std::vector<std::string>;

	std::vector<std::pair<int32_t, int32_t>> get_neighbours( const Map& map, const std::pair<int32_t, int32_t> point )
	{
		std::vector<std::pair<int32_t, int32_t>> neighbours;
		for ( const auto& d : directions )
		{
			const int32_t nx = point.first + d.x;
			const int32_t ny = point.second + d.y;

			if ( nx >= 0 && nx < static_cast<int32_t>( map[0].size() ) &&
				ny >= 0 && ny < static_cast<int32_t>( map.size() ) )
				//next point inside map boundary and not wall
				if ( map[ny][nx] != '#' )
					//next point is valid
					neighbours.emplace_back( nx, ny );
		}

		return neighbours;
	}

	// Walks from the top left to the bottom right with byte_count bytes fallen. Returns 0 when there is no way through.
	int64_t solve( const Input& input, const size_t byte_count )
	{
		const auto& bytes = input.bytes;
		const int32_t grid_size = input.grid_size;
		//construct the empty_map
		Map map( grid_size, std::string( grid_size, '.' ) );
		//populate the map with x number of memory blocks
		for ( size_t i = 0; i < byte_count; ++i )
		{
			const auto [x, y] = bytes.at( i );
			map[y][x] = '#';
		}

		int64_t total_cost = 0;
		//tuple is x, y, cost
		struct OpenNode
		{
			int32_t x;
			int32_t y;
			int32_t cost;
		};
		//breadth first, so the first time we reach the end is along a shortest path
		std::queue<OpenNode> open_list;
		open_list.push( { 0, 0, 0 } );
		//a tile is marked when it's queued, so each tile is queued once
		std::vector<bool> visited( static_cast<size_t>( grid_size * grid_size ), false );
		visited[0] = true;
		const std::pair<int32_t, int32_t> end_point{ grid_size - 1, grid_size - 1 };
		while ( !open_list.empty() )
		{
			//walk the maze
			const OpenNode o = open_list.front();
			open_list.pop();
			const std::pair<int32_t, int32_t> current_pos{ o.x, o.y };
			if ( current_pos == end_point ) //we have made it to the destination
			{
				total_cost = o.cost;
				break;
			}

			const auto neighbours = get_neighbours( map, { o.x, o.y } );
			for ( const auto& n : neighbours )
				if ( const size_t index = static_cast<size_t>( n.second * grid_size + n.first ); !visited[index] ) //if we haven't been to this neighbour already
				{
					visited[index] = true;
					const int32_t cost = 1 + o.cost;
					//add to the open list
					open_list.push( { n.first, n.second, cost } );
				}
		}
		return total_cost;
	}

	int64_t part_1( const Input& input )
	{
		return solve( input, input.byte_count_part_1 );
	}

	std::string part_2( const Input& input )
	{
		const auto& bytes = input.bytes;
		size_t head = input.byte_count_part_1;
		size_t tail = bytes.size();

		while ( tail - head > 1 )
		{
			//find the mid point and fill the map
			const size_t mid = head + ( tail - head ) / 2;

			if ( solve( input, mid ) == 0 ) //attempt to solve if it failed then move end
			{
				tail = mid;
			}
			else //move head
			{
				head = mid;
			}
		}
		const auto [x, y] = bytes.at( head );
		return std::format( "{},{}", x, y );
	}
}

AOC_DAY( 2024, 18, "RAM Run", parse, part_1, part_2 )
