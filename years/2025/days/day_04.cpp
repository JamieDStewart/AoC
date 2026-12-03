//\==============================================================================
// Advent of code 2025 Day 4
// Question: https://adventofcode.com/2025/day/4
// Gist:  Printing Department -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	using Input = std::vector<std::string>;

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.emplace_back( line );
		}
		return input;
	}

	

	uint64_t part_1( const Input& input )
	{
		uint64_t total = 0;
		//Get the count of neighbours for each element in the input grid
		for( auto y = 0; y < input.size(); ++y)
		{
			const auto row_length = input[y].length();
			for( auto x = 0; x < row_length; ++x)
			{
				if( input[y][x] != '@'){ continue;}

				auto neighbour_count = 0;
				for( int yn = -1; yn <= 1; yn++ )
				{
					if( (yn + y) < 0 || (yn + y) >= input.size() ){continue;}
					for( int xn = -1; xn <= 1; ++xn)
					{
						if( (xn + x) < 0 || (x + xn) >= row_length ){continue;}
						if( (xn+x) == x && (yn+y) == y ){ continue;}
						if( input[y+yn][x+xn] == '@' )
						{
							//space has a neighbour
							neighbour_count++;
						}
					}
				}
				if( neighbour_count < 4 )
				{
					total++;
				}
			}
		}
		return total;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t total = 0;
		//copy input so that it can be modified
		Input copy = input;
		//Get the count of neighbours for each element in the input grid
		for( auto y = 0; y < copy.size(); ++y)
		{
			const auto row_length = copy[y].length();
			for( auto x = 0; x < row_length; ++x)
			{
				if( copy[y][x] != '@'){ continue;}
				
				auto neighbour_count = 0;
				auto upper_neighbours = 0; 
				for( int yn = -1; yn <= 1; yn++ )
				{
					if( (yn + y) < 0 || (yn + y) >= copy.size() ){continue;}
					for( int xn = -1; xn <= 1; ++xn)
					{
						if( (xn + x) < 0 || (x + xn) >= row_length ){continue;}
						if( (xn+x) == x && (yn+y) == y ){ continue;}
						
						if( copy[y+yn][x+xn] == '@' )
						{
							if( yn+y < y){ upper_neighbours++;}
							//space has a neighbour
							neighbour_count++;
						}
					}
				}
				if( neighbour_count < 4 )
				{
					total++;
					//now remove neighbour and rewind to the previous row if there were neighbours in the row above and x-1
					//This bit is a little lazy of me but gets the job done, if the grid was bigger a better solution
					//would be to have pre-computed neighbour counts

					copy[y][x] = '.';
					if( y >= 1 && upper_neighbours != 0){ y--; }
					if( x >= 1 ){ x-=2; }
				}
			}
		}
		return total;
	}
}

AOC_DAY( 2025, 4, "Printing Department", parse, part_1, part_2 )
