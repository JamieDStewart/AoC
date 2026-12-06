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

	uint_least16_t part_1( const Input& input )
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

	aoc::Unsolved part_2( const Input& input )
	{
		( void )input;
		return aoc::unsolved;
	}
}

AOC_DAY( 2026, 6, "Obscured Airfield", parse, part_1, part_2 )
