//\==============================================================================
// Advent of code 2024 Day 4
// Question: https://adventofcode.com/2024/day/4
// Gist:  Ceres Search - A wordsearch problem. Find XMAS in the wordsearch.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <string>
#include <vector>

namespace
{
	struct Wordsearch
	{
		std::vector<std::string> rows;
	};

	Wordsearch parse( std::string_view text )
	{
		Wordsearch ws = {};
		for ( const std::string_view line : aoc::lines( text ) )
		{
			ws.rows.emplace_back( line );
		}
		return ws;
	}

	struct Direction
	{
		int32_t x{};
		int32_t y{};
	};

	const std::vector<Direction> dirs{ {0, -1}, {1,-1}, {1,0}, {1,1},
									   {0, 1}, {-1,1}, {-1,0}, {-1,-1} };

	uint64_t part_1( const Wordsearch& ws )
	{
		//Look through the wordsearch and find all occurrences of XMAS
		uint64_t count{};
		const std::string xmas = "XMAS";

		const auto row_len = static_cast<int32_t>( ws.rows[0].length() );
		const auto row_count = static_cast<int32_t>( ws.rows.size() );

		for ( int32_t r = 0; r < row_count; ++r )
		{
			for ( int32_t c = 0; c < row_len; ++c )
			{
				if ( size_t p = 0; ws.rows[r][c] == xmas[p] )
				{
					//Get neighbouring indexes and find remaining 'MAS'
					for ( auto [x, y] : dirs )
					{
						p = 1;
						int32_t nc{ 0 }; int32_t nr{ 0 };
						for ( nc = c + x, nr = r + y; nc >= 0 && nc < row_len && nr >= 0 && nr < row_count; nc += x, nr += y )
						{
							if ( ws.rows[nr][nc] == xmas[p] )
							{
								++p;
								if ( p == xmas.length() )
								{
									++count;
									break;
								}
								continue;
							}
							break;
						}
					}
				}
			}
		}
		return count;
	}

	const std::vector<Direction> dir_pair{ {1, -1}, {1,1} };

	uint64_t part_2( const Wordsearch& ws )
	{
		//Look through the wordsearch and find all occurrences of Overlapped MAS x MAS in the shape of an X
		uint64_t count{};

		const auto row_len = static_cast<int32_t>( ws.rows[0].length() );
		const auto row_count = static_cast<int32_t>( ws.rows.size() );

		for ( int32_t r = 0; r < row_count; ++r )
		{
			for ( int32_t c = 0; c < row_len; ++c )
			{
				if ( ws.rows[r][c] == 'A' )
				{
					int32_t found_mas_count = 0;
					//Get neighbouring indexes and find remaining 'MAS'
					for ( auto [x, y] : dir_pair )
					{
						const auto mc = c - x; const auto mr = r - y; //1 grid location forward
						const auto sc = c + x; const auto sr = r + y; //1 grid location backward
						if ( mc >= 0 && mc < row_len && mr >= 0 && mr < row_count &&
							sc >= 0 && sc < row_len && sr >= 0 && sr < row_count )
						{
							if ( ws.rows[mr][mc] == 'M' && ws.rows[sr][sc] == 'S' ||
								ws.rows[mr][mc] == 'S' && ws.rows[sr][sc] == 'M' )
							{
								++found_mas_count;
							}
						}
					}
					if ( found_mas_count == 2 )
					{
						++count;
					}
				}
			}
		}

		return count;
	}
}

AOC_DAY( 2024, 4, "Ceres Search", parse, part_1, part_2 )
