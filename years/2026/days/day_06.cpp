//\==============================================================================
// Advent of code 2026 Day 6
// Question: https://adventofcode.com/2026/day/6
// Gist:  Obscured Airfield -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace
{
	//input is a map of nodes by id value and a set of their linked nodes
	using Input = std::map<uint16_t, std::set<uint16_t>>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto key_value = aoc::split( line, '-');
			const auto key = aoc::to_number<uint16_t>(key_value[0]);
			const auto values = aoc::split( key_value[1], ',');
			for( const auto value : values )
			{
				const auto int_value = aoc::to_number<uint16_t>(value);
				if( input.find(key) == input.end() )
				{
					input[key] = std::set<uint16_t>();
				}
				input[key].insert(int_value);
				//find value in dictionary and insert key as linked node
				if( input.find(int_value) == input.end())
				{
					input[int_value] = std::set<uint16_t>();
				}
				input[int_value].insert(key);
			}			
		}
		return input;
	}

	uint16_t part_1( const Input& input )
	{
		//iterate over the input to find the four corners -- they only have sets containing 2 nodes
		std::queue<uint16_t> node_queue;
		uint16_t max_node = input.rbegin()->first;   // std::map is sorted;		
		std::vector<bool> visited_nodes(max_node+1, false);
		for( const auto& [key, nodes] : input)
		{
			if( nodes.size() == 2) //found a corner
			{
				node_queue.push( key );
				visited_nodes[key] = true;			
			}
		}

		//last visited node is the center
		uint16_t last = 0;
		while( !node_queue.empty() )
		{
			last = node_queue.front();
			node_queue.pop();
			//get this nodes children and add them to the node_queue
			for( const auto& id : input.at(last) )
			{
				if( !visited_nodes[id] )
				{
					visited_nodes[id] = true;
					node_queue.push(id);
				}
			}			
		}
		return last;
	}

	using Coord = std::pair<int, int>;
	//funciton to rotate coordinate clockwise
	Coord rotate_coord_cw( Coord c, int h )
	{
		return std::make_pair( h - 1 - c.second, c.first );
	};
	//function to transpose coordinate
	Coord transpose_coord( Coord c )
	{
		return { c.second, c.first };
	};

	std::vector<uint16_t> get_first_row_from_input( const Input& input, const uint16_t corner, std::vector<bool>& visited_nodes )
	{
		std::vector<uint16_t> first_row;
		first_row.push_back(corner);
		visited_nodes[corner] = true;
		
		bool next_corner_reached = false;
		while(  !next_corner_reached )
		{
			const auto& nodes = input.at(first_row.back() );
			for( const auto& node : nodes )
			{
				const auto& set_size = input.at(node).size();
				if( set_size == 4 || visited_nodes[node]){ continue; }
				visited_nodes[node] = true;
				first_row.push_back(node);
				//found the next corner
				if( set_size == 2 ){ next_corner_reached = true;}
				break;
			}
		}
		return first_row;
	}

	std::map<uint16_t, Coord> get_coordinates_of_tracked_lights_in_grid( const std::vector<uint16_t> tracked_lights, const Input& input, const std::vector<uint16_t> initial_row, std::vector<bool>& visited_nodes)
	{
		std::map<uint16_t, Coord> tracked_locations;
		std::vector<std::vector<uint16_t>> grid;
		const std::size_t width = initial_row.size();
		grid.emplace_back( initial_row );
		
		bool locations_found = false;
		while( locations_found == false)
		{
			std::vector<uint16_t> next_row;
			next_row.reserve(width);
			const int y = static_cast<int>(grid.size()-1);
			for( int x = 0; x < width; ++x)
			{
				const auto& id = grid[y][x];
				const auto& nodes = input.at(id);
				for( const auto& node : nodes)
				{
					if( !visited_nodes[node] )
					{
						for( const auto tl : tracked_lights)
						{
							if( node == tl )
							{
								tracked_locations[tl] = std::make_pair(x,y+1);
							}
						}
						visited_nodes[node] = true;
						next_row.push_back(node);
					}
				}
				if( tracked_locations.size() == tracked_lights.size())
				{
					locations_found = true;
					break;
				}
			}
			grid.emplace_back(next_row);			
		}
		return tracked_locations;
	}

	std::string part_2( const Input& input )
	{
		//iterate over the input to find the four corners -- they only have sets containing 2 nodes
		uint16_t first_corner{0};				
		for( const auto& [key, nodes] : input)
		{
			if( nodes.size() == 2) //found a corner
			{
				first_corner = key;
				break;
			}
		}
		uint16_t max_node = input.rbegin()->first;   // std::map is sorted;		
		std::vector<bool> visited_nodes(max_node+1, false);

		// so the grid doesn't have a fixed starting location and will need to be translated and rotated.
		// choose on corner, then populate one side with direction (1,0) for laying out children
		std::vector<uint16_t> first_row = get_first_row_from_input( input, first_corner, visited_nodes);				
		// We don't need the full grid just the positions of the four lights we are tracking.
		std::vector<uint16_t> tracked_lights = { 1, 2, 3, 2026 };
		std::map<uint16_t, Coord> tracked_light_coordinates = get_coordinates_of_tracked_lights_in_grid( tracked_lights, input, first_row, visited_nodes);
		// lights are said to be square in the question so width equals height
		int w =  static_cast<int>(first_row.size());
		// the intended positions of the light we are interested in tracking
		std::vector<Coord> orientation_coordinates = { {47, 30}, {29, 59}, {56,35} };
		std::string light_location = "Where?";
		// If we can't locate the right orientation in four rotations we need to transpose the points as the light grid is upside down
		for( int trans = 0; trans < 2; ++trans)
		{
			//test each of the possible four rotations to see if we have a match
			for( int rot = 0; rot < 4; ++rot)
			{
				//how far away is the current coordinate of position1 from the intended coordinate of position 1?
				const int dx = orientation_coordinates[0].first - tracked_light_coordinates[tracked_lights[0]].first;
				const int dy = orientation_coordinates[0].second - tracked_light_coordinates[tracked_lights[0]].second;
				//Move points 2 & 3 to their offset locations in the grid
				Coord t2 = { tracked_light_coordinates[tracked_lights[1]].first + dx, tracked_light_coordinates[tracked_lights[1]].second + dy};
				Coord t3 = { tracked_light_coordinates[tracked_lights[2]].first + dx, tracked_light_coordinates[tracked_lights[2]].second + dy};
				//Do the translated points 2 & 3 line up with their intentded targets?
				if( t2 == orientation_coordinates[1] && t3 == orientation_coordinates[2] )
				{
					const Coord pos_2026 = { tracked_light_coordinates[tracked_lights[3]].first + dx, tracked_light_coordinates[tracked_lights[3]].second + dy };
					light_location = std::to_string( pos_2026.first ) + "," + std::to_string( pos_2026.second );
					break;
				}
				//Not this rotation, rotate 
				for( int i = 0; i < tracked_light_coordinates.size(); ++i )
				{
					tracked_light_coordinates[tracked_lights[i]] = rotate_coord_cw( tracked_light_coordinates[tracked_lights[i]], w );
				}				
			}
			for( int i = 0; i < tracked_light_coordinates.size(); ++i )
			{
				tracked_light_coordinates[tracked_lights[i]] = transpose_coord( tracked_light_coordinates[tracked_lights[i]] );
			}
		}
		return light_location;
	}
}

AOC_DAY( 2026, 6, "Obscured Airfield", parse, part_1, part_2 )
