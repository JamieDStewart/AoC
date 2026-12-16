//\==============================================================================
// Advent of code 2026 Day 10
// Question: https://adventofcode.com/2026/day/10
// Gist:  Icy Expanse -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <queue>
#include <set>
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
		
		for( auto dir : directions )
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
			for( const auto neighbour : neighbours )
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

	struct astar_node
	{
		std::vector<V2> positions;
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
		auto largest_heuristic = [&]( const std::vector<V2>& positions){
			int32_t h = 0;
			for( const auto& p : positions){
				h = std::max( h, distance_map.at(p) );
			}
			return h;
		};

		//This is going to be an a-star search using the starting locations and basing the h off the start pos with the largest cost
		std::priority_queue<astar_node> open_queue;
		open_queue.push(astar_node{starting_locations, 0, largest_heuristic(starting_locations)});
		std::set<std::vector<V2>> visited;
		//This is a bit ugly in that a node has multiple positions so the key can be different by only one robot moving position
		// The cost is to always operate on the node with the minimum cost to target so a sorted priority queue
		while( !open_queue.empty() )
		{
			auto current = open_queue.top();
			open_queue.pop();

			//Have we already visited this node?
			if( visited.count( current.positions )) { continue; }
			//If not then it's been visited now
			visited.insert(current.positions);

			// If we have no heuristic then we are at the target how much did it cost?
			if( current.h == 0 ){ return current.g; }
			//go through each possible move direction and add in the neighbours in that direction
			for( const auto& dir : directions)
			{
				// copy the current positions then modify them by the direction of movement
				auto new_positions = current.positions;
				for( auto& pos : new_positions)
				{
					auto np = pos + dir;
					//if this is a valid move then alter the pos if not just leave it - the robot has probably hit a wall
					if( maze[np.y][np.x] == Icons::Wall) { continue; }
					pos = np;
				}
				//all valid moves have been made in this direction
				int32_t g = current.g + +1;
				int32_t h = largest_heuristic(new_positions);
				open_queue.push(astar_node{new_positions, g, h});				
			}
		}
		return 0LL;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t instruction_product = 1;
		for( const auto maze : input )
		{
			// This is going to be a flood fill dijkstra's algorithm to find the minimum number of steps from start '@' to end 'S'
			//Get the location of the starting positions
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
