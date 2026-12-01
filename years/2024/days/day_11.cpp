//\==============================================================================
// Advent of code 2024 Day 11
// Question: https://adventofcode.com/2024/day/11
// Gist:  Plutonian Pebbles - Stones change or split on every blink; count the stones
//        after 25 and 75 blinks, caching (number, blinks left) results.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cmath>
#include <cstdint>
#include <functional>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
	using Stones = std::vector<int64_t>;

	Stones parse( std::string_view text )
	{
		Stones input = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.clear();
			for ( const std::string_view stone : aoc::split( line, ' ' ) )
			{
				if ( !stone.empty() )
				{
					input.push_back( aoc::to_number<int64_t>( stone ) );
				}
			}
		}
		return input;
	}

	using Key = std::pair<int64_t, int32_t>;

	struct KeyHash
	{
		std::size_t operator()( const Key& key ) const
		{
			std::size_t s = std::hash<int64_t>{}( key.first );
			s ^= std::hash<int32_t>{}( key.second ) + 0x9e3779b9 + ( s << 6 ) + ( s >> 2 );
			return s;
		}
	};

	using Cache = std::unordered_map<Key, int64_t, KeyHash>;

	int64_t blink( Cache& cached_values, const int64_t num, const int32_t blinks )
	{
		//Rules
		// if 0 number becomes 1
		// if even digits number splits in 2
		// otherwise multiply by 2024

		const Key key{ num, blinks };
		//have we seen this number with the same remaining number of blinks
		if ( const auto found = cached_values.find( key ); found != cached_values.end() )
		{
			return found->second;
		}
		//No blinks left
		if ( blinks == 0 )
		{
			cached_values.emplace( key, 1 );
			return 1;
		}

		int64_t result = 0;
		if ( num == 0 ) //Apply Rule 1
		{
			result = blink( cached_values, 1, blinks - 1 );
		}
		else
		{
			const auto num_digits = std::floor( std::log10( static_cast<double>( num ) ) + 1 );
			if ( std::fmod( num_digits, 2.0 ) == 0 ) //Apply Rule 2
			{
				const auto ten_factor = static_cast<int64_t>( std::pow( 10.0, num_digits / 2 ) );
				const auto top_half = num / ten_factor;
				const auto bottom_half = num % ten_factor;
				result = blink( cached_values, top_half, blinks - 1 ) + blink( cached_values, bottom_half, blinks - 1 );
			}
			else //Apply rule 3
			{
				result = blink( cached_values, num * 2024, blinks - 1 );
			}
		}
		cached_values.emplace( key, result );
		return result;
	}

	int64_t total_after( const Stones& input, const int32_t blinks )
	{
		Cache cached_values{};
		int64_t total = 0;
		for ( const int64_t s : input )
		{
			total += blink( cached_values, s, blinks );
		}
		return total;
	}

	constexpr int32_t part_1_blinks = 25;
	constexpr int32_t part_2_blinks = 75;

	int64_t part_1( const Stones& input )
	{
		return total_after( input, part_1_blinks );
	}

	int64_t part_2( const Stones& input )
	{
		return total_after( input, part_2_blinks );
	}
}

AOC_DAY( 2024, 11, "Plutonian Pebbles", parse, part_1, part_2 )
