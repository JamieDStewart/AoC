//\==============================================================================
// Advent of code 2026 Day 10
// Question: https://adventofcode.com/2026/day/10
// Gist:  Icy Expanse -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <array>
#include <algorithm>
#include <bit>
#include <cstdint>
#include <map>
#include <queue>
#include <unordered_set>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{

	enum Icons
	{
		Start = '@',
		Wall = '#',
		Goal = 'S',
		Floor = '.',
	};

	// An individual maze region is a vector of strings
	using Maze = std::vector<std::string>;
	// The input is a collection of maze regions
	using Input = std::vector<Maze>;

	Input parse( std::string_view text )
	{
		Input input;
		Maze current_maze;
		//split text on line boundaries and strip any endline chars
		for ( std::string_view line : aoc::split( text, '\n' ) )
		{
			//strip any end of line chars
			if ( !line.empty() && line.back() == '\r' )	{ line.remove_suffix( 1 ); }

			if( line.empty() )
			{
				input.emplace_back( current_maze );
				current_maze.clear();
			}
			else
			{ 
				current_maze.emplace_back( line );
			}
		}
		if( !current_maze.empty() ){ input.emplace_back( current_maze ); }

		return input;
	}

	// Basic 2D coordinate vector with basic operations for +, ==, 
	struct V2
	{
		int32_t x;
		int32_t y;

		auto operator<=>(const V2&) const = default;

		V2& operator +=( const V2& r )
		{
			x += r.x; y += r.y;
			return *this;
		}

		V2 operator +( const V2& r ) const
		{
			return { x + r.x, y + r.y };
		}
	};

	std::vector<V2> get_tile_positions( const Maze& maze, const Icons type )
	{
		std::vector<V2> starting_positions;
		for( auto y = 0; y < maze.size(); ++y )
		{
			for( auto x = 0; x < maze[y].size(); ++x )
			{
				if( maze[y][x] == type )
				{
					starting_positions.emplace_back(V2{x,y});
				}
			}
		}
		return starting_positions;
	}

	std::vector<V2> directions( {{0, -1}, {1, 0}, {0, 1}, {-1,0}} );

	std::vector<V2> get_neighbours( const Maze& maze, V2 p )
	{
		std::vector<V2> valid_neighbours;

		int32_t height = static_cast<int32_t>( maze.size() );
		int32_t width = static_cast<int32_t>( maze[0].size() );
		
		for( auto& dir : directions )
		{
			V2 np = p + dir;
			//Check this is still in bounds
			if( np.x >= 0 && np.x < width && np.y >= 0 && np.y < height )
			{
				if( maze[np.y][np.x] != Icons::Wall )
				{
					valid_neighbours.emplace_back(np);
				}
			}
		}
		return valid_neighbours;
	}

	using Distance_Map = std::map<V2, int32_t>;

	Distance_Map create_distance_map( const Maze& maze, std::vector<V2> end_points )
	{
		Distance_Map distance_map;
		// Create a queue of positions and push the starting points onto that queue
		std::queue<V2> open_queue;
		for( auto& pos : end_points)
		{
			distance_map[pos] = 0;
			open_queue.push(pos);
		}
		//While the queue is not empty add neighbours onto the queue that have not been visited already
		while( !open_queue.empty())
		{
			//pop the first position off the queue
			auto current = open_queue.front();
			open_queue.pop();
			int32_t cost = distance_map[current];
			//Get it's cardinal neighbours
			const auto neighbours = get_neighbours( maze, current );
			for( const auto& neighbour : neighbours )
			{
				//If it 's already in the map then skip it.
				if( distance_map.count(neighbour)) { continue; }
				distance_map[neighbour] = cost + 1;
				open_queue.push(neighbour);
			}
		}
		return distance_map;
	}

	uint64_t part_1( const Input& input )
	{
		uint64_t instruction_product = 1;
		for( const auto maze : input )
		{
			// This is going to be a flood fill dijkstra's algorithm to find the minimum number of steps from start '@' to end 'S'
			//Get the location of the starting positions
			const auto starting_positions = get_tile_positions(maze, Icons::Start);
			const auto shelter_locations = get_tile_positions(maze, Icons::Goal);
			Distance_Map distance_map = create_distance_map( maze, shelter_locations);
			uint64_t min_distance_sum = 0;
			for( const auto& sp : starting_positions)
			{
				min_distance_sum += distance_map[sp];
			}			
			instruction_product *= min_distance_sum;
		}		
		return instruction_product;
	}

	//Each robot is in it's own room with one path from the start to the shelter
	//build rooms with directions to move from that location built it to save on conditional checks when iterating the maze
	struct Room
	{
		std::vector<std::array<uint64_t, 4>> next; // The ID of the cell in the direction of N,E,S,W
		std::vector<int32_t> distance;   //This is the distance map converted to a flat vector
		int32_t shift = 0;	//For this room where are the current robots bit location in the packed state 
		uint64_t mask = 0;
		// extract the current cell location out of the state that was passed in for the robot in this room
		uint64_t cell( uint64_t state) const { return (state >> shift) & mask;}
	};

	Room create_room( const Maze& maze, const V2 start_pos, const Distance_Map& distance_map )
	{
		Room room;
		// a map of cells for this room from the start pos at location 0
		std::map<V2, uint64_t> ids{ { start_pos, 0 } };
		// cells vector will grow as more locations are added to it
		std::vector<V2> cells { start_pos };
		// flood fill to id all cells in the room if i gets to cells.size there are no more cells to add.
		for( uint64_t i = 0; i < cells.size(); ++i )
		{
			const V2 p = cells[i];
			room.distance.push_back( distance_map.at(p) );
			//add in the neighbours to this cell if we hit a wall in a given direction the neighbour is ourselves.
			auto& next = room.next.emplace_back();
			for( size_t d = 0; d < directions.size(); ++d )
			{
				const V2 np = p + directions[d];
				//If this is a wall set the next cell in that direction to the current cell Id 'i'
				if( maze[np.y][np.x] == Icons::Wall) { next[d] = i; continue; }
				//Otherwise see if we have seen this cell already if we have then it will already 
				const auto [it, is_new] = ids.try_emplace( np, cells.size() );
				// If this was a new cell then push it into the cell vector we're iterating over
				if( is_new ) { cells.push_back(np); }
				next[d] = it->second;
			}
		}
		return room;
	}

	struct astar_node
	{
		uint64_t state;
		int32_t g = 0;
		int32_t h = 0;
		int32_t f() const { return g + h; }

		auto operator<=>(const astar_node& other) const 
		{
        	if (const auto cmp = other.f() <=> f(); cmp != 0) 
			{
            	return cmp;
			}
			return other.h <=> h;
		}

		bool operator==(const astar_node& other) const 
		{
			return (*this <=> other) == std::strong_ordering::equal;
		}
	};

	uint64_t find_shortest_distance( const Maze& maze, const std::vector<V2> starting_locations, const Distance_Map& distance_map )
	{
		// For this maze create the rooms for each robot
		std::vector<Room> rooms;
		int32_t total_bits = 0;
		for( const V2 start : starting_locations )
		{
			Room& room = rooms.emplace_back( create_room( maze, start, distance_map ) );
			//Using a 64bit id for the current state all rooms/robots fit within a 64 bit int id
			const int32_t bits = static_cast<int32_t>( std::bit_width( room.next.size() - 1 ) );
			room.shift = total_bits;
			room.mask = ( 1ULL << bits ) - 1;
			total_bits += bits;
		}		
		// lambda function to work out the largest heuristic cost from the current state of the robots
		auto largest_heuristic = [&]( uint64_t state )
		{
			int32_t h = 0;
			for( const Room& room : rooms ) { h = std::max( h, room.distance[room.cell( state )] ); }
			return h;
		};

		//This is going to be an a-star search using the starting locations and basing the h off the start pos with the largest cost
		std::priority_queue<astar_node> open_queue;
		open_queue.push(astar_node{0, 0, largest_heuristic(0)});
		
		std::unordered_set<uint64_t> visited;		
		
		while( !open_queue.empty() )
		{
			auto current = open_queue.top();
			open_queue.pop();

			//Have we already visited this node? If second is false then it was already in the set
			if( !visited.insert( current.state ).second ) { continue; }
			
			// If we have no heuristic then we are at the target how much did it cost?
			if( current.h == 0 ){ return current.g; }
			//go through each possible move direction and add in the neighbours in that direction
			for( std::size_t d = 0; d < directions.size(); ++d )
			{
				// copy the current positions then modify them by the direction of movement
				uint64_t new_state = 0;
				for( const auto& room : rooms)
				{
					new_state |= room.next[room.cell(current.state)][d] << room.shift;
				}
				if( visited.contains(new_state) ){ continue; }
				open_queue.push({ new_state, current.g + 1, largest_heuristic(new_state) });				
			}
		}
		return 0LL;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t instruction_product = 1;
		for( const auto maze : input )
		{
			const auto starting_positions = get_tile_positions(maze, Icons::Start);
			const auto shelter_locations = get_tile_positions(maze, Icons::Goal);
			Distance_Map distance_map = create_distance_map( maze, shelter_locations);
			uint64_t min_distance_sum = find_shortest_distance( maze, starting_positions, distance_map);
			instruction_product *= min_distance_sum;
		}
		return instruction_product;
	}
}

AOC_DAY( 2026, 10, "Icy Expanse", parse, part_1, part_2 )
