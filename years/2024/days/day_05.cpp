//\==============================================================================
// Advent of code 2024 Day 5
// Question: https://adventofcode.com/2024/day/5
// Gist:  Print Queue
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace
{
	struct Updates
	{
		std::map<uint32_t, std::vector<uint32_t>> page_ordering_rules{};
		std::vector<std::vector<uint32_t>> page_updates{};
	};

	Updates parse( std::string_view text )
	{
		Updates updates = {};

		bool section2 = false;
		for ( std::string_view line : aoc::split( text, '\n' ) )
		{
			if ( !line.empty() && line.back() == '\r' )
			{
				line.remove_suffix( 1 );
			}
			if ( line.empty() )
			{
				section2 = true;
				continue;
			}

			if ( !section2 )
			{
				auto values = aoc::split( line, '|' );
				const uint32_t key = aoc::to_number<uint32_t>( values[0] );
				const uint32_t value = aoc::to_number<uint32_t>( values[1] );
				updates.page_ordering_rules[key].push_back( value );
			}
			else
			{
				auto values = aoc::split( line, ',' );
				std::vector<uint32_t> int_vals{};
				for ( auto const& v : values )
				{
					int_vals.push_back( aoc::to_number<uint32_t>( v ) );
				}
				updates.page_updates.push_back( int_vals );
			}
		}
		return updates;
	}

	// The rules for a page, or an empty list when the page has none.
	const std::vector<uint32_t>& rules_for( const Updates& up, const uint32_t page )
	{
		static const std::vector<uint32_t> no_rules{};
		const auto found = up.page_ordering_rules.find( page );
		return found != up.page_ordering_rules.end() ? found->second : no_rules;
	}

	// Sums the middle page of every valid print job, collecting the invalid jobs.
	int64_t check_print_jobs( const Updates& up, std::vector<std::vector<uint32_t>>& invalid_updates )
	{
		int64_t count = 0;

		// find the good print update jobs and add middle values to count
		for ( const std::vector<uint32_t>& print_job : up.page_updates )
		{
			//all pages numbers should be lower than 100 according to puzzle
			bool pages[100]{ false };
			auto valid_job = true;
			for ( const uint32_t page : print_job )
			{
				//get the page rules from the update
				if ( const std::vector<uint32_t>& job = rules_for( up, page ); !job.empty() )
				{
					//iterate over all rules and ensure they're not already in the printJob pages
					for ( auto j : job )
					{
						valid_job = !pages[j];
						if ( !valid_job )
						{
							invalid_updates.push_back( print_job );
							break;
						}
					}
				}
				//set page to be printed in the job
				pages[page] = valid_job;

				if ( !valid_job ) break;
			}

			if ( valid_job ) count += print_job[print_job.size() / 2];
		}

		return count;
	}

	uint64_t part_1( const Updates& up )
	{
		std::vector<std::vector<uint32_t>> invalid_updates;
		return check_print_jobs( up, invalid_updates );
	}

	uint64_t part_2( const Updates& up )
	{
		std::vector<std::vector<uint32_t>> invalid_updates;
		check_print_jobs( up, invalid_updates );

		//Need to fix up the print jobs that were invalid
		int64_t count = 0;

		for ( const auto& invalid_job : invalid_updates )
		{
			std::vector<uint32_t> sorted_vector = {};
			//for each page in the job if a page has already been printed that breaks the rule find that page in the job and swap them
			for ( auto page : invalid_job )
			{
				if ( const std::vector<uint32_t>& rules = rules_for( up, page ); !rules.empty() )
				{
					//find the invalid page with the lowest index in the sorted_vector, or the end when there isn't one
					auto lowest_index = sorted_vector.size();
					for ( size_t i = 0; i < sorted_vector.size(); i++ )
					{
						for ( auto rule : rules )
						{
							if ( sorted_vector[i] == rule )
							{
								lowest_index = i < lowest_index ? i : lowest_index;
							}
						}
					}

					sorted_vector.insert( sorted_vector.begin() + lowest_index, page );
					continue;
				}
				sorted_vector.push_back( page );
			}
			count += sorted_vector[sorted_vector.size() / 2];
		}

		return count;
	}
}

AOC_DAY( 2024, 5, "Print Queue", parse, part_1, part_2 )
