//\==============================================================================
// Advent of code 2025 Day 5
// Question: https://adventofcode.com/2025/day/5
// Gist:  Cafeteria -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::pair<uint64_t, uint64_t>> ranges;
		std::vector<uint64_t> ingredients;
	};

	Input parse( std::string_view text )
	{
		Input input;		
		for ( const std::string_view line : aoc::lines( text ) )
		{
			const auto split_line = aoc::split( line, '-' );			
			if( split_line.size() == 1)
			{
				//it's an ingredient
				input.ingredients.emplace_back( aoc::to_number(line) );
			}
			else
			{
				//processing a range				
				const auto range = std::make_pair( aoc::to_number(split_line[0]), aoc::to_number(split_line[1]));
				input.ranges.emplace_back(range);
			}
		}
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		// count the ingredients that fit within any range
		uint64_t fresh_ingredients = 0;
		for( const auto& ingredient : input.ingredients)
		{
			for( const auto& [min, max] : input.ranges)
			{
				if( ingredient >= min && ingredient <= max )
				{
					fresh_ingredients++;
					break;
				}
			}			
		}
		return fresh_ingredients;
	}

	bool range_already_covered_in_overlap( const std::vector<std::pair<uint64_t, uint64_t>> overlapping_ranges, uint64_t min, uint64_t max )
	{
		for( const auto& [omin, omax] : overlapping_ranges)
		{			
			// do the overlapping ranges already cover this range?
			if( min >= omin && max <= omax)	{ return true;}
		}
		return false;
	}

	uint64_t part_2( const Input& input )
	{
		//count the number of ingredients covered by the ranges -- find overlapping ranges
		// sort ranges first
		auto sorted_ranges = input.ranges;
		std::sort( sorted_ranges.begin(), sorted_ranges.end());

		std::vector<std::pair<uint64_t, uint64_t>> merged_ranges;
		merged_ranges.emplace_back(sorted_ranges[0]);

		for( int i = 0; i < sorted_ranges.size(); ++i )
		{
			//get this ranges start and end 
			auto& [start, end] = sorted_ranges[i];
			// get the start and end of the last merged_range on the vector
			auto& [merged_start, merged_end] = merged_ranges.back();
			//sorting the ranges, means we only need to check the start vs the end of the current merged range
			if( start <= merged_end)
			{
				merged_end = std::max( merged_end, end);
			}
			else
			{
				merged_ranges.emplace_back(start, end);
			}
		}

		uint64_t fresh_ingredients = 0;
		for( const auto&[min, max] : merged_ranges)
		{
			fresh_ingredients += (max-min) + 1;
		}
		return fresh_ingredients;
	}

}

AOC_DAY( 2025, 5, "Cafeteria", parse, part_1, part_2 )
