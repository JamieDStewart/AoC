//\==============================================================================
// Advent of code 2015 Day 5
// Question: https://adventofcode.com/2015/day/5
// Gist:  Doesn't He Have Intern-Elves For This? - Naughty and Nice Strings
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <regex>
#include <string>
#include <vector>

namespace
{
	std::vector<std::string> parse( std::string_view text )
	{
		std::vector<std::string> input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.emplace_back( line );
		}
		return input;
	}

	uint64_t part_1( const std::vector<std::string>& input )
	{
		uint64_t total{};
		const std::regex invalid_strings( R"(\w*(ab|cd|pq|xy)\w*)" );
		const std::regex double_letter( R"(\w*(\w)\1{1,}\w*)" );

		for ( const auto& s : input )
		{
			//Test to see if string needs to be rejected
			const auto matches_end = std::sregex_iterator();
			auto count = std::distance( std::sregex_iterator( s.begin(), s.end(), invalid_strings ), matches_end );
			if ( count != 0 )
			{
				continue;
			}

			//contains a double letter
			count = std::distance( std::sregex_iterator( s.begin(), s.end(), double_letter ), matches_end );
			if ( count == 0 )
			{
				continue;
			}

			//get vowel count
			count = std::ranges::count_if( s, [] ( const char c ) { return ( c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ); } );
			if ( count < 3 )
			{
				continue;
			}

			//all requirements met
			++total;
		}
		return total;
	}

	uint64_t part_2( const std::vector<std::string>& input )
	{
		uint64_t total{};
		const std::regex repeated_pairs_no_overlap( R"(([a-z][a-z]).*\1)" );
		const std::regex sandwich_pairs( R"(([a-z])[a-z]\1)" );

		for ( const auto& s : input )
		{
			const auto matches_end = std::sregex_iterator();
			auto count = std::distance( std::sregex_iterator( s.begin(), s.end(), repeated_pairs_no_overlap ), matches_end );
			if ( count == 0 )
			{
				continue;
			}

			count = std::distance( std::sregex_iterator( s.begin(), s.end(), sandwich_pairs ), matches_end );
			if ( count == 0 )
			{
				continue;
			}

			//all requirements met
			++total;
		}
		return total;
	}
}

AOC_DAY( 2015, 5, "Naughty & Nice", parse, part_1, part_2 )
