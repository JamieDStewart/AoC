//\==============================================================================
// Advent of code 2015 Day 4
// Question: https://adventofcode.com/2015/day/4
// Gist:  The Ideal Stocking Stuffer - Santa's MD5 Checksum
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include "hl_md5wrapper.h"

#include <cstdint>
#include <format>
#include <string>

namespace
{
	std::string parse( std::string_view text )
	{
		return std::string( aoc::trim( text ) );
	}

	// First number whose MD5 of key+number passes the check on its leading digest bytes.
	template <typename Predicate>
	uint64_t find_hash( const std::string& key, Predicate&& is_match )
	{
		md5wrapper md5;
		unsigned char buffer[16] = {};
		for ( uint64_t i = 0;; ++i )
		{
			md5.getHashString( std::format( "{0}{1}", key, i ), buffer );
			if ( is_match( buffer ) )
			{
				return i;
			}
		}
	}

	uint64_t part_1( const std::string& input )
	{
		// five leading zero hex digits
		return find_hash( input, [] ( const unsigned char* digest ) { return digest[0] == 0 && digest[1] == 0 && digest[2] <= 0x0F; } );
	}

	uint64_t part_2( const std::string& input )
	{
		// six leading zero hex digits
		return find_hash( input, [] ( const unsigned char* digest ) { return digest[0] == 0 && digest[1] == 0 && digest[2] == 0; } );
	}
}

AOC_DAY( 2015, 4, "Stocking Stuffer", parse, part_1, part_2 )
