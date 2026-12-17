//\==============================================================================
// Advent of code 2026 Day 11
// Question: https://adventofcode.com/2026/day/11
// Gist:  Sprawling Warehouse -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace
{
	

	enum Condition
	{
		None = 0,
		Less_Than = 1,
		Greater_Than = 2,
	};

	struct Operation
	{
		int64_t (*fn)(const Operation&, int64_t) = nullptr;
		int64_t value = 0;
		Condition condition = None;
		int64_t conditional_value = 0;
	};

	bool condition_met( const Operation& op, int64_t accumulator)
	{
		switch( op.condition )
		{
			case Less_Than: return accumulator < op.conditional_value;
			case Greater_Than: return accumulator > op.conditional_value;
			case None: break;
		}
		return true;
	}

	int64_t add( const Operation& op, int64_t accumulator)
	{ 
		return condition_met(op, accumulator) ? accumulator + op.value : accumulator; 
	}

	int64_t sub( const Operation& op, int64_t accumulator)
	{ 
		return condition_met(op, accumulator) ? op.value - accumulator : accumulator; 
	}	

	Operation parse_operation( std::string_view line )
	{
		std::istringstream stream{ std::string( line ) };
		// string has the format 
		// "acc = <lhs> <symbol> <rhs>"
		std::string target, equals, lhs, symbol, rhs;
		stream >> target >> equals >> lhs >> symbol >> rhs;

		// if the first part of the lhs of the op is acc this is a '+' op otherwise it's a '-'
		const bool acc_first = lhs == "acc";

		Operation op;
		op.value = std::stoll( acc_first ? rhs : lhs );
		op.fn = ( symbol == "+" ) ? add : sub;
		
		// optional "if acc <comparison> <value>"
		std::string if_word, acc, comparison;
		if( stream >> if_word >> acc >> comparison >> op.conditional_value )
		{
			op.condition = ( comparison == "<" ) ? Less_Than : Greater_Than;
		}

		return op;
	}

	//Input will be a vector of operations
	using Input = std::vector<Operation>;

	Input parse( std::string_view text )
	{
		Input input;
		for( const std::string_view line : aoc::lines( text ) )
		{
			input.push_back( parse_operation( line ) );
		}
		return input;
	}

	int64_t part_1( const Input& input )
	{
		int64_t accumulator = 2026;
		for( const auto& operation : input )
		{
			accumulator = operation.fn( operation, accumulator);
		}
		return accumulator;
	}

	//Many values form an overlapping range of sequential items working with individual values might work for sample but takes too long to complete for
	//real input
	struct Range
	{
		int64_t lo;
		int64_t hi;
	};

	constexpr int64_t LOWEST = std::numeric_limits<int64_t>::min();
	constexpr int64_t HIGHEST = std::numeric_limits<int64_t>::max();

	//If two ranges overlap then convert them into one range
	std::optional<Range> intersect( Range a, Range b)
	{
		Range r{ std::max( a.lo, b.lo), std::min( a.hi, b.hi) };
		if( r.lo > r.hi) { return std::nullopt; }
		return r;
	}

	// returns the range for which the condition is will be valid
	Range taken_range( const Operation& op )
	{
		switch( op.condition )
		{
			case Less_Than: return { LOWEST, op.conditional_value - 1};
			case Greater_Than: return { op.conditional_value + 1, HIGHEST};
			case None: break;
		}
		return {LOWEST, HIGHEST};
	}

	//returns the range that is valid for the op to not have taken place, so original values might fall through.
	Range skipped_range( const Operation& op )
	{
		return op.condition == Less_Than ? Range{ op.conditional_value, HIGHEST } : Range{ LOWEST, op.conditional_value };
	}

	void undo_range( const Operation& op, Range r, std::vector<Range>& out )
	{
		// undo the operation to get potential values then test with conditions (sub op flips the lo/hi values to hi/low )
		const Range pre = (op.fn == add ) ? Range{ r.lo - op.value, r.hi - op.value } : Range{ op.value - r.hi, op.value - r.lo };
		// is there an intersection of the pre ranges and the range covered by the operation that woudl go through because the met the condition?
		if( auto covered = intersect( pre, taken_range(op) ); covered != std::nullopt )
		{
			//there were valid ranges de-reference the optional to get the range
			out.push_back( *covered );
		}
		//if there was a condition that allows the unmodified ranges to pass then this should be added too
		if( op.condition != None )
		{
			if( auto input_ranges = intersect( r, skipped_range(op) ); input_ranges != std::nullopt )
			{
				out.push_back(*input_ranges);
			}
		}
	}

	// Output may produce ranges that overlap and require megring
	void merge( std::vector<Range>& ranges )
	{
		std::ranges::sort(ranges, {}, &Range::lo );
		std::vector<Range> merged;
		for( const Range& r : ranges )
		{
			if( !merged.empty() && r.lo <= merged.back().hi + 1)
			{
				merged.back().hi = std::max(merged.back().hi, r.hi);
			}
			else
			{
				merged.push_back(r);
			}
		}
		ranges = std::move(merged);
	}

	int64_t part_2( const Input& input )
	{
		std::vector<Range> ranges{ { 2026, 2026 } };
		for( const auto& operation : input | std::views::reverse )
		{
			std::vector<Range> results;
			results.reserve( ranges.size() * 2 );
			for( const Range& r : ranges ) { undo_range( operation, r, results ); }
			merge( results );
			ranges = std::move( results );
		}

		int64_t count = 0;
		for( const Range& r : ranges ) { count += r.hi - r.lo + 1; }
		return count;
	}
}

AOC_DAY( 2026, 11, "Sprawling Warehouse", parse, part_1, part_2 )
