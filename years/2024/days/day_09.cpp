//\==============================================================================
// Advent of code 2024 Day 9
// Question: https://adventofcode.com/2024/day/9
// Gist:  Disk Fragmenter - Compact a disk map by moving file blocks into free space,
//        block by block (part 1) or whole files at a time (part 2), then checksum it.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
	using DiskMap = std::vector<int32_t>;

	DiskMap parse( std::string_view text )
	{
		DiskMap dm = {};
		for ( const char p : aoc::lines( text ).front() )
		{
			dm.push_back( p - '0' );
		}
		return dm;
	}

	int64_t part_1( const DiskMap& dm )
	{
		//modify the disk map to individual blocks and empty spaces
		std::vector<int32_t> block_map{};
		for ( int32_t i = 0; i < static_cast<int32_t>( dm.size() ); ++i )
		{
			const auto file_id = ( i % 2 == 0 ) ? i / 2 : -1;
			for ( int32_t j = 0; j < dm[i]; ++j )
			{
				block_map.push_back( file_id );
			}
		}
		//restructure block layout to remove empty spaces with data from end of block
		auto last_index = static_cast<int32_t>( block_map.size() );
		int64_t total = 0;
		for ( int32_t i = 0; i < last_index; ++i )
		{
			if ( block_map[i] == -1 )
			{
				//find the last index in the file that is not -1 and swap these two values
				for ( auto j = last_index - 1; j > i; --j )
				{
					if ( block_map[j] == -1 ) continue;
					std::swap( block_map[i], block_map[j] );
					last_index = j;
					total += static_cast<int64_t>( i ) * block_map[i];
					break;
				}
			}
			else
			{
				total += static_cast<int64_t>( i ) * block_map[i];
			}
		}
		return total;
	}

	struct FreeSpace
	{
		int32_t location = 0;
		int32_t size = 0;
	};

	struct UsedSpace
	{
		int32_t location = 0;
		int32_t file_id = 0;
		int32_t size = 0;
	};

	int64_t part_2( const DiskMap& dm )
	{
		//modify the disk map to individual blocks and empty spaces
		std::vector<FreeSpace> freespaces{};
		std::vector<UsedSpace> used_blocks{};
		auto index = 0;
		for ( int32_t i = 0; i < static_cast<int32_t>( dm.size() ); ++i )
		{
			const auto file_id = ( i % 2 == 0 ) ? i / 2 : -1;
			if ( file_id == -1 )
			{
				freespaces.push_back( { index, dm[i] } );
			}
			else
			{
				used_blocks.push_back( { index, file_id, dm[i] } );
			}

			index += dm[i];
		}
		//reverse the memory blocks
		std::ranges::reverse( used_blocks );
		int64_t total = 0;
		for ( auto& b : used_blocks ) // iterate over all blocks
		{
			for ( auto& f : freespaces ) //find free space large enough to move block to
			{
				if ( f.location > b.location ) break; //early out on the iteration
				if ( f.size >= b.size )
				{
					b.location = f.location;
					f.size -= b.size;
					f.location += b.size;
				}
			}

			for ( auto i = b.location; i < b.location + b.size; ++i )
			{
				total += static_cast<int64_t>( i ) * b.file_id;
			}
		}

		return total;
	}
}

AOC_DAY( 2024, 9, "Disk Fragmenter", parse, part_1, part_2 )
