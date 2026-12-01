//\==============================================================================
// Advent of code 2022 Day 2
// Question: https://adventofcode.com/2022/day/2
// Gist:  Rock Paper Scissors - Play Rock, Paper, Scissors with elves, you have a cheat sheet to winning
// Input data: A = Rock, B = Paper, C = Scissors
//             X, Y, Z dependent on part of the question
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace
{
	std::vector<std::string> parse( std::string_view text )
	{
		std::vector<std::string> hands;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			hands.emplace_back( line );
		}
		return hands;
	}

	uint32_t part_1( const std::vector<std::string>& input )
	{
		std::map< std::string, int32_t > part_1_hand_values;
		//They Choose Rock
		part_1_hand_values["A X"] = 1 + 3;	//You choose rock,    3 points for draw
		part_1_hand_values["A Y"] = 2 + 6;	//You choose paper,   6 points for win
		part_1_hand_values["A Z"] = 3 + 0;	//You choose scissors,0 points for loss
		//They Choose Paper
		part_1_hand_values["B X"] = 1 + 0;	//You choose rock,    0 points for loss
		part_1_hand_values["B Y"] = 2 + 3;	//You choose paper,   3 points for draw
		part_1_hand_values["B Z"] = 3 + 6;	//You choose scissors,6 points for win
		//They Choose Scissors
		part_1_hand_values["C X"] = 1 + 6;	//You choose rock,    6 points for win
		part_1_hand_values["C Y"] = 2 + 0;	//You choose paper,   0 points for loss
		part_1_hand_values["C Z"] = 3 + 3;	//You choose scissors,3 points for draw

		// uint32 to keep track of the running total for scores
		uint32_t part_1_scores = 0;
		for ( const std::string& line : input )
		{
			//use the line string as a key into a map of possible scores
			part_1_scores += part_1_hand_values[line];
		}
		//Part 1 - Using map of scores for X/Y/Z for part 1 to sum the scores
		return part_1_scores;
	}

	uint32_t part_2( const std::vector<std::string>& input )
	{
		std::map< std::string, int32_t > part_2_hand_values;
		//They Choose Rock
		part_2_hand_values["A X"] = 3 + 0;	//You Need to lose 3 points for choosing scissors
		part_2_hand_values["A Y"] = 1 + 3;	//You need to draw 1 point  for choosing rock
		part_2_hand_values["A Z"] = 2 + 6;	//You need to win  2 points for choosing paper
		//They Choose Paper
		part_2_hand_values["B X"] = 1 + 0;	//You Need to lose 1 point for choosing rock
		part_2_hand_values["B Y"] = 2 + 3;	//You need to draw 2 points for choosing paper
		part_2_hand_values["B Z"] = 3 + 6;	//You need to win  3 points for choosing scissors
		//They Choose Scissors
		part_2_hand_values["C X"] = 2 + 0;	//You Need to lose 2 points for choosing paper
		part_2_hand_values["C Y"] = 3 + 3;	//You need to draw 3 points for choosing scissors
		part_2_hand_values["C Z"] = 1 + 6;	//You need to win  1 point for choosing rock

		uint32_t part_2_scores = 0;
		for ( const std::string& line : input )
		{
			part_2_scores += part_2_hand_values[line];
		}
		//Part 2 - Using map of scores for X/Y/Z for part 2 to sum the scores
		return part_2_scores;
	}
}

AOC_DAY( 2022, 2, "Rock Paper Scissors", parse, part_1, part_2 )
