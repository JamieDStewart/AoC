//\==============================================================================
// Advent of code 2025 Day 2
// Question: https://adventofcode.com/2025/day/2
// Gist:  Gift Shop - Something something, duplicate items
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <set>
#include <vector>
#include <utility>

namespace
{
	using Ranges = std::vector<std::pair<uint64_t, uint64_t>>;

	// One line of comma-separated "first-last" ranges.
	Ranges parse( std::string_view text )
	{
		Ranges input_data;
		for ( const std::string_view range : aoc::split( aoc::trim( text ), ',' ) )
		{
			if ( !range.empty() )
			{
				const auto ends = aoc::split( range, '-' );
				input_data.emplace_back( aoc::to_number(ends[0]), aoc::to_number( ends[1] ) );
			}
		}
		return input_data;
	}

	uint64_t get_next_invalid_id( uint64_t& half_start, uint64_t& half_length )
	{
		half_start++;
		uint64_t half_start_max = aoc::power_of_10( half_length );
		if( half_start >= half_start_max )
		{
			//we've reached the next digit, so we need to move up to the next even length
			half_length++;
			half_start = aoc::power_of_10( half_length - 1 );
		}
		return half_start * aoc::power_of_10( half_length ) + half_start;
	}

	uint64_t part_1( const Ranges& input)
	{
		// to get the invalid id's it's a matter of getting the first half of the digits from start and multiply by 10^k + n 
		// where n is the first half of the range start and k is the number of digits in the half.
		// EG: 18131813 = 1813 * 10^4 + 1813
		uint64_t total = 0;
		for ( const auto& [start, end] : input )
		{
			uint64_t half_start = 0;
			uint32_t digits = aoc::digit_count( start );
			uint64_t half_length = digits / 2;
			if( (digits & 1) != 0 )
			{
				// odd length, move up to the next even length
				half_start = aoc::power_of_10( half_length );
				half_length++;				
			}
			else
			{
				half_start = start / aoc::power_of_10( half_length );
			}

			uint64_t invalid_id = half_start * aoc::power_of_10( half_length ) + half_start;
			if( invalid_id < start )
			{
				invalid_id = get_next_invalid_id( half_start, half_length );
			}

			while( invalid_id <= end )
			{
				total += invalid_id;
				invalid_id = get_next_invalid_id( half_start, half_length );
			}			
		}
		return total;
	}

	// part 2 is more complicated as blocks are not the first half of teh digits repeated but a block of digits repeated, 
	// so 121212 is invalid now too as there are repeating blocks of 12, likewise 111111 is invalid repearing 1's.
	std::set<uint64_t> invalid_ids_for_range( uint64_t start, uint64_t end )
	{
		std::set<uint64_t> ids;
		for( uint32_t length = aoc::digit_count( start ); length <= aoc::digit_count( end ); ++length )
		{
			//keep comparisons to the same size window eg 95 - 115, split into 2 digit and 3 digit windows.
			uint64_t block_low = std::max(start, aoc::power_of_10( length - 1 ));
			uint64_t block_high = std::min(end, aoc::power_of_10(length ) - 1);
			
			for( uint32_t block_length = 1; block_length < length; ++block_length )
			{
				if( length % block_length != 0 )
				{
					continue;
				}
				//a repeating block is multiplying it eg 12 * 10101 = 121212
				uint64_t multiplier = 0;
				for( uint32_t i = 0; i < length / block_length; ++i )
				{
					multiplier *= aoc::power_of_10( block_length );
					multiplier += 1;
				}
				// now we can generate the invalid ids for this block length
				const uint64_t first_block = ( block_low + multiplier -1) / multiplier;
				const uint64_t last_block = block_high / multiplier;
				for( uint64_t block = first_block; block <= last_block; ++block )
				{
					ids.insert( block * multiplier );
				}
			}
		}
		return ids;
	}
	
	uint64_t part_2( const Ranges& input)
	{
		uint64_t total = 0;
		for( const auto& [start, end] : input )
		{
			const auto invalid_ids = invalid_ids_for_range( start, end );
			for( const auto id : invalid_ids )
			{
				total += id;
			}
		}
		return total;
	}
}

AOC_DAY( 2025, 2, "Gift Shop", parse, part_1, part_2 )
