//\==============================================================================
// Advent of code 2025 Day 8
// Question: https://adventofcode.com/2025/day/8
// Gist:  Playground -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <set>
#include <vector>
#include <numeric>

namespace
{
	struct Vec3
	{
		int64_t x;
		int64_t y;
		int64_t z;

		bool operator==(Vec3 const & rhs) const 
		{
        	return x == rhs.x && y == rhs.y && z == rhs.z;
    	}
	};

	using Input = std::vector<Vec3>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//each line is a comma separated list of integer coordinates
			const auto& coordinates = aoc::split(line, ',');
			Vec3 coordinate{ aoc::to_number(coordinates[0]), aoc::to_number(coordinates[1]), aoc::to_number(coordinates[2])};
			input.emplace_back( coordinate );
		}
		return input;
	}

	struct Vec3Pair
	{
		std::size_t i; std::size_t j; uint64_t distance;	
	};

	uint64_t get_distance( const Vec3& a, const Vec3& b)
	{
		const auto x = a.x - b.x;
		const auto y = a.y - b.y;
		const auto z = a.z - b.z;
		return x*x + y*y + z*z;
	}

	constexpr uint64_t SORT_COUNT = 1000; //change for real data, and sample data
	
	std::vector<Vec3Pair> get_paired_distances( const Input& input)
	{
		std::vector<Vec3Pair> paired_distances;
		paired_distances.reserve( input.size() * ( input.size() - 1 ) / 2 );
		for( std::size_t i = 0; i < input.size(); ++i )
		{
			const auto& a = input[i];
			for( std::size_t j = i+1; j < input.size(); ++j )
			{
				const auto& b = input[j];
				const auto distance_squared = get_distance( a, b );
				paired_distances.emplace_back(Vec3Pair{i, j, distance_squared});
			}
		}
		return paired_distances;		
	}

	//find lambda
	std::size_t find_parent_root( std::vector<std::size_t>& parent, std::size_t i)
	{
		while( parent[i] != i )
		{
			i = parent[i] = parent[parent[i]];
		}
		return i;
	};

	uint64_t part_1( const Input& input )
	{
		//make the shortest connections between two points
		auto paired_distances = get_paired_distances(input);
		//sort the paired_distances to shortest first
		std::partial_sort( paired_distances.begin(), paired_distances.begin() + SORT_COUNT, paired_distances.end(), 
		[](const Vec3Pair &left, const Vec3Pair &right)
        {
            return left.distance < right.distance;
        });
		//create a disjointed-set
		std::vector<std::size_t> parent(input.size());
		//fil parent range from 0->input.size();
		std::iota(parent.begin(), parent.end(), 0);		

		//add pairs for the number of connections
		for(std::size_t k = 0; k < SORT_COUNT; ++k)
		{
			std::size_t i_root = find_parent_root(parent, paired_distances[k].i);
			std::size_t j_root = find_parent_root(parent, paired_distances[k].j);
			parent[i_root] = j_root;
		}

		std::vector<std::size_t> count(input.size());
		for( std::size_t b = 0; b < input.size(); ++b)
		{
			std::size_t parent_root = find_parent_root(parent, b);
			++count[parent_root];
		}

		std::sort( count.begin(), count.end(), std::greater<>());

		//now add shortest distances to a vector of sets to produce circuits
		
		return 1LL * count[0] * count[1] * count[2];
	}

	uint64_t part_2( const Input& input )
	{
		//make the shortest connections between two points
		auto paired_distances = get_paired_distances(input);
		//sort the paired_distances to shortest first
		std::sort( paired_distances.begin(), paired_distances.end(), [](const Vec3Pair &left, const Vec3Pair &right)
        {
            return left.distance < right.distance;
        });

		//create a disjointed-set
		std::vector<std::size_t> parent(input.size());
		//fil parent range from 0->input.size();
		std::iota(parent.begin(), parent.end(), 0);		

		uint64_t result{};
		
		//The number of circuits starts at the size of the input and as they connect it reduces by 1
		std::size_t circuits = input.size();
		for ( const auto& pair : paired_distances )
		{
			const auto root_i = find_parent_root( parent, pair.i );
			const auto root_j = find_parent_root( parent, pair.j );
			if ( root_i != root_j )
			{
				parent[root_i] = root_j;
				// reduce the number of circuits as a connection has been made
				--circuits;
				// If there's only 1 circuit left then we have the last two positions that joined to form one
				// large circuit.
				if ( circuits == 1 )
				{
					result = input[pair.i].x * input[pair.j].x;
					break;
				}
			}
		}
		return result;
	}
}

AOC_DAY( 2025, 8, "Playground", parse, part_1, part_2 )
