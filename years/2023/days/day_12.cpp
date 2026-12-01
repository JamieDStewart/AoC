//\==============================================================================
// Advent of code 2023 Day 12
// Question: https://adventofcode.com/2023/day/12
// Gist:  Spring Permutations - Springs that work or don't, a #?. sequence permutation
// Input data: A series of springs and '.' work, '#' are broken, '?' who knows and sequences 1, 1, 3 etc
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace
{
	struct Spring_Group
	{
		std::string springs;
		std::vector<uint32_t> groups;
	};

	std::vector<Spring_Group> parse( std::string_view text )
	{
		std::vector<Spring_Group> spring_groups;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//find the space to separate on
			const size_t space = line.find_first_of( ' ' );
			std::string springs( line.substr( 0, space ) );
			//get the grouping values
			std::vector<uint32_t> groups = {};
			for ( const std::string_view value : aoc::split( line.substr( space + 1 ), ',' ) )
			{
				groups.push_back( aoc::to_number<uint32_t>( value ) );
			}
			spring_groups.push_back( { springs, groups } );
		}
		return spring_groups;
	}

	//forward declarations
	uint64_t process_pattern( const Spring_Group& spring_group, uint64_t spring_index, uint64_t group_index, std::map< std::pair<uint64_t, uint64_t>, uint64_t>& cached_values );

	enum class Spring_types : uint8_t
	{
		good = '.',
		bad = '#',
		unknown = '?'
	};

	uint64_t process_broken_spring( const Spring_Group& spring_group, uint64_t spring_index, uint64_t group_index, std::map< std::pair<uint64_t, uint64_t>, uint64_t>& cached_values )
	{
		const auto& [springs, groups] = spring_group;

		if ( group_index >= groups.size() ) { return 0; }
		const auto count = groups[group_index];
		//increment the group index
		++group_index;

		uint64_t total = {};
		if ( springs.size() - spring_index >= count )
		{
			total = std::count_if( springs.begin() + spring_index, springs.begin() + spring_index + count, []( const char& c )
								   {
									   return '#' == c || '?' == c;
								   } );
		}
		if ( total < count )
		{
			//not enough dead springs to satisfy
			return 0;
		}
		else if ( springs.size() - spring_index == count )
		{
			//nothing left in this sequence of springs
			return process_pattern( spring_group, spring_index + count, group_index, cached_values );
		}
		else if ( springs[spring_index + count] == '#' )
		{
			//dead spring follows sequence not allowed
			return 0;
		}
		else
		{
			return process_pattern( spring_group, spring_index + count + 1, group_index, cached_values );
		}
	}

	uint64_t process_spring( const Spring_Group& spring_group, uint64_t spring_index, uint64_t group_index, std::map< std::pair<uint64_t, uint64_t>, uint64_t>& cached_values )
	{
		//consume the first character of the string and continue
		return process_pattern( spring_group, spring_index + 1, group_index, cached_values );
	}

	uint64_t process_unknown( const Spring_Group& spring_group, uint64_t spring_index, uint64_t group_index, std::map< std::pair<uint64_t, uint64_t>, uint64_t>& cached_values )
	{
		//consume the first character of the string and continue
		return process_pattern( spring_group, spring_index + 1, group_index, cached_values ) +
			process_broken_spring( spring_group, spring_index, group_index, cached_values );
	}

	uint64_t process_pattern( const Spring_Group& spring_group, uint64_t spring_index, uint64_t group_index, std::map< std::pair<uint64_t, uint64_t>, uint64_t>& cached_values )
	{
		const auto& [springs, groups] = spring_group;
		if ( spring_index >= springs.length() )
		{
			//we have exhausted this string if we used up all the groupings then this is good
			return group_index >= groups.size() ? 1 : 0;
		}
		//make hash key
		const std::pair<uint64_t, uint64_t> hash_key = std::make_pair( spring_index, group_index );
		if ( const auto search = cached_values.find( hash_key ); search == cached_values.end() )
		{
			switch ( auto st = static_cast<Spring_types>( springs[spring_index] ); st )
			{
			case Spring_types::good:
				cached_values[hash_key] = process_spring( spring_group, spring_index, group_index, cached_values ); break;
			case Spring_types::bad:
				cached_values[hash_key] = process_broken_spring( spring_group, spring_index, group_index, cached_values ); break;
			case Spring_types::unknown:
				cached_values[hash_key] = process_unknown( spring_group, spring_index, group_index, cached_values ); break;
			}
		}
		return cached_values[hash_key];
	}

	uint64_t part_1( const std::vector<Spring_Group>& spring_groups )
	{
		std::vector<uint64_t> possibilities = {};

		for ( const auto& spring_group : spring_groups )
		{
			std::map< std::pair<uint64_t, uint64_t>, uint64_t> cached_values = {};
			possibilities.push_back( process_pattern( spring_group, 0, 0, cached_values ) );
		}

		return std::accumulate( possibilities.begin(), possibilities.end(), 0LLU );
	}

	uint64_t part_2( const std::vector<Spring_Group>& spring_groups )
	{
		//unwrap the springs group
		std::vector<Spring_Group> unwrapped = spring_groups;
		for ( auto& [spring, group] : unwrapped )
		{
			auto duplication = spring;
			auto dupe_group = group;
			for ( int32_t i = 0; i < 4; ++i )
			{
				spring.append( "?" );
				spring.append( duplication );
				group.insert( group.end(), dupe_group.begin(), dupe_group.end() );
			}
		}
		std::vector<uint64_t> possibilities = {};

		for ( const auto& spring_group : unwrapped )
		{
			std::map< std::pair<uint64_t, uint64_t>, uint64_t> cached_values = {};
			possibilities.push_back( process_pattern( spring_group, 0, 0, cached_values ) );
		}

		return std::accumulate( possibilities.begin(), possibilities.end(), 0LLU );
	}
}

AOC_DAY( 2023, 12, "Spring Permutations", parse, part_1, part_2 )
