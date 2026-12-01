//\==============================================================================
// Advent of code 2024 Day 12
// Question: https://adventofcode.com/2024/day/12
// Gist:  Garden Groups - Flood fill the garden into plots of the same plant. Fence price is
//        area * perimeter (part 1) or area * number of straight sides (part 2).
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	struct Map
	{
		std::vector<std::string> data{};
	};

	Map parse( std::string_view text )
	{
		Map map = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			map.data.emplace_back( line );
		}
		return map;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr Direction directions[] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };

	using Point = std::pair<int32_t, int32_t>;

	// A plot's perimeter and the locations it covers.
	using Plot = std::pair<int32_t, std::set<Point>>;
	// Plots per plant type, 'A' to 'Z'.
	using Plots = std::array<std::vector<Plot>, 26>;

	std::vector<Point> get_neighbours( const Map& map, const Point& point, const char val )
	{
		std::vector<Point> neighbours{};
		for ( const auto& d : directions )
		{
			const auto nx = point.first + d.x;
			const auto ny = point.second + d.y;

			if ( nx >= 0 && nx < static_cast<int32_t>( map.data[0].length() ) &&
				 ny >= 0 && ny < static_cast<int32_t>( map.data.size() ) )
			{
				//next point inside map boundary
				if ( map.data[ny][nx] == val )
				{
					//next point is valid
					neighbours.emplace_back( nx, ny );
				}
			}
		}
		return neighbours;
	}

	Plots find_plots( const Map& map )
	{
		Plots plots{};
		std::set<Point> visited_plots{};
		//From all starting location fan out north, east, south & west to find a path
		for ( int32_t r = 0; r < static_cast<int32_t>( map.data.size() ); ++r )
		{
			const std::string& row = map.data[r];
			for ( int32_t c = 0; c < static_cast<int32_t>( row.length() ); ++c )
			{
				if ( !visited_plots.contains( { c, r } ) )
				{
					std::set<Point> plot{};
					auto perimeter = 0;
					std::deque<Point> open_list{ { c, r } };
					while ( !open_list.empty() )
					{
						const Point current = open_list.front();
						visited_plots.insert( current ); //we've visited this location now.
						//get all valid neighbors
						const auto neighbours = get_neighbours( map, current, row[c] );
						perimeter += 4 - static_cast<int32_t>( neighbours.size() );
						plot.insert( current ); //add this to the list of locations in the current plot
						for ( const auto& n : neighbours )
						{
							if ( !visited_plots.contains( n ) && std::ranges::find( open_list, n ) == open_list.end() )
							{
								open_list.push_back( n );
							}
						}
						open_list.pop_front();
					}

					plots[row[c] - 'A'].emplace_back( perimeter, std::move( plot ) );
				}
			}
		}
		return plots;
	}

	int64_t part_1( const Map& map )
	{
		int64_t part1_total = 0;
		for ( const auto& p : find_plots( map ) )
		{
			for ( const auto& [perimeter, plot] : p )
			{
				part1_total += perimeter * static_cast<int32_t>( plot.size() );
			}
		}
		return part1_total;
	}

	int64_t part_2( const Map& map )
	{
		auto part2_total = 0;
		//After part 1 each plot is in the list _plots and each plot location is in a hash set, so look up time is O(1) for items in the set
		for ( const auto& plant_type : find_plots( map ) )
		{
			for ( const auto& plot : plant_type )
			{
				const auto& plants = plot.second;
				std::array<std::set<Point>, 4> fences{};
				for ( const auto& p : plants )
				{
					//Get each neighbour north, east, west, south
					for ( int32_t d = 0; d < static_cast<int32_t>( std::size( directions ) ); ++d )
					{
						const Point neighbour{ p.first + directions[d].x, p.second + directions[d].y };
						if ( !plants.contains( neighbour ) )
						{
							//neighbour not in set need a side here
							if ( d == 0 || d == 2 )
								fences[d].insert( p );
							else
								fences[d].emplace( p.second, p.first ); //reverse to test by y.
						}
					}
				}

				auto sides = 0;
				for ( const auto& f : fences )
				{
					for ( const auto& i : f )
					{
						//if this set contains items that are next to each other only count one of those sides
						if ( !f.contains( { i.first - 1, i.second } ) ) { ++sides; }
					}
				}
				part2_total += sides * static_cast<int32_t>( plants.size() );
			}
		}

		return part2_total;
	}
}

AOC_DAY( 2024, 12, "Garden Groups", parse, part_1, part_2 )
