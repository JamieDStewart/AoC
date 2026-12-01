//\==============================================================================
// Advent of code 2024 Day 3
// Question: https://adventofcode.com/2024/day/3
// Gist:  Mull It Over - use a regex to solve some corrupted input data
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <regex>
#include <string>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::string> instructions;
	};

	Input parse( std::string_view text )
	{
		Input input = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.instructions.emplace_back( line );
		}
		return input;
	}

	/**
	 * @brief function to solve part 1 of the problem for day 1.
	 *
	 */
	uint64_t part_1( const Input& input )
	{
		//iterate over each report and ensure that all values are ascending or descending
		uint64_t count{};
		std::regex regex( R"(mul\(([0-9]{1,3}),([0-9]{1,3})\))" );

		const auto matches_end = std::sregex_iterator();

		for ( auto& instruction : input.instructions )
		{
			for ( auto iter = std::sregex_iterator( instruction.begin(), instruction.end(), regex ); iter != matches_end; ++iter )
			{
				const std::smatch& match = *iter;

				const uint64_t x = std::stoull( match[1] );
				const uint64_t y = std::stoull( match[2] );
				count += x * y;
			}
		}
		return count;
	}

	/**
	 * @brief Function to solve part 2 of the question
	 *
	 */
	uint64_t part_2( const Input& input )
	{
		uint64_t count{};
		std::regex regex( R"(mul\(([0-9]{1,3}),([0-9]{1,3})\)|do\(\)|don't\(\))" );
		constexpr size_t do_length = 4;
		constexpr size_t dont_length = 7;

		const auto matches_end = std::sregex_iterator();

		bool skip = false;
		for ( auto& instruction : input.instructions )
		{
			for ( auto iter = std::sregex_iterator( instruction.begin(), instruction.end(), regex ); iter != matches_end; ++iter )
			{
				const std::smatch& match = *iter;
				if ( match.length() == do_length ) { skip = false; continue; }
				if ( match.length() == dont_length ) { skip = true; continue; }
				if ( skip ) { continue; }

				const uint64_t x = std::stoull( match[1] );
				const uint64_t y = std::stoull( match[2] );
				count += x * y;
			}
		}
		return count;
	}
}

AOC_DAY( 2024, 3, "Mull It Over", parse, part_1, part_2 )
