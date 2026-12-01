//\==============================================================================
// Advent of code 2021 Day 4
// Question: https://adventofcode.com/2021/day/4
// Gist:  Giant Squid
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string_view>
#include <vector>

namespace
{
	struct bingoBoard
	{
		int32_t numbers[25];
	};

	struct Input
	{
		std::vector<bingoBoard> boards;
		std::vector<int32_t> calledNumbers;
	};

	Input parse( std::string_view text )
	{
		Input input;
		const auto lines = aoc::lines( text );
		//first line is comma separated list of numbers that are called
		for ( const std::string_view number : aoc::split( lines[0], ',' ) )
		{
			input.calledNumbers.push_back( aoc::to_number<int32_t>( number ) );
		}
		//following this a group of 5 by 5 boards are drawn
		//each board is separated by a blank line
		bingoBoard bb{};
		int32_t bb_index = 0;

		for ( size_t l = 1; l < lines.size(); ++l )
		{
			const std::string_view line = lines[l];
			if ( line.length() > 1 )
			{
				for ( const std::string_view number : aoc::split( line, ' ' ) )
				{
					if ( number.empty() )
					{
						continue;
					}
					bb.numbers[bb_index] = aoc::to_number<int32_t>( number );
					++bb_index;
				}

				if ( bb_index >= 25 )
				{
					input.boards.push_back( bb );
					bb_index = 0;
				}
				//if there is a partially completed board ignore it.
			}
		}
		return input;
	}

	// Plays the boards until every board has won or the called numbers run out, returning the result of the first win, or of the last when stop_at_first is false.
	int32_t play_bingo( const Input& input, const bool stop_at_first )
	{
		std::vector<bingoBoard> boards = input.boards;
		const std::vector<int32_t>& calledNumbers = input.calledNumbers;

		bingoBoard* winningBoard = nullptr;
		int32_t winningNumber = -1;
		int32_t winningResult = 0;

		while ( boards.size() > 0 )
		{
			//iterate over called numbers and mark them off on the boards.
			//mark a number off by setting it's value to -1 as this value isnt used then search boards for complete row/columns to test for win.
			int32_t boardIndex = 0;
			for ( auto num : calledNumbers )
			{
				boardIndex = -1;
				for ( auto& board : boards )
				{
					++boardIndex;
					for ( int32_t i = 0; i < 25; ++i )
					{
						if ( board.numbers[i] == num )
						{
							board.numbers[i] = -1;
							//board status has changed evaluate for complete row
							int32_t count = 0;
							for ( int32_t j = 0; j < 25; )
							{
								if ( board.numbers[j] == -1 )
								{
									++count;
									++j;
									if ( count == 5 )
									{
										//we have a matching row
										winningNumber = num;
										winningBoard = &board;
										break;
									}
								}
								else
								{
									j = ( ( j / 5 ) + 1 ) * 5;
									count = 0;
								}
							}

							//evaluate for complete column
							count = 0;
							for ( int32_t j = 0; j < 25; )
							{
								if ( board.numbers[j] == -1 )
								{
									++count;
									j += 5;
									if ( count == 5 )
									{
										//we have a matching row
										winningNumber = num;
										winningBoard = &board;
										break;
									}
								}
								else
								{
									j = ( j % 5 ) + 1;
									count = 0;
									if ( j == 5 ) break;
								}
							}
						}
					}
					if ( winningBoard != nullptr ) { break; }
				}
				if ( winningBoard != nullptr ) { break; }
			}

			if ( winningBoard != nullptr )
			{
				int32_t winningSum = 0;
				for ( int32_t i = 0; i < 25; ++i )
				{
					if ( winningBoard->numbers[i] != -1 )
					{
						winningSum += winningBoard->numbers[i];
					}
				}
				winningResult = winningSum * winningNumber;
				if ( stop_at_first )
				{
					return winningResult;
				}
				boards.erase( boards.begin() + boardIndex );
				winningBoard = nullptr;
				winningNumber = -1;
			}
			else
			{
				//the called numbers ran out and none of the remaining boards can win
				break;
			}
		}
		return winningResult;
	}

	int32_t part_1( const Input& input )
	{
		return play_bingo( input, true );
	}

	int32_t part_2( const Input& input )
	{
		return play_bingo( input, false );
	}
}

AOC_DAY( 2021, 4, "Giant Squid", parse, part_1, part_2 )
