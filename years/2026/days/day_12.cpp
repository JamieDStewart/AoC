//\==============================================================================
// Advent of code 2026 Day 12
// Question: https://adventofcode.com/2026/day/12
// Gist:  Unfathomable Workshop -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/math.h"
#include "aoc/util.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace
{
	// Exit masks are laid out 0xNESW
	enum Exit : uint8_t
	{
		None = 0x0,
		West = 0x1,
		South = 0x2,
		East = 0x4,
		North = 0x8,
		All = 0xF,
	};

	// Sides are indexed N, E, S, W so side i has the exit bit North >> i
	constexpr uint8_t side_count = 4;
	constexpr uint8_t side_bit( uint8_t side ) { return static_cast<uint8_t>( North >> side ); }

	constexpr uint8_t opposite_side( uint8_t side ) { return static_cast<uint8_t>( ( side + 2 ) % side_count ); }

	// One step towards each side, indexed N, E, S, W
	constexpr std::array<math::V2<int32_t>, side_count> side_steps{ { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } } };

	struct Room
	{
		char id{};
		std::vector<std::string> recursive_mode{};
		std::vector<std::string> mundane_mode{};
		// exits[entry]: 0xNESW mask of the sides reachable across the mundane map from that entry side
		std::array<uint8_t, side_count> exits{};
		// cost_to_next_entry[entry][exit]: steps across the mundane map plus the one step out into the next room's
		// entry cell, only set where exits[entry] has the exit bit
		std::array<std::array<uint32_t, side_count>, side_count> cost_to_next_entry{};
	};

	// BFS from the opening in the middle of each side of the mundane map to the other three openings
	void find_exits( Room& room )
	{
		const auto& map = room.mundane_mode;
		const int32_t height = static_cast<int32_t>( map.size() );
		const int32_t width = static_cast<int32_t>( map[0].size() );
		//All rooms have openings in their edges at the middle point
		const std::array<math::V2<int32_t>, side_count> openings{ { { width / 2, 0 }, { width - 1, height / 2 }, { width / 2, height - 1 }, { 0, height / 2 } } };

		auto is_open = [&]( math::V2<int32_t> p ) { return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height && map[p.y][p.x] != '#'; };

		for( uint8_t entry = 0; entry < side_count; ++entry )
		{
			const math::V2<int32_t> start = openings[entry];
			if( !is_open( start ) ) { continue; }

			std::vector<int32_t> distance( static_cast<size_t>( width * height ), -1 );
			std::queue<math::V2<int32_t>> open_queue;
			distance[start.y * width + start.x] = 0;
			open_queue.push( start );

			while( !open_queue.empty() )
			{
				const math::V2<int32_t> current = open_queue.front();
				open_queue.pop();
				const int32_t cost = distance[current.y * width + current.x];
				for( const math::V2<int32_t>& dir : side_steps )
				{
					const math::V2<int32_t> next{ current.x + dir.x, current.y + dir.y };
					if( !is_open( next ) || distance[next.y * width + next.x] >= 0 ) { continue; }
					distance[next.y * width + next.x] = cost + 1;
					open_queue.push( next );
				}
			}

			for( uint8_t exit = 0; exit < side_count; ++exit )
			{
				if( exit == entry ) { continue; }
				const math::V2<int32_t> end = openings[exit];
				const int32_t cost = distance[end.y * width + end.x];
				if( cost < 0 ) { continue; }
				room.exits[entry] |= side_bit( exit );
				room.cost_to_next_entry[entry][exit] = static_cast<uint32_t>( cost ) + 1;
			}
		}
	}

	using Input = std::map<char, Room>;

	Input parse( std::string_view text )
	{
		Input input;
		//the input iterates in three steps 0 is the key
		// step 1 is the recursive maze 
		// step 2 is the mundane each mode is sepatated by a blank line
		uint16_t iteration = 0;
		char map_key{};
		std::vector<std::string> recursive_map;
		std::vector<std::string> mundane_map;
		//store the room and work out the exits and costs when storing it -- probably required for both parts
		auto store_room = [&]()
		{
			Room room{ map_key, recursive_map, mundane_map };
			find_exits( room );
			input[map_key] = std::move( room );
		};
		//split text on line boundaries and strip any endline chars
		for ( std::string_view line : aoc::split( text, '\n' ) )
		{
			//strip any end of line chars
			if ( !line.empty() && line.back() == '\r' )	{ line.remove_suffix( 1 ); }

			if( line.empty() )
			{	
				++iteration;
				iteration %= 4; // there are two blank lines between maps
				if( iteration == 0 ) //back to the start so store what we have in input
				{
					store_room();
					recursive_map.clear();
					mundane_map.clear();
				}
				continue;
			}
			
			switch(iteration)
			{
				case 0:
				{
					//process map name
					map_key = line.at(line.find_last_of("\"")-1);
					break;
				}
				case 1:
				{
					//read in the map line by line
					recursive_map.emplace_back(line);
					break;
				}
				case 2:
				{
					mundane_map.emplace_back(line);
					break;
				}
			}
		}
		store_room();
		return input;
	}

	//Starting in room 'T' from instructions
	constexpr char workshop_room = 'T';

	struct Step_State
	{
		uint64_t cost;
		math::V2<int32_t> room;
		uint8_t entry;

		bool operator>( const Step_State& r ) const { return cost > r.cost; }
	};

	// How a room crosses at one level of expansion. Level 0 is its mundane map; level k is its recursive grid of
	// level k - 1 blocks. Only the middle opening of each side of a block links to another of its openings, so a
	// block crosses like a single room.
	struct Block
	{
		// exits[entry]: 0xNESW mask of the sides reachable from that entry side
		std::array<uint8_t, side_count> exits{};
		// cost_to_next_entry[entry][exit]: steps across the block plus the one step out into the next block's
		// entry cell, only set where exits[entry] has the exit bit
		std::array<std::array<uint64_t, side_count>, side_count> cost_to_next_entry{};
	};

	using Level = std::map<char, Block>;
	// From the input -- each recursive maze enters and exits from the middle of one of it's side 
	// so while there may be multiple entry points only one is ever used.
	std::array<math::V2<int32_t>, side_count> side_middles( int32_t size )
	{
		const int32_t mid = size / 2;
		return { { { mid, 0 }, { size - 1, mid }, { mid, size - 1 }, { 0, mid } } };
	}

	// Dijkstra over (block, entry side) across a the grid of blocks, from one block entered through one side.
	// Returns the cost of leaving the grid through the middle of each side, including the step out, or UINT64_MAX if it fails to exit	
	std::array<uint64_t, side_count> cross( const std::vector<const Block*>& grid, int32_t size, math::V2<int32_t> start, uint8_t start_entry )
	{
		const std::array<math::V2<int32_t>, side_count> middles = side_middles( size );
		std::array<uint64_t, side_count> leave;
		leave.fill( UINT64_MAX );

		std::vector<uint64_t> best( grid.size() * side_count, UINT64_MAX );
		std::priority_queue<Step_State, std::vector<Step_State>, std::greater<>> open_queue;
		best[( start.y * size + start.x ) * side_count + start_entry] = 0;
		open_queue.push( { 0, start, start_entry } );

		while( !open_queue.empty() )
		{
			const Step_State current = open_queue.top();
			open_queue.pop();
			if( current.cost > best[( current.room.y * size + current.room.x ) * side_count + current.entry] ) { continue; }

			const Block& block = *grid[current.room.y * size + current.room.x];
			for( uint8_t exit = 0; exit < side_count; ++exit )
			{
				if( !( block.exits[current.entry] & side_bit( exit ) ) ) { continue; }
				const uint64_t cost = current.cost + block.cost_to_next_entry[current.entry][exit];

				const math::V2<int32_t> next{ current.room.x + side_steps[exit].x, current.room.y + side_steps[exit].y };
				if( next.x < 0 || next.x >= size || next.y < 0 || next.y >= size )
				{
					if( current.room.x == middles[exit].x && current.room.y == middles[exit].y )
					{
						leave[exit] = std::min( leave[exit], cost );
					}
					continue;
				}

				const uint8_t entry = opposite_side( exit );
				uint64_t& next_best = best[( next.y * size + next.x ) * side_count + entry];
				if( cost >= next_best ) { continue; }
				next_best = cost;
				open_queue.push( { cost, next, entry } );
			}
		}
		return leave;
	}

	// Builds each room's block one level at a time, from the mundane maps up to the workshop's level, then crosses
	// the workshop from the middle of its west side to the middle of its east side
	uint64_t fewest_steps( const Input& input, uint32_t expansions )
	{
		Level level;
		for( const auto& [name, room] : input )
		{
			Block& block = level[name];
			block.exits = room.exits;
			for( uint8_t entry = 0; entry < side_count; ++entry )
			{
				for( uint8_t exit = 0; exit < side_count; ++exit )
				{
					block.cost_to_next_entry[entry][exit] = room.cost_to_next_entry[entry][exit];
				}
			}
		}

		for( uint32_t depth = 0; depth <= expansions; ++depth )
		{
			Level next_level;
			for( const auto& [name, room] : input )
			{
				const int32_t size = static_cast<int32_t>( room.recursive_mode.size() );
				std::vector<const Block*> grid;
				grid.reserve( static_cast<size_t>( size * size ) );
				for( const std::string& row : room.recursive_mode )
				{
					for( char child : row )
					{
						grid.push_back( &level.at( child ) );
					}
				}

				const std::array<math::V2<int32_t>, side_count> middles = side_middles( size );
				Block& block = next_level[name];
				for( uint8_t entry = 0; entry < side_count; ++entry )
				{
					const std::array<uint64_t, side_count> leave = cross( grid, size, middles[entry], entry );
					for( uint8_t exit = 0; exit < side_count; ++exit )
					{
						if( exit == entry || leave[exit] == UINT64_MAX ) { continue; }
						block.exits[entry] |= side_bit( exit );
						block.cost_to_next_entry[entry][exit] = leave[exit];
					}
				}
			}
			level = std::move( next_level );
		}

		constexpr uint8_t east = 1, west = 3;
		const Block& workshop = level.at( workshop_room );
		if( !( workshop.exits[west] & side_bit( east ) ) ) { return UINT64_MAX; }
		// subtract one from the cost as we don't step out of the maze block.
		return workshop.cost_to_next_entry[west][east] - 1;
	}


	uint64_t part_1( const Input& input )
	{
		return fewest_steps( input, 8 );
	}

	std::string part_2( const Input& input )
	{
		(void)input;
		return "The End!";
	}
}

AOC_DAY( 2026, 12, "Unfathomable Workshop", parse, part_1, part_2 )
