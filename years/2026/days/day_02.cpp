//\==============================================================================
// Advent of code 2026 Day 2
// Question: https://adventofcode.com/2026/day/2
// Gist:  Fulminating Farmland -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace
{
	using Input = std::string;

	Input parse( std::string_view text )
	{
		Input input(text);		
		return input;
	}

	//populate waypoints dictionary with order numbers for each color in the rainbow
	std::map<char, int> waypoint_costs = {
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5}
	};

	uint64_t part_1( const Input& input )
	{
		//start the robot off on the 'R' waypoint index of 0
		int64_t current_point = 0;
		uint64_t total_distance = 0;

		for( const auto& c : input )
		{
			int64_t next_point = waypoint_costs[c];
			int64_t distance = next_point - current_point;
			if (distance <= 0)
			{
				distance = 6 + distance;
			}
			total_distance += distance;
			current_point = next_point;
		}
		return total_distance;
	}

	uint64_t part_2( const Input& input )
	{
		//start the robot off on the 'R' waypoint index of 0
		int64_t current_point = 0;
		uint64_t total_distance = 0;
		//count the number of each waypoint in the input
		std::map<char, uint64_t> waypoint_counts;
		for( const auto& c : input )
		{
			waypoint_counts[c]++;
		}
		// the longest order will always be rvbgyo
		std::string order = "rvbgyo";
		for( const auto& c : order )
		{
			uint64_t count = waypoint_counts[c];
			if (count == 0) 
			{
				//no waypoints of this color, skip to the next one
				continue;
			}
			//work out the cost of moving to the next identical waypoint, which is 6 for each additional waypoint of the same color
			total_distance += (count-1) * 6;
			//work out the cost of moving to the next waypoint of a different color
			int64_t next_point = waypoint_costs[c];
			int64_t distance = next_point - current_point;
			if (distance <= 0)
			{
				distance = 6 + distance;
			}
			//add the distance to the total distance
			total_distance += distance;
			//update the current point to the next point
			current_point = next_point;
		}
		
		return total_distance;
	}
}

AOC_DAY( 2026, 2, "Fulminating Farmland", parse, part_1, part_2 )
