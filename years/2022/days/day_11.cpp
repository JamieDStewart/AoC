//\==============================================================================
// Advent of code 2022 Day 11
// Question: https://adventofcode.com/2022/day/11
// Gist:  Monkey in the Middle - monkeys throw some items about
// Input data: monkey id, items held, operation, outcome
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <numeric>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

namespace
{
	struct monkey
	{
		std::queue<int64_t> items{};
		int64_t test_value{};
		int64_t operation_value;
		int64_t throw_to_monkey[2];
		enum operation_symbol
		{
			ADD,
			MUL,
			SQR
		};
		operation_symbol op_symbol{};

		int64_t inspection_count{};

		[[nodiscard]] int64_t operation( const int64_t old ) const
		{
			switch ( op_symbol )
			{
			case ADD:
				return old + operation_value;
			case MUL:
				return old * operation_value;
			case SQR:
				return old * old;
			}
			return 0;
		}

		[[nodiscard]] bool test( const int64_t value ) const
		{
			return ( ( value % test_value ) == 0 );
		}
	};

	namespace keys
	{
		static const std::string monkey = "monkey";
	}

	//if the worry factor is old * old this will find all positions of the word 'old' within the supplied string.
	//If this value is greater than 1 then string is old * old or old^2.
	bool is_old_squared( std::string& equation_rhs )
	{
		//search first on old * old by finding two instances of the old string
		size_t pos{};
		int8_t old_count{};
		while ( ( pos = equation_rhs.find( "old", pos ) ) != std::string::npos )
		{
			++old_count;
			pos += 3;
		}
		return ( old_count > 1 );
	}

	//Find the position of the last operation code within a string
	bool find_operation_symbol( const char op_code, std::string& equation_rhs )
	{
		const size_t pos = equation_rhs.find( op_code );
		return ( pos != std::string::npos );
	}

	//processes input lines and populates the monkeys
	std::vector<monkey> parse( std::string_view text )
	{
		std::vector<monkey> monkeys;
		const std::vector<std::string_view> file_lines = aoc::lines( text );
		size_t next_line = 0;
		// stands in for std::getline: hands back the next line, or false at the end of the input
		auto get_line = [&file_lines, &next_line]( std::string& line )
		{
			if ( next_line >= file_lines.size() )
			{
				return false;
			}
			line = file_lines[next_line++];
			return true;
		};

		for ( std::string line; get_line( line ); )
		{
			std::transform( line.begin(), line.end(), line.begin(),
							[]( unsigned char c ){ return static_cast<char>( std::tolower( c ) ); } );

			std::string key = line.substr( 0, line.find_first_of( " :" ) );
			if ( key == keys::monkey )
			{
				//append a new monkey to the list
				monkeys.push_back( {} );
				//Next line in the file is the items the monkey is carrying
				if ( std::string items; get_line( items ) )
				{
					//list of comma separated numbers populate the monkey's item vector
					std::string numbers_string = items.substr( items.find_last_of( ':' ) + 1 );
					//as string stream is designed to work with spaces as separation characters in streaming to values replace ',' with spaces
					std::replace( numbers_string.begin(), numbers_string.end(), ',', ' ' );
					std::stringstream ss( numbers_string );
					int64_t item_id{};
					while ( ss >> item_id )
					{
						monkeys.back().items.push( item_id );
					}
				}
				//Next comes the equation
				if ( std::string equation; get_line( equation ) )
				{
					std::string equation_rhs = equation.substr( equation.find_last_of( '=' ) + 1 );
					//find the occurance of symbols in the substring
					if ( is_old_squared( equation_rhs ) )
					{
						monkeys.back().op_symbol = monkey::SQR;
					}
					else if ( find_operation_symbol( '+', equation_rhs ) )
					{
						monkeys.back().op_symbol = monkey::ADD;
						monkeys.back().operation_value = aoc::to_number<int64_t>( equation_rhs.substr( equation_rhs.find_last_of( '+' ) + 1 ) );
					}
					else if ( find_operation_symbol( '*', equation_rhs ) )
					{
						monkeys.back().op_symbol = monkey::MUL;
						monkeys.back().operation_value = aoc::to_number<int64_t>( equation_rhs.substr( equation_rhs.find_last_of( '*' ) + 1 ) );
					}
				}
				//Next line is evaluation test
				if ( std::string test; get_line( test ) )
				{
					monkeys.back().test_value = aoc::to_number<int64_t>( test.substr( test.find_last_of( ' ' ) + 1 ) );
				}
				//next is the outcomes for the test
				for ( auto const i : { 0, 1 } )
				{
					if ( std::string throw_to_monkey; get_line( throw_to_monkey ) )
					{
						monkeys.back().throw_to_monkey[i] = aoc::to_number<int64_t>( throw_to_monkey.substr( throw_to_monkey.find_last_of( ' ' ) + 1 ) );
					}
				}
			}
		}
		return monkeys;
	}

	int64_t carry_out_monkey_business_for_rounds( int64_t num_rounds, std::vector<monkey> monkeys, int64_t relief )
	{
		for ( int64_t r{}; r < num_rounds; ++r )
		{
			//now perform the round for each monkey
			//for each
			//   Monkey inspects item: worry level = operation(item_value)
			//	 worry level / relief
			//	 monkey evaluates worry level if test true throw_to_monkey[0] else throw_to_monkey[1] (throw worry level for item)
			for ( auto& monkey : monkeys )
			{
				//for each item
				while ( !monkey.items.empty() )
				{
					++monkey.inspection_count;
					int64_t worry_level{};
					if ( relief == 3 ) //Part 1 - there is relief when monkey finishes with item
					{
						worry_level = monkey.operation( monkey.items.front() ) / relief;
					}
					else // part 2 - there is no relief, use mod with relief value to prevent overflow
					{
						worry_level = monkey.operation( monkey.items.front() ) % relief;
					}
					monkey.items.pop();

					monkeys[monkey.throw_to_monkey[!monkey.test( worry_level )]].items.push( worry_level );
				}
			}
		}
		//sort the monkeys based on inspection count
		std::sort( monkeys.begin(), monkeys.end(), []( const monkey& a, const monkey& b ){ return a.inspection_count > b.inspection_count; } );
		return monkeys[0].inspection_count * monkeys[1].inspection_count;
	}

	int64_t part_1( const std::vector<monkey>& monkeys )
	{
		//Part 1 - relief is used to reduce the level of worry by 1/3rd
		return carry_out_monkey_business_for_rounds( 20, monkeys, 3 );
	}

	int64_t part_2( const std::vector<monkey>& monkeys )
	{
		//Part 2 - There is no relief, but item worry amounts will soar so find lowest common multiple and use mod to keep the worry amount within 64 bit boundaries.
		//work out mod value for part 2 to limit worry -- get lowest common multiple of test values
		// as values are all prime simply multiply values together.
		int64_t mod = std::accumulate( monkeys.begin(), monkeys.end(), 1ll, []( const int64_t & a, const monkey& b ){ return a * b.test_value; } );
		return carry_out_monkey_business_for_rounds( 10000, monkeys, mod );
	}
}

AOC_DAY( 2022, 11, "Monkey in the Middle", parse, part_1, part_2 )
