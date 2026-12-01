//\==============================================================================
// Advent of code 2024 Day 6
// Question: https://adventofcode.com/2024/day/6
// Gist:  Guard Gallivant - Walk a guard around a map, turning right at each obstacle.
//        Count the tiles visited, then the single obstacles that would trap the guard in a loop.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <set>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
	struct MapData
	{
		std::unordered_map<int32_t, std::vector<int32_t>> x_obstacles{};
		std::unordered_map<int32_t, std::vector<int32_t>> y_obstacles{};

		int32_t map_width = 0;
		int32_t map_height = 0;

		int32_t start_x = 0;
		int32_t start_y = 0;
	};

	//Input is a map of  '.' and '#' with '^' as the starting location
	//Only cardinal travel directions are allowed, keep two dictionaries of (x, set<y>) and (y, <set<x>)
	//keep two vars for the location of the grid size and the player location
	MapData parse( std::string_view text )
	{
		MapData md = {};
		int32_t y = 0;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			md.map_width = static_cast<int32_t>( line.length() );
			md.y_obstacles.emplace( y, std::vector<int32_t>{} );
			for ( int32_t x = 0; x < static_cast<int32_t>( line.length() ); ++x )
			{
				if ( !md.x_obstacles.contains( x ) )
				{
					md.x_obstacles.emplace( x, std::vector<int32_t>{} );
				}
				if ( line[x] == '#' )
				{
					md.x_obstacles[x].push_back( y );
					md.y_obstacles[y].push_back( x );
				}
				else if ( line[x] == '^' )
				{
					md.start_x = x;
					md.start_y = y;
				}
			}
			++y;
		}

		md.map_height = y;
		return md;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr Direction directions[] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };

	using Tile = std::pair<int32_t, int32_t>;

	// The tiles the guard visits, in the order first visited (C# HashSet insertion order).
	struct VisitedTiles
	{
		std::vector<Tile> order{};
		std::set<Tile> seen{};

		void add( const Tile& tile )
		{
			if ( seen.insert( tile ).second )
			{
				order.push_back( tile );
			}
		}
	};

	int32_t get_distance_to_nearest_obstacle( const MapData& md, const int32_t x, const int32_t y, const int32_t dir )
	{
		//choose the right list
		const auto* obs = &md.x_obstacles;
		auto key = x;
		auto val = y;
		auto map_size = md.map_width;
		if ( dir == 1 || dir == 3 )
		{
			obs = &md.y_obstacles;
			key = y;
			val = x;
			map_size = md.map_height;
		}

		const std::vector<int32_t>& obstacle_list = obs->at( key );
		if ( dir == 0 || dir == 3 )
		{
			int32_t last = -1;
			for ( const int32_t v : obstacle_list )
			{
				if ( v < val )
				{
					last = v;
				}
			}
			return val - last - 1;
		}
		int32_t first = map_size;
		for ( const int32_t v : obstacle_list )
		{
			if ( v > val )
			{
				first = v;
				break;
			}
		}
		return first - val - 1;
	}

	VisitedTiles walk_guard( const MapData& md )
	{
		VisitedTiles visited_tiles = {};
		auto px = md.start_x;
		auto py = md.start_y;
		auto di = 0;

		visited_tiles.add( { px, py } );
		while ( px > 0 && px < md.map_width - 1 && py > 0 && py < md.map_height - 1 )
		{
			const int32_t distance_to_obstacle = get_distance_to_nearest_obstacle( md, px, py, di );
			//move the player in direction until they hit an obstacle, then turn right
			for ( auto i = 0; i < distance_to_obstacle; ++i )
			{
				px += directions[di].x;
				py += directions[di].y;
				visited_tiles.add( { px, py } );
			}
			di = ( di + 1 ) % 4;
		}
		return visited_tiles;
	}

	int64_t part_1( const MapData& md )
	{
		//add last overlap point
		return static_cast<int64_t>( walk_guard( md ).order.size() );
	}

	int64_t part_2( const MapData& input )
	{
		MapData md = input;
		const VisitedTiles visited_tiles = walk_guard( md );

		//add in a blocker at indexes in the has set and see if a loop is present in the new map
		auto count = 0;
		Tile previous_tile{ 0, 0 };
		for ( const Tile& location : visited_tiles.order )
		{
			//skip first tuple
			if ( location.first == md.start_x && location.second == md.start_y )
			{
				previous_tile = location;
				continue;
			}
			//add an item to the map.
			std::vector<int32_t>& x_list = md.x_obstacles.at( location.first );
			x_list.push_back( location.second );
			std::ranges::sort( x_list );

			std::vector<int32_t>& y_list = md.y_obstacles.at( location.second );
			y_list.push_back( location.first );
			std::ranges::sort( y_list );

			//move the elf around the map again, but this time the tuple stores direction
			//get the starting position from the previous location on the map and work out the direction from that tile to the current location
			auto px = previous_tile.first;
			auto py = previous_tile.second;
			auto di = 0;
			//work out previous direction
			const auto previous_x_dir = location.first - previous_tile.first;
			if ( previous_x_dir != 0 )
			{
				di = previous_x_dir < 0 ? 3 : 1;
			}
			else
			{
				const auto previous_y_dir = location.second - previous_tile.second;
				if ( previous_y_dir != 0 )
				{
					di = previous_y_dir < 0 ? 0 : 2;
				}
			}
			previous_tile = location;

			std::set<std::tuple<int32_t, int32_t, int32_t>> re_visited{};

			while ( px > 0 && px < md.map_width - 1 && py > 0 && py < md.map_height - 1 )
			{
				const int32_t distance_to_obstacle = get_distance_to_nearest_obstacle( md, px, py, di );
				//move the player in direction until they hit an obstacle, then turn right
				px += directions[di].x * distance_to_obstacle;
				py += directions[di].y * distance_to_obstacle;
				if ( !re_visited.insert( { px, py, di } ).second )
				{
					++count;
					break;
				}
				di = ( di + 1 ) % 4;
			}

			//remove the obstacle from the map
			x_list.erase( std::ranges::find( x_list, location.second ) );
			y_list.erase( std::ranges::find( y_list, location.first ) );
		}
		return count;
	}
}

AOC_DAY( 2024, 6, "Guard Gallivant", parse, part_1, part_2 )
