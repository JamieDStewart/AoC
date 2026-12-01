//\==============================================================================
// Advent of code 2022 Day 12
// Question: https://adventofcode.com/2022/day/12
// Gist:  Hill Climbing Algorithm - The inevitable A* problem from point S reach Point E
// Input data: a map of letter values from a-z indicating height with start point S
// and end point E. Can only move if adjacent height equal to or lower than 1
// a -> b is ok, a-> c is not allowed. c -> a is ok too.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include "vec2.h"

#include <algorithm>
#include <cstdint>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<int8_t> map;
		int32_t rows{};
		int32_t cols{};
	};

	void populate_map( std::vector<int8_t>& map, int32_t rows, int32_t cols, const std::vector<std::string_view>& file_lines )
	{
		//reserve the maps capacity
		map.reserve( static_cast<size_t>( rows ) * cols );
		//process each line of the file and populate the forest grid
		for ( const std::string_view line : file_lines )
		{
			for ( const char c : line )
			{
				map.push_back( c );
			}
		}
	}

	void locate_start_and_end_points( const std::vector<int8_t>& map, int32_t width, vec2& start_pos, vec2& end_pos )
	{
		for ( int32_t index{}; index < static_cast<int32_t>( map.size() ); ++index )
		{
			if ( map[index] == 'S' )
			{
				start_pos = vec2{ index % width, index / width };
			}
			if ( map[index] == 'E' )
			{
				end_pos = vec2{ index % width, index / width };
			}
			//early out of the loop if both values have been set.
			if ( start_pos.x != -1 && end_pos.x != -1 )
			{
				break;
			}
		}
	}

	struct a_star_node
	{
		vec2 pos{};

		int32_t f{};
		int32_t g{};
		int32_t h{};

		a_star_node* parent;
	};

	//the height of a map location, S has elevation a and E has elevation z
	int8_t get_height( const std::vector<int8_t>& map, const int32_t cols, const vec2& pos )
	{
		const int8_t value = map[pos.x + ( pos.y * cols )];
		if ( value == 'S' )
		{
			return 'a';
		}
		if ( value == 'E' )
		{
			return 'z';
		}
		return value;
	}

	bool is_neighbour_valid( const std::vector<int8_t>& map, const int32_t rows, const int32_t cols, const vec2& neighbour, const vec2& parent )
	{
		if ( neighbour.x >= 0 && neighbour.x < cols && neighbour.y >= 0 && neighbour.y < rows )
		{
			const int8_t neighbour_value = get_height( map, cols, neighbour );
			const int8_t parent_value = get_height( map, cols, parent );

			const auto height_diff = static_cast<int8_t>( neighbour_value - parent_value );
			if ( height_diff >= -1 )
			{
				return true;
			}
		}
		return false;
	}

	a_star_node* perform_astar_routine( const std::vector<int8_t>& map, int32_t rows, int32_t cols, const vec2& start, const vec2& end, std::vector<a_star_node*>& closed_graph, const bool stop_at_height_a )
	{
		std::vector<a_star_node*> open_list;
		//push the start node into the openlist
		open_list.push_back( new a_star_node{ start, 0, 0, 0, nullptr } );
		while ( !open_list.empty() )
		{
			//sort the vector to put the item with the lowest score at the rear
			std::sort( open_list.begin(), open_list.end(), []( const a_star_node* l, const a_star_node* r ) { return l->f > r->f; } );
			//get the first item from the queue then pop it
			a_star_node* current_node = open_list.back();
			open_list.pop_back();
			//is this item the end item? when stopping at height a any square at height a is an end
			if ( stop_at_height_a ? get_height( map, cols, current_node->pos ) == 'a' : current_node->pos == end )
			{
				//free the nodes still waiting on the open list
				for ( a_star_node* node : open_list )
				{
					delete node;
				}
				return current_node;
			}

			//add this position to the closed list
			closed_graph.push_back( current_node );
			//if not then get NESW neighbours and add to queue
			std::vector<vec2> neighbours = { current_node->pos - vec2{ 0, -1 }, current_node->pos - vec2{ 1, 0 }, current_node->pos - vec2{ 0, 1 }, current_node->pos - vec2{ -1, 0 } };

			for ( vec2& neighbour : neighbours )
			{
				//test to see if this neighbour is in our map
				if ( is_neighbour_valid( map, rows, cols, neighbour, current_node->pos ) )
				{
					//calculate g h & f
					const int32_t g = current_node->g + 1;
					//h must never overestimate the steps left: each step can only drop one height so it takes at least the
					//height difference, and reaching the end point takes at least the manhattan distance too
					const int32_t height_to_drop = get_height( map, cols, neighbour ) - ( stop_at_height_a ? 'a' : get_height( map, cols, end ) );
					const int32_t h = stop_at_height_a ? height_to_drop : std::max( neighbour.manhattan_dist( end ), height_to_drop );
					const int32_t f = g + h;

					auto already_closed = std::find_if( closed_graph.begin(), closed_graph.end(), [&neighbour]( const a_star_node* node ){ return neighbour == node->pos; } );
					//if the neighbour isn't on the closed list
					if ( already_closed == closed_graph.end() )
					{
						//is the location in the open list already
						auto it = std::find_if( open_list.begin(), open_list.end(), [&neighbour]( const a_star_node* node ){ return neighbour == node->pos; } );
						if ( it != open_list.end() )
						{
							//our item is on the open list already if our f score is lower then we should replace
							if ( f < ( *it )->f )
							{
								( *it )->f = f;
								( *it )->g = g;
								( *it )->h = h;
								( *it )->parent = current_node;
							}
						}
						else
						{
							//first time visiting this square push back
							open_list.push_back( new a_star_node{ neighbour, f, g, h, current_node } );
						}
					}
				}
			}
		}
		//return an nullptr if no path is found
		return nullptr;
	}

	// Runs the A* search from E back to S, or to the nearest square at height a when stop_at_height_a is set, returning the path length.
	int32_t find_route( const Input& input, const bool stop_at_height_a )
	{
		int32_t path_length{};
		//locate start and end points of map
		vec2 start_pos{ -1,-1 }, end_pos{ -1,-1 };
		locate_start_and_end_points( input.map, input.cols, start_pos, end_pos );
		//Perform A* routine
		std::vector<a_star_node*> closed_graph{};
		a_star_node* path = perform_astar_routine( input.map, input.rows, input.cols, end_pos, start_pos, closed_graph, stop_at_height_a );
		if ( path != nullptr )
		{
			path_length = path->g;
			delete path;
		}

		//clean up all nodes in graph
		for ( a_star_node* node : closed_graph )
		{
			delete node;
			node = nullptr;
		}
		closed_graph.clear();
		return path_length;
	}

	Input parse( std::string_view text )
	{
		Input input;
		const std::vector<std::string_view> file_lines = aoc::lines( text );
		//populate the map from the input
		input.rows = static_cast<int32_t>( file_lines.size() );
		input.cols = file_lines.empty() ? 0 : static_cast<int32_t>( file_lines.front().length() );
		populate_map( input.map, input.rows, input.cols, file_lines );
		return input;
	}

	int32_t part_1( const Input& input )
	{
		//Path Length
		return find_route( input, false );
	}

	int32_t part_2( const Input& input )
	{
		//Steps to first A location
		return find_route( input, true );
	}
}

AOC_DAY( 2022, 12, "Hill Climbing Algorithm", parse, part_1, part_2 )
