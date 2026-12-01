//\==============================================================================
// Advent of code 2024 Day 16
// Question: https://adventofcode.com/2024/day/16
// Gist:  Reindeer Maze - Dijkstra through a maze where a step costs 1 and a turn costs 1000, then count every tile on a best path.
// Input data: The maze, with S the start and E the end
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::string> map;
		std::pair<int32_t, int32_t> start_point{ 0, 0 };
		std::pair<int32_t, int32_t> end_point{ 0, 0 };
	};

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

	Input parse( std::string_view text )
	{
		Input input;
		int32_t y_pos = 0;
		for ( const std::string_view line : read_lines( text ) )
		{
			//Process reading in the map data
			if ( const size_t i = line.find( 'S' ); i != std::string_view::npos )
			{
				input.start_point = { static_cast<int32_t>( i ), y_pos };
			}

			if ( const size_t i = line.find( 'E' ); i != std::string_view::npos )
			{
				input.end_point = { static_cast<int32_t>( i ), y_pos };
			}

			input.map.emplace_back( line );
			++y_pos;
		}
		return input;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr std::array<Direction, 4> directions{ { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } } };

	std::vector<std::pair<int32_t, int32_t>> get_neighbours( const Input& input, const std::pair<int32_t, int32_t> point )
	{
		std::vector<std::pair<int32_t, int32_t>> neighbours;
		for ( const auto& d : directions )
		{
			const int32_t nx = point.first + d.x;
			const int32_t ny = point.second + d.y;

			if ( nx >= 0 && nx < static_cast<int32_t>( input.map[0].size() ) &&
				ny >= 0 && ny < static_cast<int32_t>( input.map.size() ) )
				//next point inside map boundary and not wall
				if ( input.map[ny][nx] != '#' )
					//next point is valid
					neighbours.emplace_back( nx, ny );
		}

		return neighbours;
	}


	struct OpenNode
	{
		int32_t x;
		int32_t y;
		int32_t cost;
		int32_t parent_x;
		int32_t parent_y;
	};

	struct Visited
	{
		int32_t x;
		int32_t y;
		int32_t cost;
	};

	// Part 1's search. Returns every visited tile with its cost, end tile first.
	std::vector<Visited> find_path( const Input& input )
	{
		//This is pretty much dijkstra's algo cost per tile are 1000 per directional change and 1 per step
		Direction current_dir = directions[1];
		//tuple is x, y, cost, parentX, parentY
		std::vector<OpenNode> open_list{ { input.start_point.first, input.start_point.second, 0, -1, -1 } };
		std::vector<std::pair<int32_t, int32_t>> closed_list; //to improve speed of detecting an item has been visited use this close list

		std::vector<Visited> visited_list;

		while ( !open_list.empty() )
		{
			//walk the maze
			const OpenNode o = open_list[0];
			const std::pair<int32_t, int32_t> current_pos{ o.x, o.y };
			if ( current_pos == input.end_point ) //we have made it to the destination
			{
				visited_list.push_back( { o.x, o.y, o.cost } );
				closed_list.emplace_back( o.x, o.y );
				break;
			}

			if ( o.parent_x != -1 ) current_dir = Direction{ o.x - o.parent_x, o.y - o.parent_y };
			const auto neighbours = get_neighbours( input, { open_list[0].x, open_list[0].y } );
			for ( const auto& n : neighbours )
				if ( std::find( closed_list.begin(), closed_list.end(), n ) == closed_list.end() ) //if we haven't been to this neighbour already
				{
					//get the cost of each neighbour based off direction
					//cost of moving 1 step is 1 + distance to end
					int32_t cost = 1 + o.cost;
					//Add the direction to the cost
					const Direction n_dir{ n.first - o.x, n.second - o.y };
					const int32_t dir_compound = n_dir.x * current_dir.x + n_dir.y * current_dir.y;
					if ( dir_compound == 0 ) cost += 1000; //1 turn

					if ( dir_compound == -1 ) cost += 2000; //2 turns

					//find in open list
					bool located = false;
					for ( size_t i = 1; i < open_list.size(); ++i )
					{
						const std::pair<int32_t, int32_t> opos{ open_list[i].x, open_list[i].y };
						if ( opos == n )
						{
							located = true;
							if ( cost < open_list[i].cost )
							{
								open_list.erase( open_list.begin() + static_cast<ptrdiff_t>( i ) );
								//add to the open list
								open_list.push_back( { n.first, n.second, cost, o.x, o.y } );
								break;
							}
						}
					}

					if ( located == false )
						//add to the open list
						open_list.push_back( { n.first, n.second, cost, o.x, o.y } );
				}

			open_list.erase( open_list.begin() ); //remove first item in open list and add to closed list
			visited_list.push_back( { o.x, o.y, o.cost } );
			closed_list.emplace_back( o.x, o.y );

			std::ranges::stable_sort( open_list, {}, &OpenNode::cost );
		}

		//now walk the visited list navigating back through each parent to the starting node accumulating the cost
		std::reverse( visited_list.begin(), visited_list.end() );

		return visited_list;
	}

	int32_t part_1( const Input& input )
	{
		return find_path( input )[0].cost;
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
		const std::vector<Visited> path_list = find_path( input );

		//walk through the path list looking for neighbours with the right cost
		std::unordered_set<std::pair<int32_t, int32_t>, PairHash> tiles_on_path{ { path_list[0].x, path_list[0].y } };
		struct PathNode
		{
			int32_t x;
			int32_t y;
			int32_t cost;
			int32_t parent_cost;
		};
		std::vector<PathNode> open_list{ { path_list[0].x, path_list[0].y, path_list[0].cost, -1 } }; //pos x, pos y, cost, parent cost

		while ( !open_list.empty() )
		{
			const auto neighbours = get_neighbours( input, { open_list[0].x, open_list[0].y } );
			for ( const auto& n : neighbours )
			{
				const int32_t cost = open_list[0].cost - 1;
				const int32_t turn_cost = cost - 1000;
				for ( size_t i = tiles_on_path.size(); i < path_list.size(); ++i )
				{
					const std::pair<int32_t, int32_t> opos{ path_list[i].x, path_list[i].y };
					if ( opos == n )
					{
						const int32_t parent_cost = open_list[0].parent_cost; // to account for corners test against parent and current for a value of 2?
						if ( cost == path_list[i].cost || path_list[i].cost == turn_cost || parent_cost - path_list[i].cost == 2 )
						{
							open_list.push_back( { path_list[i].x, path_list[i].y, path_list[i].cost, open_list[0].cost } );
							break;
						}
					}
				}
			}

			tiles_on_path.insert( { open_list[0].x, open_list[0].y } );
			open_list.erase( open_list.begin() );
		}

		return static_cast<int64_t>( tiles_on_path.size() );
	}
}

AOC_DAY( 2024, 16, "Reindeer Maze", parse, part_1, part_2 )
