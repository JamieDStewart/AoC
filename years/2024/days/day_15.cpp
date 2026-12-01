//\==============================================================================
// Advent of code 2024 Day 15
// Question: https://adventofcode.com/2024/day/15
// Gist:  Warehouse Woes - A robot pushes boxes around a warehouse; part 2 doubles the width so boxes are two tiles wide.
// Input data: The warehouse map, a blank line, then the robot's move commands
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	struct Map
	{
		std::vector<std::string> grid;
		std::pair<int32_t, int32_t> grid_bounds{ 0, 0 };
		std::pair<int32_t, int32_t> current_pos{ 0, 0 };
		std::pair<int32_t, int32_t> starting_pos{ 0, 0 };
		std::string commands;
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

	Map parse( std::string_view text )
	{
		Map m;
		bool read_directions = false;
		int32_t y_pos = 0;
		for ( const std::string_view line : read_lines( text ) )
		{
			if ( line.empty() )
			{
				read_directions = true;
			}
			//Process reading in the map data
			if ( !read_directions )
			{
				std::string arr( line );
				if ( const size_t i = line.find( '@' ); i != std::string_view::npos )
				{
					m.current_pos = { static_cast<int32_t>( i ), y_pos };
					m.starting_pos = { static_cast<int32_t>( i ), y_pos };
					arr[i] = '.';
				}
				m.grid.push_back( arr );
				++y_pos;
			}
			else
			{
				m.commands += line;
			}
		}
		m.grid_bounds = { static_cast<int32_t>( m.grid[0].size() ), y_pos };
		return m;
	}

	struct Direction
	{
		int32_t x;
		int32_t y;
	};

	constexpr std::array<Direction, 4> directions{ { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } } };

	int32_t command_to_direction( const char c )
	{
		int32_t d = ( c == '^' ) ? 0 : -1;
		d = ( c == '>' ) ? 1 : d;
		d = ( c == 'v' ) ? 2 : d;
		d = ( c == '<' ) ? 3 : d;
		return d;
	}

	int64_t part_1( const Map& input )
	{
		// The robot moves boxes around the grid, so work on a copy.
		Map map = input;
		//Using the directions move the robot through the warehouse
		//robots can push boxes of any mass if there is a space beyond to facilitate the move
		for ( const char c : map.commands )
		{
			const Direction dir = directions.at( static_cast<size_t>( command_to_direction( c ) ) );

			auto mp = map.current_pos;
			mp = { mp.first + dir.x, mp.second + dir.y };
			char v = map.grid[mp.second][mp.first];

			if ( v == '.' ) //Just move the damn robot Shinji
			{
				map.current_pos = mp;
			}
			//next item is a barrell can we push it?
			else if ( v == 'O' )
			{
				const auto relocate_pos = mp;
				while ( v != '#' )
				{
					mp = { mp.first + dir.x, mp.second + dir.y }; // move to next square
					v = map.grid[mp.second][mp.first];
					if ( v == '.' )
					{
						map.grid[mp.second][mp.first] = 'O';
						map.grid[relocate_pos.second][relocate_pos.first] = '.';
						map.current_pos = relocate_pos;
						break;
					}
				}
			}
		}

		int64_t part_1_total = 0;
		//walk the map and get teh values for all the locations of
		for ( int32_t y = 0; y < map.grid_bounds.second; ++y )
		{
			for ( int32_t x = 0; x < map.grid_bounds.first; ++x )
			{
				if ( map.grid[y][x] == 'O' )
				{
					part_1_total += y * 100 + x;
				}
			}
		}
		return part_1_total;
	}

	int64_t part_2( const Map& input )
	{
		// The robot moves boxes around the grid, so work on a copy.
		Map map = input;
		//Map needs to be resized according to the rules of the question
		for ( auto& row : map.grid )
		{
			std::string row_string;
			for ( const char c : row )
			{
				switch ( c )
				{
				case '#': row_string += "##"; break;
				case 'O': row_string += "[]"; break;
				case '.': row_string += ".."; break;
				default: break;
				}
			}
			row = row_string;
		}
		map.starting_pos = { map.starting_pos.first * 2, map.starting_pos.second };
		map.current_pos = map.starting_pos;
		//Using the directions move the robot through the warehouse
		//robots can push boxes of any mass if there is a space beyond to facilitate the move
		for ( const char c : map.commands )
		{
			const int32_t d = command_to_direction( c );
			const Direction dir = directions.at( static_cast<size_t>( d ) );

			auto cp = map.current_pos;
			cp = { cp.first + dir.x, cp.second + dir.y };
			const char v = map.grid[cp.second][cp.first];

			if ( v == '.' ) //Just move the damn robot Shinji
			{
				map.current_pos = cp;
			}
			//next item is a barrell can we push it?
			else if ( v == '[' || v == ']' )
			{
				//build a chain of move positions navigating along each effected object until enough spaces are found
				std::vector<std::pair<int32_t, int32_t>> move_list{ cp };
				const auto contains = [&move_list]( const std::pair<int32_t, int32_t>& p ) { return std::find( move_list.begin(), move_list.end(), p ) != move_list.end(); };
				if ( d == 0 || d == 2 ) //if moving vertical add the other half of the box
				{
					if ( v == '[' ) //add the other half of the box
					{
						move_list.emplace_back( cp.first + 1, cp.second );
					}
					else
					{
						move_list.emplace_back( cp.first - 1, cp.second );
					}
				}
				//iterate over the list of objects getting pushed, if we find another object to move then add it to the list
				//if we reach the end of the list then the move is valid
				for ( size_t i = 0; i < move_list.size(); i++ )
				{
					const std::pair<int32_t, int32_t> mp{ move_list[i].first + dir.x, move_list[i].second + dir.y }; // move to next square in x move twice!
					const char nv = map.grid[mp.second][mp.first];
					if ( nv == '#' ) //Move not possible break out of this and empty the move list
					{
						move_list.clear();
						break;
					}
					if ( nv == '[' || nv == ']' ) //found a new object to add to the move list
					{
						if ( !contains( mp ) )
						{
							move_list.push_back( mp );
						}
						if ( d == 0 || d == 2 ) //if moving vertical add the other half of the box
						{
							const char cv = map.grid[move_list[i].second][move_list[i].first];
							if ( nv == '[' && cv == ']' ) //add the other half of the box
							{
								if ( !contains( { mp.first + 1, mp.second } ) )
									move_list.emplace_back( mp.first + 1, mp.second );
							}
							else if ( nv == ']' && cv == '[' )
							{
								if ( !contains( { mp.first - 1, mp.second } ) )
									move_list.emplace_back( mp.first - 1, mp.second );
							}
						}
					}
					// this could be a valid move don't add anything just keep iterating over the list
				}
				if ( !move_list.empty() )
				{
					std::reverse( move_list.begin(), move_list.end() ); //reverse the list and go through it in reverse order
					for ( const auto& move : move_list )
					{
						const char cc = map.grid[move.second][move.first];
						const std::pair<int32_t, int32_t> np{ move.first + dir.x, move.second + dir.y };
						map.grid[move.second][move.first] = '.';
						map.grid[np.second][np.first] = cc;
					}
					cp = map.current_pos;
					cp = { cp.first + dir.x, cp.second + dir.y };
					map.current_pos = cp;
				}
			}
		}

		int64_t part_2_total = 0;
		//walk the map and get the values for all the locations of
		for ( size_t y = 0; y < map.grid.size(); ++y )
		{
			for ( size_t x = 0; x < map.grid[y].size(); ++x )
			{
				if ( map.grid[y][x] == '[' )
				{
					part_2_total += static_cast<int64_t>( y * 100 + x );
				}
			}
		}
		return part_2_total;
	}
}

AOC_DAY( 2024, 15, "Warehouse Woes", parse, part_1, part_2 )
