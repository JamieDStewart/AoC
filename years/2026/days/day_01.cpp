//\==============================================================================
// Advent of code 2026 Day 1
// Question: https://adventofcode.com/2026/day/1
// Gist:  Dusty Shed - Items in a dusty shed are counted and the most and least common items are multiplied together to get the answer.
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <ranges>
#include <utility>
#include <vector>

namespace
{
    struct Inventory
    {
        std::vector<uint32_t> items;
    };    

	Inventory parse( std::string_view text )
	{
		Inventory input_data;
		for ( const std::string_view line : aoc::lines( text ) )
		{
            uint32_t val = aoc::to_number<uint32_t>( line );
			input_data.items.emplace_back( val );
		}
		return input_data;
	}	

    std::vector<std::pair<uint32_t, uint32_t>> counted_inventory( const std::vector<uint32_t>& items )
    {
        //convert the input to a hash map of counts of each item
        std::map<uint32_t, uint32_t> item_counts;
        for ( const uint32_t item : items )
        {
            item_counts[item]++;
        }
        std::vector<std::pair<uint32_t, uint32_t>> counted_items;
        counted_items.reserve( item_counts.size() );
        for ( const auto& [item, count] : item_counts )
        {
            counted_items.emplace_back( count, item );
        }
        return counted_items;
    }

    uint64_t product_of_first_three( const std::vector<std::pair<uint32_t, uint32_t>>& counted_items )
    {
        uint64_t product = 1;
        for ( const auto& [count, item] : counted_items | std::views::take( 3 ))
        {
            product *= item;
        }
        return product;
    }

	uint64_t part_1( const Inventory& input )
	{
        auto counted_items = counted_inventory( input.items );
        // sort in descending order to get the most common items
        std::ranges::sort( counted_items, std::greater<>() ); 
        // return the product of the three most common items
        return product_of_first_three( counted_items );
	}

	uint64_t part_2( const Inventory& input )
	{		
		auto counted_items = counted_inventory( input.items );
        // sort in ascending order to get the least common items
        std::ranges::sort( counted_items ); 
        // return the product of the three least common items
        return product_of_first_three( counted_items );
	}
}

AOC_DAY( 2026, 1, "Dusty Shed", parse, part_1, part_2 )
