//\==============================================================================
// Advent of code 2022 Day 5
// Question: https://adventofcode.com/2022/day/5
// Gist:  Supply Stacks - Unpacking the cargo, towers of hanoi style problem
// Input data: picture of stacks, [1] [2] [3] ... [n] with crates on each
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <stack>
#include <string>
#include <vector>

namespace
{
	//======================================================================
	//Structure to hold instructions in the form of:
	// n: number of crates to move
	// x: stack to move from
	// y: stack to move to.
	//======================================================================
	struct instructions
	{
		int32_t n;
		int32_t x;
		int32_t y;
	};

	struct Input
	{
		// a vector of stacks
		std::vector< std::stack< char > > dock_stacks;
		//vector containing all the instructions to process
		std::vector< instructions > crane_instructions;
	};

	//Function for reading how many stacks there are from the file
	//This could have been done by simply counting the number of spaces on a line it turns out. But hey I want to make use of that
	//line from the input file
	int32_t get_number_of_dock_stacks( const std::vector<std::string_view>& file_lines )
	{
		for ( const std::string_view line : file_lines )
		{
			//does the line have numbers on it?
			//The line indicating stack count starts with "  1"
			if ( line.length() > 0 && line[1] == '1' )
			{
				//we have found the line indicating number of stacks
				return aoc::to_number<int32_t>( line.substr( line.find_last_not_of( " \n" ) ) );
			}
		}
		return 0;
	}

	//Read the file and push the correct items on to the correct stacks
	//returns the index of the line after the dock number stacks
	size_t populate_dock_stacks( std::vector< std::stack< char > >& dock_stacks, int32_t number_of_stacks, const std::vector<std::string_view>& file_lines )
	{
		//populate stack vector
		for ( int32_t i = 0; i < number_of_stacks; ++i )
		{
			dock_stacks.emplace_back( std::stack< char >() );
		}

		size_t line_index = 0;
		for ( ; line_index < file_lines.size(); ++line_index )
		{
			const std::string_view line = file_lines[line_index];
			if ( line.length() > 0 && line[1] == '1' )
			{
				//if we get to this point we are back at the dock number stacks
				++line_index;
				break;
			}
			int32_t stack_id{};
			for ( size_t i = 1; i < line.length(); ++stack_id, i += 4 )
			{
				if ( line[i] != ' ' )
				{
					dock_stacks[stack_id].push( line[i] );
				}
			}
		}
		//each stack is in the reverse order so loop through each stack and reverse the order of items
		for ( size_t i = 0; i < dock_stacks.size(); ++i )
		{
			std::stack< char > temp;
			while ( !dock_stacks[i].empty() )
			{
				temp.push( dock_stacks[i].top() );
				dock_stacks[i].pop();
			}
			dock_stacks[i] = temp;
		}
		return line_index;
	}

	//get all of the instructions out of the file and into our instructions structure style.
	void populate_instructions( std::vector< instructions >& crane_instructions, const std::vector<std::string_view>& file_lines, size_t first_line )
	{
		for ( size_t line_index = first_line; line_index < file_lines.size(); ++line_index )
		{
			const std::string_view line = file_lines[line_index];
			if ( line.length() )
			{
				//instructions take the form of "move n from x to y", so the numbers are every second word
				const std::vector<std::string_view> words = aoc::split( line, ' ' );
				const int32_t n = aoc::to_number<int32_t>( words.at( 1 ) );
				const int32_t x = aoc::to_number<int32_t>( words.at( 3 ) );
				const int32_t y = aoc::to_number<int32_t>( words.at( 5 ) );

				crane_instructions.push_back( { n, x, y } );
			}
		}
	}

	//process the instructions
	void crate_mover_9000( std::vector< std::stack< char > >& dock_stacks, const std::vector< instructions >& crane_instructions )
	{
		for ( const auto& instruction : crane_instructions )
		{
			int32_t n = instruction.n;
			while ( n )
			{
				dock_stacks[instruction.y - 1].push( dock_stacks[instruction.x - 1].top() );
				dock_stacks[instruction.x - 1].pop();
				--n;
			}
		}
	}

	//process the instructions for part_2
	void crate_mover_9001( std::vector< std::stack< char > >& dock_stacks, const std::vector< instructions >& crane_instructions )
	{
		for ( const auto& instruction : crane_instructions )
		{
			int32_t n = instruction.n;
			std::stack<char> temp{};
			while ( n )
			{
				temp.push( dock_stacks[instruction.x - 1].top() );
				dock_stacks[instruction.x - 1].pop();
				--n;
			}
			while ( !temp.empty() )
			{
				dock_stacks[instruction.y - 1].push( temp.top() );
				temp.pop();
			}
		}
	}

	std::string items_on_top_of_stacks( const std::vector< std::stack< char > >& dock_stacks )
	{
		std::string items;
		for ( auto& stack : dock_stacks )
		{
			items.push_back( stack.top() );
		}
		return items;
	}

	Input parse( std::string_view text )
	{
		Input input;
		const std::vector<std::string_view> file_lines = aoc::lines( text );
		//get the number of stacks required from the input file
		const int32_t number_of_stacks = get_number_of_dock_stacks( file_lines );

		//populate the number of stacks with data from the input file
		const size_t first_instruction_line = populate_dock_stacks( input.dock_stacks, number_of_stacks, file_lines );

		//gather the instructions
		populate_instructions( input.crane_instructions, file_lines, first_instruction_line );
		return input;
	}

	std::string part_1( const Input& input )
	{
		std::vector< std::stack< char > > dock_stacks = input.dock_stacks;
		//Now we can process the instructions from the input file
		crate_mover_9000( dock_stacks, input.crane_instructions );
		//Part 1 - What crates are on the top of each stack
		return items_on_top_of_stacks( dock_stacks );
	}

	std::string part_2( const Input& input )
	{
		//create a duplicate of the dock_stack for part 2
		std::vector< std::stack< char > > dock_stacks_part_2 = input.dock_stacks;
		//Part two move multiple crates in the same stack order
		crate_mover_9001( dock_stacks_part_2, input.crane_instructions );
		//Part 2 - What crates are on the top of each stack
		return items_on_top_of_stacks( dock_stacks_part_2 );
	}
}

AOC_DAY( 2022, 5, "Supply Stacks", parse, part_1, part_2 )
