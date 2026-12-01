//\==============================================================================
// Advent of code 2022 Day 8
// Question: https://adventofcode.com/2022/day/8
// Gist:  Treetop Tree House - Count the number of visible trees in a grid
// Input data: A matrix of tree heights represented by a single character 0-9
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include "vec2.h"

#include <cstdint>
#include <numeric>
#include <vector>

namespace
{
	struct Input
	{
		//forest 2D array of int8_t values
		std::vector<int8_t> forest_grid;
		int32_t rows{};
		int32_t cols{};
	};

	void populate_forest( std::vector<int8_t>& forest, int32_t cols, const std::vector<std::string_view>& file_lines )
	{
		int32_t current_row = 0;
		//process each line of the file and populate the forest grid
		for ( const std::string_view line : file_lines )
		{
			int32_t current_column{};
			for ( const char c : line )
			{
				const int8_t tree_height = static_cast<int8_t>( c - '0' );
				forest[current_column + ( current_row * cols )] = tree_height;
				++current_column;
			}
			++current_row;
		}
	}

	void scan_through_grid_section( const int8_t* grid, const vec2 start_pos, const vec2 direction, const vec2 size, std::vector<uint8_t>& visible_trees )
	{
		vec2 current_pos = start_pos;
		int8_t current_height_max = -1;

		//do this until we reach an edge or find a tree that's too tall
		do
		{
			const int32_t index = current_pos.y + ( current_pos.x * size.y );
			const int8_t tree_height = grid[index];
			if ( tree_height > current_height_max )
			{
				current_height_max = tree_height;
				visible_trees[index] = 1;
				if ( current_height_max == 9 ) { break; }
			}
			current_pos = current_pos + direction;
		}
		while ( current_pos.x >= 0 && current_pos.y >= 0 && current_pos.x < size.x && current_pos.y < size.y );
	}

	void scan_through_grid( const int8_t* grid, const vec2 size, std::vector<uint8_t>& visible_trees )
	{
		//for all rows
		for ( int32_t r = 0; r < size.x; ++r )
		{
			scan_through_grid_section( grid, { r,0 }, { 0,1 }, size, visible_trees );
			scan_through_grid_section( grid, { size.x - 1 - r, size.y - 1 }, { 0,-1 }, size, visible_trees );
		}
		//for all columns
		for ( int32_t c = 0; c < size.y; ++c )
		{
			scan_through_grid_section( grid, { 0,c }, { 1,0 }, size, visible_trees );
			scan_through_grid_section( grid, { size.x - 1, size.y - 1 - c }, { -1,0 }, size, visible_trees );
		}
	}

	int32_t trees_visible_from_location_in_direction( const int8_t* grid, const vec2 start_pos, const vec2 direction, const vec2 size )
	{
		int32_t visible_trees = 0;
		vec2 current_pos = start_pos;
		const int8_t start_tree_height = grid[start_pos.y + ( start_pos.x * size.y )];
		int8_t tree_height = 0;
		//do this until we reach an edge or find a tree that's too tall
		do
		{
			current_pos = current_pos + direction;
			if ( current_pos.x < 0 || current_pos.y < 0 || current_pos.x >= size.x || current_pos.y >= size.y )
			{
				break;
			}
			visible_trees++;

			const int32_t index = current_pos.y + ( current_pos.x * size.y );
			tree_height = grid[index];
		}
		while ( tree_height < start_tree_height );
		return visible_trees;
	}

	int32_t get_location_with_highest_visibility( const int8_t* grid, const vec2 size )
	{
		int32_t max_visibility = -1;
		//for all rows
		for ( int32_t r = 0; r < size.x; ++r )
		{
			//for all columns
			for ( int32_t c = 0; c < size.y; ++c )
			{
				const int32_t north = trees_visible_from_location_in_direction( grid, { r,c }, { -1,0 }, size );
				const int32_t east = trees_visible_from_location_in_direction( grid, { r,c }, { 0,1 }, size );
				const int32_t south = trees_visible_from_location_in_direction( grid, { r,c }, { 1,0 }, size );
				const int32_t west = trees_visible_from_location_in_direction( grid, { r,c }, { 0,-1 }, size );

				const int32_t visibility = north * south * east * west;
				if ( visibility > max_visibility )
				{
					max_visibility = visibility;
				}
			}
		}
		return max_visibility;
	}

	Input parse( std::string_view text )
	{
		Input input;
		const std::vector<std::string_view> file_lines = aoc::lines( text );
		//Get the total number of lines in the input file
		input.rows = static_cast<int32_t>( file_lines.size() );
		//get the total number of columns in the input file
		input.cols = file_lines.empty() ? 0 : static_cast<int32_t>( file_lines.front().length() );
		//Create a 2D array of num_rows by num_cols
		input.forest_grid.resize( static_cast<size_t>( input.rows ) * input.cols );
		populate_forest( input.forest_grid, input.cols, file_lines );
		return input;
	}

	int32_t part_1( const Input& input )
	{
		//use a vector as a bitset to enable single values as visible trees
		std::vector< uint8_t > visible_trees( static_cast<size_t>( input.rows ) * input.cols );
		//Go through the grid and mark trees as being visible
		scan_through_grid( input.forest_grid.data(), { input.rows, input.cols }, visible_trees );

		const int32_t visible_count = std::accumulate( visible_trees.begin(), visible_trees.end(), 0 );
		//Trees Visible
		return visible_count;
	}

	int32_t part_2( const Input& input )
	{
		const int32_t max_visibility = get_location_with_highest_visibility( input.forest_grid.data(), { input.rows, input.cols } );
		//Max Trees Visible
		return max_visibility;
	}
}

AOC_DAY( 2022, 8, "Treetop Tree House", parse, part_1, part_2 )
