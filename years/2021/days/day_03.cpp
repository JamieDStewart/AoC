//\==============================================================================
// Advent of code 2021 Day 3
// Question: https://adventofcode.com/2021/day/3
// Gist:  Binary Diagnostic
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::string> binaryValues;
		int32_t numBits = 0;
	};

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.numBits = static_cast<int32_t>( line.length() );
			input.binaryValues.emplace_back( line );
		}
		return input;
	}

	std::vector<std::string>& maxLength( std::vector<std::string>& a, std::vector<std::string>& b )
	{
		return ( a.size() >= b.size() ) ? a : b;
	}

	//the smaller group, a on a tie; an empty group never wins as no remaining value has that bit
	std::vector<std::string>& minLength( std::vector<std::string>& a, std::vector<std::string>& b )
	{
		if ( a.empty() || b.empty() )
		{
			return a.empty() ? b : a;
		}
		return ( a.size() <= b.size() ) ? a : b;
	}

	//function to split vector into on and off values based on bit position
	void splitVector( const std::vector<std::string>& a_source, std::vector<std::string>& onBits, std::vector<std::string>& offBits, int32_t pos )
	{
		for ( auto iter : a_source )
		{
			if ( iter.at( pos ) == '1' ) //test to see if the value is on
			{
				onBits.push_back( iter );
			}
			else
			{
				offBits.push_back( iter );
			}
		}
	}

	uint32_t part_1( const Input& input )
	{
		const int32_t numBits = input.numBits;
		std::vector<int32_t> bitValues( numBits, 0 );

		for ( auto iter : input.binaryValues )
		{
			for ( int32_t i = 0; i < numBits; i++ )
			{
				if ( iter.at( i ) == '1' ) //test to see if the value is on
				{
					bitValues[i] += 1;
				}
				else
				{
					bitValues[i] -= 1;
				}
			}
		}
		//bits accumulated now get gamma value
		uint32_t gamma = 0;
		uint32_t bitMask = 0;
		for ( int32_t i = 0; i < numBits; ++i )
		{
			if ( bitValues[i] > 0 )
			{
				gamma |= ( 1 << ( numBits - ( i + 1 ) ) );
			}
			bitMask |= ( 1 << ( numBits - ( i + 1 ) ) );
		}
		uint32_t epsilon = ~gamma & bitMask;

		return gamma * epsilon;
	}

	int32_t part_2( const Input& input )
	{
		const int32_t numBits = input.numBits;

		//part 2 oxygen and scrubber ratings
		std::vector<std::string> onValues;
		std::vector<std::string> offValues;
		// oxygen generator rating
		splitVector( input.binaryValues, onValues, offValues, 0 );
		std::vector<std::string> oxygen( maxLength( onValues, offValues ) );
		//co2 keeps the 0s on a tie, oxygen the 1s
		std::vector<std::string> co2( minLength( offValues, onValues ) );
		int32_t bitPosition = 1;
		while ( oxygen.size() > 1 && bitPosition < numBits )
		{
			onValues.clear(); offValues.clear();
			splitVector( oxygen, onValues, offValues, bitPosition );
			oxygen = maxLength( onValues, offValues );
			++bitPosition;
		}

		bitPosition = 1;
		while ( co2.size() > 1 && bitPosition < numBits )
		{
			onValues.clear(); offValues.clear();
			splitVector( co2, onValues, offValues, bitPosition );
			co2 = minLength( offValues, onValues );
			++bitPosition;
		}

		int32_t oxRating = 0;
		int32_t co2Rating = 0;
		for ( int32_t i = 0; i < numBits; ++i )
		{
			if ( oxygen[0][i] == '1' )
			{
				oxRating |= ( 1 << ( numBits - ( i + 1 ) ) );
			}

			if ( co2[0][i] == '1' )
			{
				co2Rating |= ( 1 << ( numBits - ( i + 1 ) ) );
			}
		}

		return oxRating * co2Rating;
	}
}

AOC_DAY( 2021, 3, "Binary Diagnostic", parse, part_1, part_2 )
