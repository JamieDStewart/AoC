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

	std::string part_2( const Input& input )
	{
		//iterate over the input to find the four corners -- they only have sets containing 2 nodes
		uint16_t first_corner;				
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
		// fill first row
		std::vector<uint16_t> first_row;
		first_row.push_back(first_corner);
		visited_nodes[first_corner] = true;
		first_row.push_back(*(input.at(first_corner).begin()));
		visited_nodes[first_row[1]] = true;

		bool corner_reached = false;
		while(  !corner_reached )
		{
			const auto& nodes = input.at(first_row.back() );
			for( const auto& node : nodes )
			{
				const auto& set_size = input.at(node).size();
				if( set_size == 4 || visited_nodes[node]){ continue; }
				visited_nodes[node] = true;
				first_row.push_back(node);
				//found the next corner
				if( set_size == 2 ){ corner_reached = true;}
				break;				
			}
		}
		const int width = static_cast<int>(first_row.size());
		
		//populate the rest of the grid
		//track where light with ID 1, 2, 3, & 2026 is stored
		std::vector<Coord> tracking_lights(4);
		
		std::vector<std::vector<uint16_t>> grid;
		grid.emplace_back( first_row );
		bool grid_full = false;
		while( grid_full == false)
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
						if( node == 1 ){tracking_lights[0] = std::make_pair(x,y+1);}
						if( node == 2 ){tracking_lights[1] = std::make_pair(x,y+1);}
						if( node == 3 ){tracking_lights[2] = std::make_pair(x,y+1);}
						if( node == 2026 ){tracking_lights[3] = std::make_pair(x,y+1);}

						visited_nodes[node] = true;
						next_row.push_back(node);
					}
				}
			}
			if( next_row.empty() )
			{
				grid_full = true;				
			}
			else
			{
				grid.emplace_back(next_row);
			}
		}		

		int h = grid.size();
		int w = width;
		std::vector<Coord> orientation_coordinates = { {47, 30}, {29, 59}, {56,35} };

		auto rotate_cw_coord = []( Coord c, int h ) -> Coord
		{
			return std::make_pair( h - 1 - c.second, c.first );
		};

		auto transpose_coord = []( Coord c ) -> Coord
		{
			return { c.second, c.first };
		};

		for( int trans = 0; trans < 2; ++trans)
		{
			for( int rot = 0; rot < 4; ++rot)
			{
				const int dx = orientation_coordinates[0].first - tracking_lights[0].first;
				const int dy = orientation_coordinates[0].second - tracking_lights[0].second;

				Coord t2 = { tracking_lights[1].first + dx, tracking_lights[1].second + dy};
				Coord t3 = { tracking_lights[2].first + dx, tracking_lights[2].second + dy};

				if( t2 == orientation_coordinates[1] && t3 == orientation_coordinates[2] )
				{
					const Coord pos_2026 = { tracking_lights[3].first + dx, tracking_lights[3].second + dy };
					return std::to_string( pos_2026.first ) + "," + std::to_string( pos_2026.second );
				}
				for( int i = 0; i < tracking_lights.size(); ++i )
				{
					tracking_lights[i] = rotate_cw_coord( tracking_lights[i], h );
				}
				std::swap( w, h );
			}
			for( int i = 0; i < tracking_lights.size(); ++i )
			{
				tracking_lights[i] = transpose_coord( tracking_lights[i] );
			}
		}
		return "";
	}
}

AOC_DAY( 2026, 6, "Obscured Airfield", parse, part_1, part_2 )
