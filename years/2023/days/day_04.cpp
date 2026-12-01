//\==============================================================================
// Advent of code 2023 Day 4
// Question: https://adventofcode.com/2023/day/4
// Gist:  Scratchcards - Elf gambling scratch cards
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <string>
#include <vector>

namespace
{
	struct Card
	{
		std::vector<uint32_t> winning_numbers;
		std::vector<uint32_t> numbers_you_have;

		uint32_t copies = { 1 };
	};

	//reads the space separated numbers in a string
	std::vector<uint32_t> read_numbers( std::string_view text )
	{
		std::vector<uint32_t> values = {};
		for ( const std::string_view value : aoc::split( text, ' ' ) )
		{
			if ( !value.empty() )
			{
				values.push_back( aoc::to_number<uint32_t>( value ) );
			}
		}
		return values;
	}

	std::vector<Card> parse( std::string_view text )
	{
		std::vector<Card> cards = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//find the ':' symbol and read from there up to the '|' symbol to get the vector of winning numbers
			size_t colon_pos = line.find_first_of( ':' ) + 1;
			size_t pipe_pos = line.find_first_of( '|', colon_pos );
			std::string_view winning = line.substr( colon_pos + 1, pipe_pos - colon_pos - 1 );
			//read from the '|' symbol to the end of line to find the numbers you have
			std::string_view numbers = line.substr( pipe_pos + 1 );
			cards.push_back( { read_numbers( winning ), read_numbers( numbers ) } );
		}
		return cards;
	}

	uint32_t part_1( const std::vector<Card>& cards )
	{
		uint32_t accumulated_points = {};
		for ( const auto& card : cards )
		{
			uint32_t matches = {};
			for ( const auto& number : card.winning_numbers )
			{
				matches += static_cast<uint32_t>( std::count( card.numbers_you_have.begin(), card.numbers_you_have.end(), number ) );
			}
			if ( matches != 0 )
			{
				accumulated_points += ( 1 << ( matches - 1 ) );
			}
		}

		return accumulated_points;
	}

	uint32_t part_2( const std::vector<Card>& input )
	{
		//copies are updated in place, so work on a copy of the cards
		std::vector<Card> cards = input;
		uint32_t index = 0;
		for ( const auto& card : cards )
		{
			uint32_t matches = {};
			for ( const auto& number : card.winning_numbers )
			{
				matches += static_cast<uint32_t>( std::count( card.numbers_you_have.begin(), card.numbers_you_have.end(), number ) );
			}
			if ( matches != 0 )
			{
				//get the next matches number of cards and increment their copies value by the 1 * number of copies of this card
				for ( uint32_t i = 1; i <= matches; ++i )
				{
					cards[index + i].copies += card.copies;
				}
			}

			++index; //increment the card index
		}

		return std::accumulate( cards.begin(), cards.end(), 0u,
								[] ( uint32_t sum, const Card& curr )
								{
									return sum + curr.copies;
								} );
	}
}

AOC_DAY( 2023, 4, "Scratchies!", parse, part_1, part_2 )
