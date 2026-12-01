//\==============================================================================
// Advent of code 2024 Day 19
// Question: https://adventofcode.com/2024/day/19
// Gist:  Linen Layout - Count which patterns can be built from the towels, then every way of building them.
// Input data: The comma-separated towels, a blank line, then one pattern per line
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
	struct Input
	{
		std::unordered_set<std::string> towels;
		std::vector<std::string> patterns;
	};

	// Lines as a line reader returns them: '\r' dropped, empty lines kept, no extra line after a final newline.
	std::vector<std::string_view> read_lines( std::string_view text )
	{
		std::vector<std::string_view> result = aoc::split( text, '\n' );
		if ( !result.empty() && result.back().empty() )
		{
			result.pop_back();
		}
		for ( auto& line : result )
		{
			if ( !line.empty() && line.back() == '\r' )
			{
				line.remove_suffix( 1 );
			}
		}
		return result;
	}

	Input parse( std::string_view text )
	{
		Input input;
		bool reading_patterns = false;
		for ( const std::string_view line : read_lines( text ) )
		{
			if ( line.empty() )
			{
				reading_patterns = true;
				continue;
			}

			if ( !reading_patterns )
			{
				//Process reading in the available towels
				input.towels.clear();
				size_t start = 0;
				while ( true )
				{
					const size_t end = line.find( ", ", start );
					input.towels.emplace( line.substr( start, end - start ) );
					if ( end == std::string_view::npos )
					{
						break;
					}
					start = end + 2;
				}
			}
			else
			{
				input.patterns.emplace_back( line );
			}
		}
		return input;
	}

	// Pattern -> number of ways to build it. Keys view the patterns held in Input.
	using Cache = std::unordered_map<std::string_view, int64_t>;

	//Recursive function that tests smaller and smaller portions of the sought after pattern
	int64_t validate_pattern( const Input& input, Cache& cached_patterns, const std::string_view pattern )
	{
		if ( const auto cached = cached_patterns.find( pattern ); cached != cached_patterns.end() )
		{
			return cached->second;
		}

		int64_t result = pattern.empty() ? 1 : 0;
		for ( const auto& towel : input.towels )
		{
			if ( pattern.starts_with( towel ) )
			{
				result += validate_pattern( input, cached_patterns, pattern.substr( towel.size() ) );
			}
		}

		cached_patterns[pattern] = result;
		return result;
	}

	int64_t part_1( const Input& input )
	{
		Cache cached_patterns;
		int64_t achievable_pattern = 0;
		for ( const auto& pattern : input.patterns )
		{
			const int64_t result = validate_pattern( input, cached_patterns, pattern );
			achievable_pattern += result > 0 ? 1 : 0;
		}
		return achievable_pattern;
	}

	int64_t part_2( const Input& input )
	{
		Cache cached_patterns;
		int64_t total_combinations = 0;
		for ( const auto& pattern : input.patterns )
		{
			total_combinations += validate_pattern( input, cached_patterns, pattern );
		}
		return total_combinations;
	}
}

AOC_DAY( 2024, 19, "Linen Layout", parse, part_1, part_2 )
