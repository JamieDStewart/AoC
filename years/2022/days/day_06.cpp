//\==============================================================================
// Advent of code 2022 Day 6
// Question: https://adventofcode.com/2022/day/6
// Gist:  Tuning Trouble - find a sequence of characters where non-occurence happens
// Input data: one long string of ascii characters
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <set>
#include <string>

namespace
{
	//function returns true if a string contains only unique characters
	[[maybe_unused]] bool string_contains_only_unique_characters( std::string search_string )
	{
		//Use std::sort to sort the string in to ascii order then use std::unique to strip out any repeated characters
		std::sort( search_string.begin(), search_string.end() );
		const auto unique_length = std::unique( search_string.begin(), search_string.end() );
		//if the length of the unique characters in the substring is the same as the sequence length then we've found the marker
		return ( static_cast<size_t>( unique_length - search_string.begin() ) == search_string.length() );
	}

	// instead of using the above function std::set could be used to see if the string contains unique characters
	bool string_contains_only_unique_characters_using_set( std::string search_string )
	{
		const std::set<char> character_set( search_string.begin(), search_string.end() );
		return character_set.size() == search_string.length();
	}

	//test if string contains only unique characters without using stL
	[[maybe_unused]] bool non_stl_string_contains_only_unique_characters( const std::string search_string )
	{
		//string only contains lower case letters for this exercise
		int8_t character_score[26]{};
		int8_t tally{};
		for ( const auto c : search_string )
		{
			if ( character_score[c - 'a'] == 1 ) break; //character already present in string
			character_score[c - 'a'] += 1;
			tally++;
		}
		return ( tally == static_cast<int8_t>( search_string.length() ) );
	}

	constexpr int32_t part_1_sequence_length{ 4 };
	constexpr int32_t part_2_sequence_length{ 14 };

	std::string parse( std::string_view text )
	{
		return std::string( aoc::lines( text ).front() );
	}

	int32_t part_1( const std::string& line )
	{
		//std::unique seems like the perfect candidate for this programming problem
		for ( auto index_pos = line.begin(); index_pos != line.end() - ( part_1_sequence_length - 1 ); ++index_pos )
		{
			//Part 1 : Unique Sequence length 4
			if ( string_contains_only_unique_characters_using_set( std::string( index_pos, index_pos + part_1_sequence_length ) ) )
			{
				//Get the location of the marker
				return static_cast<int32_t>( index_pos - line.begin() ) + part_1_sequence_length;
			}
		}
		return 0;
	}

	int32_t part_2( const std::string& line )
	{
		for ( auto index_pos = line.begin(); index_pos != line.end() - ( part_1_sequence_length - 1 ); ++index_pos )
		{
			//Part 2 : unique sequence length is 14
			if ( index_pos + part_2_sequence_length < line.end() )
			{
				if ( string_contains_only_unique_characters_using_set( std::string( index_pos, index_pos + part_2_sequence_length ) ) )
				{
					//Get the location of the marker
					return static_cast<int32_t>( index_pos - line.begin() ) + part_2_sequence_length;
				}
			}
		}
		return 0;
	}
}

AOC_DAY( 2022, 6, "Tuning Trouble", parse, part_1, part_2 )
