#pragma once

// Small parsing helpers shared by every day.

#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace aoc
{
	// Splits on a delimiter, keeping empty pieces.
	inline std::vector<std::string_view> split( std::string_view text, const char delimiter )
	{
		std::vector<std::string_view> pieces;
		size_t start = 0;
		while ( true )
		{
			const size_t end = text.find( delimiter, start );
			pieces.push_back( text.substr( start, end - start ) );
			if ( end == std::string_view::npos )
			{
				return pieces;
			}
			start = end + 1;
		}
	}

	// Splits into lines, dropping '\r' and empty lines.
	inline std::vector<std::string_view> lines( std::string_view text )
	{
		std::vector<std::string_view> result;
		for ( std::string_view line : split( text, '\n' ) )
		{
			if ( !line.empty() && line.back() == '\r' )
			{
				line.remove_suffix( 1 );
			}
			if ( !line.empty() )
			{
				result.push_back( line );
			}
		}
		return result;
	}

	inline std::string_view trim( std::string_view text )
	{
		constexpr std::string_view whitespace = " \t\r\n";
		const size_t first = text.find_first_not_of( whitespace );
		if ( first == std::string_view::npos )
		{
			return {};
		}
		const size_t last = text.find_last_not_of( whitespace );
		return text.substr( first, last - first + 1 );
	}

	// Parses a whole integer, throwing on anything that isn't one.
	template <typename T = int64_t>
	T to_number( std::string_view text )
	{
		text = trim( text );
		T value{};
		const auto [end, error] = std::from_chars( text.data(), text.data() + text.size(), value );
		if ( error != std::errc{} || end != text.data() + text.size() )
		{
			throw std::invalid_argument( "not a number: '" + std::string( text ) + "'" );
		}
		return value;
	}

	inline uint64_t power_of_10( uint64_t exponent )
	{
		uint64_t result = 1;
		for ( uint64_t i = 0; i < exponent; ++i )
		{
			result *= 10;
		}
		return result;
	}

	inline uint32_t digit_count( uint64_t value )
	{
		uint32_t digits = 1;
		while( value >= 10 )
		{
			value /= 10;
			digits++;
		}
		return digits;
	}
}
