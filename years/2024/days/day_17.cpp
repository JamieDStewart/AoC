//\==============================================================================
// Advent of code 2024 Day 17
// Question: https://adventofcode.com/2024/day/17
// Gist:  Chronospatial Computer - Run a 3-bit computer's program, then find the register A value that makes it output itself.
// Input data: The three register values, a blank line, then the program
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <array>
#include <cstdint>
#include <queue>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	struct Input
	{
		std::array<int64_t, 3> registers{};
		std::vector<int32_t> program;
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

	// The comma-separated values that parse as integers, skipping any that don't.
	std::vector<int32_t> parse_values( std::string_view text )
	{
		std::vector<int32_t> values;
		for ( const std::string_view value : aoc::split( text, ',' ) )
		{
			try
			{
				values.push_back( aoc::to_number<int32_t>( value ) );
			}
			catch ( const std::invalid_argument& )
			{
			}
		}
		return values;
	}

	Input parse( std::string_view text )
	{
		Input input;
		bool read_program = false;
		size_t reg = 0;
		for ( const std::string_view line : read_lines( text ) )
		{
			if ( !read_program )
			{
				if ( line.empty() )
				{
					read_program = true;
					continue;
				}

				input.registers[reg] = aoc::to_number<int64_t>( line.substr( line.find_last_of( ' ' ) + 1 ) );
				++reg;
			}
			else
			{
				input.program = parse_values( line.substr( line.find_last_of( ' ' ) + 1 ) );
			}
		}
		return input;
	}

	int64_t get_combo_operand( const std::array<int64_t, 3>& registers, const int32_t a )
	{
		switch ( a )
		{
		case 0:
		case 1:
		case 2:
		case 3:
			return a;
		case 4:
			return registers[0];
		case 5:
			return registers[1];
		case 6:
			return registers[2];
		default:
			return -1;
		}
	}

	// C# masks a long's shift count to its low 6 bits; C++ leaves a count of 64 or more undefined.
	int64_t shift_right( const int64_t value, const int64_t count )
	{
		return value >> ( count & 63 );
	}

	// Runs the program, leaving the registers as the program left them.
	std::string run_program( Input& input )
	{
		size_t ip = 0;
		std::vector<int32_t> output;
		while ( ip < input.program.size() )
		{
			const int64_t combo_operand = get_combo_operand( input.registers, input.program[ip + 1] );

			switch ( input.program[ip] )
			{
			case 0: // adv instruction performs division
				input.registers[0] = shift_right( input.registers[0], combo_operand );
				ip += 2;
				break;
			case 1: // bxl instruction performs and xor on register B
				input.registers[1] ^= input.program[++ip];
				++ip;
				break;
			case 2: //bst operand modulo 8
				input.registers[1] = combo_operand % 8;
				ip += 2;
				break;
			case 3: //jnz jump non zero - if a != 0 jump increase pc by 1.
				if ( input.registers[0] != 0 )
				{
					ip = static_cast<size_t>( input.program[++ip] );
				}
				else
				{
					ip += 2;
				}
				break;
			case 4: //bxc bitwise or of register b & c
				input.registers[1] ^= input.registers[2];
				ip += 2;
				break;
			case 5: //out outputs the value of the operand mod 8
				output.push_back( static_cast<int32_t>( combo_operand % 8 ) );
				ip += 2;
				break;
			case 6: //bdv
				input.registers[1] = shift_right( input.registers[0], combo_operand );
				ip += 2;
				break;
			case 7:
				input.registers[2] = shift_right( input.registers[0], combo_operand );
				ip += 2;
				break;
			default:
				break;
			}
		}

		std::string part_1_total;
		for ( size_t i = 0; i < output.size(); ++i )
		{
			if ( i > 0 )
			{
				part_1_total += ',';
			}
			part_1_total += std::to_string( output[i] );
		}
		return part_1_total;
	}

	std::string part_1( const Input& input )
	{
		Input computer = input;
		return run_program( computer );
	}

	int64_t part_2( const Input& input )
	{
		Input computer = input;
		//The program is meant to recreate itself find the right value for register a that does this.
		//If we run the program with register a set to a value of 0 -> 7 it will produce the last output for the program for some of those values
		//if we take that correct output and shift it left 3 places and then run again for 0 -> 7 we will get the last two outputs
		//we can loop this to produce the correct value for the program.
		std::queue<std::pair<int64_t, size_t>> register_a_values;
		register_a_values.emplace( 0, computer.program.size() - 1 );
		int64_t reg = 0;
		while ( !register_a_values.empty() )
		{
			const auto [current_a, output_index] = register_a_values.front();
			register_a_values.pop();
			//only uses 3 bit values so loop from 0->7
			for ( int64_t i = 0; i < 8; ++i )
			{
				reg = ( current_a << 3 ) + i;
				computer.registers[0] = reg;
				const std::vector<int32_t> result = parse_values( run_program( computer ) );
				//assess if the output is equal from the offset point
				if ( result.size() != computer.program.size() - output_index ) break;
				bool equal = true;
				for ( size_t o = 0; o < result.size(); ++o )
				{
					if ( result[o] != computer.program[output_index + o] )
					{
						equal = false;
						break;
					}
				}

				if ( equal ) //this value works so far so add it to the queue to test
				{
					if ( output_index == 0 )
					{
						register_a_values = {};
						break;
					}
					register_a_values.emplace( reg, output_index - 1 );
				}
			}
		}
		//we have found the value for register A that duplicates the program
		return reg;
	}
}

AOC_DAY( 2024, 17, "Chronospatial Computer", parse, part_1, part_2 )
