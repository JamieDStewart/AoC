//\==============================================================================
// Advent of code 2024 Day 8
// Question: https://adventofcode.com/2024/day/8
// Gist:  Resonant Collinearity - Find the antinodes each pair of same-frequency antennas
//        makes on the map; part 2 repeats them along the whole line.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <array>
#include <cstdint>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	using Location = std::pair<int32_t, int32_t>;

	struct MapData
	{
		std::array<std::vector<Location>, 255> antenna_locations{};
		int32_t map_width = 0;
		int32_t map_height = 0;
	};

	MapData parse( std::string_view text )
	{
		//as all antenna are represented by A-Z, a-z or 0-9 use ascii values to index them in an array
		MapData map_data = {};
		int32_t y = 0;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			map_data.map_width = static_cast<int32_t>( line.length() );
			int32_t x = 0;
			for ( const char c : line )
			{
				if ( c != '.' )
				{
					map_data.antenna_locations[static_cast<unsigned char>( c )].emplace_back( x, y );
				}
				++x;
			}
			++y;
		}
		map_data.map_height = y;
		return map_data;
	}

	int64_t part_1( const MapData& md )
	{
		std::set<Location> antinode_locations{};
		//iterate ove the map data antenna locations
		for ( const auto& ag : md.antenna_locations )
		{
			if ( ag.empty() )
			{
				continue;
			}
			const auto count = static_cast<int32_t>( ag.size() );
			//go through each antenna loctation and get the manhattan distance to it's neighbours
			for ( int32_t i = 0; i < count - 1; ++i )
			{
				for ( int32_t j = i + 1; j < count; ++j )
				{
					const auto mx = ag[i].first - ag[j].first;
					const auto my = ag[i].second - ag[j].second;

					auto ax = ag[i].first + mx; auto ay = ag[i].second + my;
					if ( ax >= 0 && ax < md.map_width && ay >= 0 && ay < md.map_height )
					{
						antinode_locations.emplace( ax, ay );
					}

					ax = ag[j].first - mx; ay = ag[j].second - my;
					if ( ax >= 0 && ax < md.map_width && ay >= 0 && ay < md.map_height )
					{
						antinode_locations.emplace( ax, ay );
					}
				}
			}
		}
		return static_cast<int64_t>( antinode_locations.size() );
	}

	int64_t part_2( const MapData& md )
	{
		std::set<Location> antinode_locations{};
		//iterate ove the map data antenna locations
		for ( const auto& ag : md.antenna_locations )
		{
			if ( ag.empty() )
			{
				continue;
			}
			const auto count = static_cast<int32_t>( ag.size() );
			//go through each antenna loctation and get the manhattan distance to it's neighbours
			for ( int32_t i = 0; i < count - 1; ++i )
			{
				for ( int32_t j = i + 1; j < count; ++j )
				{
					antinode_locations.emplace( ag[i].first, ag[i].second );
					antinode_locations.emplace( ag[j].first, ag[j].second );
					const auto mx = ag[i].first - ag[j].first;
					const auto my = ag[i].second - ag[j].second;

					auto ax = ag[i].first + mx; auto ay = ag[i].second + my;
					while ( ax >= 0 && ax < md.map_width && ay >= 0 && ay < md.map_height )
					{
						antinode_locations.emplace( ax, ay );
						ax += mx;
						ay += my;
					}

					ax = ag[j].first - mx; ay = ag[j].second - my;
					while ( ax >= 0 && ax < md.map_width && ay >= 0 && ay < md.map_height )
					{
						antinode_locations.emplace( ax, ay );
						ax -= mx;
						ay -= my;
					}
				}
			}
		}
		return static_cast<int64_t>( antinode_locations.size() );
	}
}

AOC_DAY( 2024, 8, "Resonant Collinearity", parse, part_1, part_2 )
