//\==============================================================================
// Advent of code 2024 Day 2
// Question: https://adventofcode.com/2024/day/2
// Gist:  Red-Nosed Reports - Sample values must be in order (ascending or decending) with minimal variance
// Input data: calibration values mixed with letters
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <vector>

namespace
{
	struct Report
	{
		std::vector<int64_t> values;
	};

	std::vector<Report> parse( std::string_view text )
	{
		std::vector<Report> reports = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			Report current_report{};
			for ( const std::string_view value : aoc::split( line, ' ' ) )
			{
				if ( !value.empty() )
				{
					current_report.values.push_back( aoc::to_number<int64_t>( value ) );
				}
			}
			reports.push_back( current_report );
		}
		return reports;
	}

	bool test_values_ascending( std::vector<int64_t> report )
	{
		for ( size_t i = 0; i < report.size() - 1; ++i )
		{
			int64_t diff = report[i + 1] - report[i];
			if ( diff < 1 || diff > 3 )
			{
				return false;
			}
		}
		return true;
	}

	bool test_values_decending( const std::vector<int64_t>& report )
	{
		for ( size_t i = 0; i < report.size() - 1; ++i )
		{
			int64_t diff = report[i] - report[i + 1];
			if ( diff < 1 || diff > 3 )
			{
				return false;
			}
		}
		return true;
	}

	/**
	 * @brief function to solve part 1 of the problem for day 1.
	 *
	 */
	uint64_t part_1( const std::vector<Report>& input )
	{
		//iterate over each report and ensure that all values are ascending or descending
		uint64_t count{};
		for ( const auto& report : input )
		{
			if ( test_values_ascending( report.values ) ) { ++count; continue; }
			if ( test_values_decending( report.values ) ) { ++count; continue; }
		}
		return count;
	}

	/**
	 * @brief Function to solve part 2 of the question
	 *
	 */
	uint64_t part_2( const std::vector<Report>& input )
	{
		//iterate over each report and ensure that all values are ascending or descending
		uint64_t count{};
		for ( const auto& report : input )
		{
			if ( test_values_ascending( report.values ) ) { ++count; continue; }
			if ( test_values_decending( report.values ) ) { ++count; continue; }
			//we can test again by removing one value from the vector and seeing if that allows a pass
			//This is a bit brute force but it works!
			//A neater solution would be to modify the test for ascending and descending to ignore one failed value
			for ( size_t i = 0; i < report.values.size(); ++i )
			{
				std::vector<int64_t> copy = report.values;
				copy.erase( copy.begin() + i );
				if ( test_values_ascending( copy ) ) { ++count; break; }
				if ( test_values_decending( copy ) ) { ++count; break; }
			}
		}
		return count;
	}
}

AOC_DAY( 2024, 2, "Red-Nosed Reports", parse, part_1, part_2 )
