//\==============================================================================
// Advent of code 2024 Day 10
// Question: https://adventofcode.com/2024/day/10
// Gist:  Hoof It - From every trailhead (0) walk uphill one step at a time to a 9.
//        Part 1 counts the distinct 9s reached, part 2 counts every distinct trail.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <deque>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	using Point = std::pair<int32_t, int32_t>;

	struct Map
	{
		std::vector<std::vector<int32_t>> data{};
		std::vector<Point> start_locations{};
	};

	Map parse( std::string_view text )
	{
		Map map = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			std::vector<int32_t> row{};
			for ( const char p : line )
			{
				row.push_back( p - '0' );
			}
			// any starting points in this row?
			for ( int32_t i = 0; i < static_cast<int32_t>( row.size() ); ++i )
			{
				if ( row[i] == 0 )
				{
					map.start_locations.emplace_back( i, static_cast<int32_t>( map.data.size() ) );
				}
			}
			map.data.push_back( row );
		}
		return map;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr Direction directions[] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };

	std::vector<Point> get_neighbours( const std::vector<std::vector<int32_t>>& map_data, const Point& point )
	{
		std::vector<Point> neighbours{};
		for ( const auto& d : directions )
		{
			const auto nx = point.first + d.x;
			const auto ny = point.second + d.y;

			if ( nx >= 0 && nx < static_cast<int32_t>( map_data[0].size() ) &&
				 ny >= 0 && ny < static_cast<int32_t>( map_data.size() ) )
			{
				//next point inside map boundary
				if ( map_data[ny][nx] - map_data[point.second][point.first] == 1 )
				{
					//next point is valid
					neighbours.emplace_back( nx, ny );
				}
			}
		}
		return neighbours;
	}

	std::pair<int64_t, int64_t> solve_both_parts( const Map& map )
	{
		int64_t part1_total = 0;
		int64_t part2_total = 0;
		//From all starting location fan out north, east, south & west to find a path
		for ( const auto& sp : map.start_locations )
		{
			std::set<Point> valid_paths{};
			std::deque<Point> open_list{ sp };
			while ( !open_list.empty() )
			{
				const Point current = open_list.front();
				if ( map.data[current.second][current.first] == 9 )
				{
					//reached goal add this to a Hash Dict
					valid_paths.emplace( current.second, current.first );
					++part2_total;
				}
				else
				{
					const auto neighbours = get_neighbours( map.data, current );
					open_list.insert( open_list.end(), neighbours.begin(), neighbours.end() );
				}
				open_list.pop_front();
			}

			part1_total += static_cast<int64_t>( valid_paths.size() );
		}
		return { part1_total, part2_total };
	}

	int64_t part_1( const Map& map )
	{
		return solve_both_parts( map ).first;
	}

	int64_t part_2( const Map& map )
	{
		return solve_both_parts( map ).second;
	}
}

AOC_DAY( 2024, 10, "Hoof It", parse, part_1, part_2 )
