//\==============================================================================
// Advent of code 2023 Day 8
// Question: https://adventofcode.com/2023/day/8
// Gist:  Haunted Wasteland - Follow the commands to successfully navigate a binary tree
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
	struct Map
	{
		std::string directions;
		std::map<std::string, std::pair<std::string, std::string>> parent_children;
	};

	Map parse( std::string_view text )
	{
		std::string directions;
		std::map<std::string, std::pair<std::string, std::string>> parent_children;
		const auto lines = aoc::lines( text );
		//The first line is the directions
		directions = lines[0];
		for ( size_t i = 1; i < lines.size(); ++i )
		{
			const std::string_view line = lines[i];
			//each line is split into a key followed by by two branch ID's
			std::string key( line.substr( 0, line.find_first_of( ' ' ) ) );
			std::string left( line.substr( line.find_first_of( '(' ) + 1, 3 ) );
			std::string right( line.substr( line.find_last_of( ')' ) - 3, 3 ) );
			std::pair<std::string, std::string> branches = { left, right };
			//add pair into dictionary
			parent_children[key] = branches;
		}
		return { directions, parent_children };
	}

	uint64_t part_1( const Map& map )
	{
		//need to start at node 'AAA'
		std::string current_node = "AAA";
		const std::string end_node = "ZZZ";
		uint64_t steps = {};

		while ( current_node != end_node )
		{
			const auto node_iter = map.parent_children.find( current_node );
			if ( node_iter == map.parent_children.end() )
			{
				throw std::runtime_error( "node '" + current_node + "' is not in the map" );
			}
			const std::pair<std::string, std::string> current_children = node_iter->second;
			const char direction = map.directions[steps % map.directions.length()];
			current_node = ( direction == 'L' ) ? current_children.first : current_children.second;
			++steps;
		}
		return steps;
	}

	uint64_t part_2( const Map& map )
	{
		//simultaneously start on all nodes that end in 'A' attempt to get to where all nodes end in 'Z'
		std::vector<std::string> current_nodes = {};
		for ( const auto& key : map.parent_children | std::views::keys )
		{
			if ( key[2] == 'A' )
			{
				current_nodes.push_back( key );
			}
		}
		//Iterating over the size of the example works but iterating over the size of the input will take an exceedingly long time
		//But then there's std::lcm to find lowest common multiple so for each path find the location to get to the first ending in 'Z'
		//then evaluate as the paths will loop
		std::vector<uint64_t> steps = {};

		for ( auto& node : current_nodes )
		{
			uint64_t node_steps = {};
			bool condition_met = false;
			while ( !condition_met )
			{
				const std::pair<std::string, std::string> children = map.parent_children.at( node );
				const char direction = map.directions[node_steps % map.directions.length()];
				node = ( direction == 'L' ) ? children.first : children.second;
				//if this node is at a node ending in 'Z' then end condition has been met
				condition_met = ( node[2] == 'Z' );
				node_steps++;
			}
			steps.push_back( node_steps );
		}

		//now to work out the lcm of the values in steps
		uint64_t lcm = 1;
		for ( const auto s : steps )
		{
			lcm = std::lcm( lcm, s );
		}
		return lcm;
	}
}

AOC_DAY( 2023, 8, "Desert Map", parse, part_1, part_2 )
