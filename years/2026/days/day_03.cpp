//\==============================================================================
// Advent of code 2026 Day 3
// Question: https://adventofcode.com/2026/day/3
// Gist:  Foggy Forrest -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	struct Input
	{
		std::vector<std::vector<uint8_t>> grid;
		uint64_t width = 0;
	};

	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			// The width of the grid is the length of the first line
			if ( input.width == 0 )
			{
				input.width = line.size();
			}
			// append each character in the line to the grid row as a uint8_t
			std::vector<uint8_t> row;
			for ( const char c : line )
			{
				row.push_back( c == '#' ? 1 : 0 );
			}
			input.grid.push_back( row );
		}
		return input;
	}

	uint64_t part_1( const Input& input )
	{
		uint64_t total_squares = 0;
		//the grid contains a 2D map of the forest, where each cell is either a tree (1) or empty (0)
		//squares are bound to axis and can be sized from 1x1 up to grid.size() x grid.size()
		//iterate over teh grid and count the number of squares that have trees at each corner
		for( uint64_t y = 0; y < input.width-1; ++y )
		{
			for( uint64_t x = 0; x < input.width-1; ++x )
			{
				//skip empty cells
				if( input.grid[y][x] == 0 ){continue;}
				
				//squares can be sizes from 1x1 up to the minimum of the remaining width and height
				uint64_t max_size = std::min( input.width - x, input.width - y ) -1;
				for( uint64_t size = 1; size <= max_size; ++size )
				{
					//check if the corners of the square are trees
					if( input.grid[y][x] == 1 && input.grid[y][x+size] == 1 && input.grid[y+size][x] == 1 && input.grid[y+size][x+size] == 1 )
					{
						total_squares++;
					}
				}
			}
		}
		
		
		return total_squares;
	}

	uint64_t part_2( const Input& input )
	{
		uint64_t total_squares = 0;
		//the grid contains a 2D map of the forest, where each cell is either a tree (1) or empty (0)
		//squares are not bound to axis and can be rotated, squares are sized from 1x1 up to grid.size() x grid.size()
		//iterate over teh grid and count the number of squares that have trees at each corner
		for( uint64_t y = 0; y < input.width-1; ++y )
		{
			for( uint64_t x = 0; x < input.width-1; ++x )
			{
				//skip empty cells
				if( input.grid[y][x] == 0 ){continue;}
				//use delta x and delta y to define the size of the square, starting with 1x1 and increasing
				for( uint64_t dx = 1; dx < input.width-x; ++dx )
				{
					if( x + dx >= input.width ){break;}
					// delta y starts from 0 so the axis aligned square is counted, and increases until the square would go out of bounds
					for( uint64_t dy = 0; dy < input.width-y; ++dy)
					{
						//dy cannot exceed dx, otherwise it's not a square
						if( dy > x ){break;}
						// y + dx + dy must be lower then width of the grid
						if( y + dx + dy >= input.width ){break;}
						//perpendicular directions (-y, x) used to find the other two corens of the square
						auto corner_sum = input.grid[y+dy][x+dx];
						corner_sum += input.grid[y+dy+dx][x+dx-dy];
						corner_sum += input.grid[y+dx][x-dy];
						//already know that input.grid[y][x] == 1, so coner_sum == 3 means that all corners are trees
						if( corner_sum == 3 )
						{
							total_squares++;
						}
					}
				}
			}
		}
		return total_squares;
	}
}

AOC_DAY( 2026, 3, "Foggy Forrest", parse, part_1, part_2 )
