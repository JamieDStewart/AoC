//\==============================================================================
// Advent of code 2022 Day 13
// Question: https://adventofcode.com/2022/day/13
// Gist:  Distress Signal - Out of order packets, determine if a packet is in or our of order
// Input data: A bracket '[' ']' separated list of packets and values
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace
{
	class packet_node
	{
	public:
		virtual ~packet_node()
		{
			for ( const packet_node* child : children )
			{
				delete child;
			}
		}

		packet_node* get_next_child( const packet_node* sibling )
		{
			if ( sibling == nullptr && !children.empty() )
			{
				return children.front();
			}
			const auto pos = std::find( children.begin(), children.end(), sibling );
			if ( pos != children.end() && ( pos + 1 ) != children.end() )
			{
				return *( pos + 1 );
			}
			return nullptr;
		}

		packet_node* parent{ nullptr };
		std::vector<packet_node*> children{};
	};

	class packet_data_node final : public packet_node
	{
	public:
		packet_data_node( packet_node* p, const int32_t v )
		{
			parent = p;
			value = v;
		}

		int32_t value{};
	};

	class packet
	{
	public:
		packet() : root( new packet_node() ) {};
		~packet() { delete root; }
		packet( const packet& ) = delete;
		packet& operator=( const packet& ) = delete;

		packet_node* root;
	};

	packet* process_packet( const std::string& packet_string )
	{
		packet* p = new packet();
		packet_node* current_node = p->root;
		std::string current_value{};

		//lambda for adding data nodes
		auto add_data_node = []( packet_node* parent_node, std::string& data )
		{
			//process the current_value string into an integer type
			const int32_t value = aoc::to_number<int32_t>( data );
			data.clear();
			auto* pdn = new packet_data_node( parent_node, value );
			parent_node->children.push_back( pdn );
		};

		//start from the 2nd character in the string
		for ( auto iter = packet_string.begin() + 1; iter != packet_string.end(); ++iter )
		{
			const char c = ( *iter );

			if ( c == '[' )
			{
				//if we [ we have the start of a new child node, create node set the parent and make new one current
				current_node->children.push_back( new packet_node() );
				current_node->children.back()->parent = current_node;
				current_node = current_node->children.back();
			}
			//signifies end of list, return to parent node
			else if ( c == ']' )
			{
				//current_value may still contain data capture this data and append new packet data node before moving to parent
				if ( current_value.length() > 0 )
				{
					add_data_node( current_node, current_value );
				}
				current_node = current_node->parent;
			}
			//signifies data value separator
			else if ( c == ',' )
			{
				if ( current_value.length() > 0 )
				{
					add_data_node( current_node, current_value );
				}
			}
			else
			{
				//this must be a value type append into current_value
				current_value.push_back( c );
			}
		}
		return p;
	}

	int32_t compare_data_values( int32_t l, int32_t r )
	{
		if ( l == r )
		{
			return 0;
		}
		if ( l < r )
		{
			return 1;
		}
		return -1;
	}

	packet_node* box_value_node( int32_t value )
	{
		auto* parent = new packet_node();
		auto* boxed_value = new packet_data_node( parent, value );
		parent->children.push_back( boxed_value );
		return parent;
	}

	void cleanup_boxed_value_node( packet_node* boxed_value )
	{
		//deleting the box deletes its boxed child too
		delete boxed_value;
	}

	int32_t compare_packets( packet_node* ld, packet_node* rd )
	{
		//iterate over the node's hierarchy until one of them is empty
		while ( ld != nullptr && rd != nullptr )
		{
			const auto* ldn = dynamic_cast<packet_data_node*>( ld );
			const auto* rdn = dynamic_cast<packet_data_node*>( rd );
			int32_t val{};
			if ( ldn && rdn ) //both are value types
			{
				val = compare_data_values( ldn->value, rdn->value );
			}
			else if ( ldn && !rdn ) //this is value vs. list
			{
				//box the value into a list
				auto* boxed_value = box_value_node( ldn->value );
				val = compare_packets( boxed_value->get_next_child( nullptr ), rd->get_next_child( nullptr ) );
				cleanup_boxed_value_node( boxed_value );
			}
			else if ( !ldn && rdn ) //this is list vs. value
			{
				//box the value into a list
				auto* boxed_value = box_value_node( rdn->value );
				val = compare_packets( ld->get_next_child( nullptr ), boxed_value->get_next_child( nullptr ) );
				cleanup_boxed_value_node( boxed_value );
			}
			else
			{
				//list vs list
				val = compare_packets( ld->get_next_child( nullptr ), rd->get_next_child( nullptr ) );
			}
			//If val isn't 0 we have a solution
			if ( val != 0 ) { return val; }
			//otherwise advance the nodes to their next sibling, a packet's root has no parent so no siblings either.
			ld = ( ld->parent != nullptr ) ? ld->parent->get_next_child( ld ) : nullptr;
			rd = ( rd->parent != nullptr ) ? rd->parent->get_next_child( rd ) : nullptr;
		}
		if ( !ld && !rd ) //both list ran out of items at the same time so they are equal
		{
			return 0;
		}

		if ( !ld ) //left side ran out first
		{
			return 1;
		}
		if ( !rd ) // right side ran out first
		{
			return -1;
		}

		return 1;
	}

	// Every packet in input order: pair n is packets[2n - 2] (left) and packets[2n - 1] (right).
	using Input = std::vector<std::unique_ptr<packet>>;

	Input parse( std::string_view text )
	{
		Input packets;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			packets.emplace_back( process_packet( std::string( line ) ) );
		}
		return packets;
	}

	int32_t part_1( const Input& packets )
	{
		int32_t packet_index{};
		int32_t correct_index_sum{};
		for ( size_t i = 0; i + 1 < packets.size(); i += 2 )
		{
			++packet_index;
			const packet* left = packets[i].get();
			const packet* right = packets[i + 1].get();

			//part 1 - find the sum of the packets that are in order
			if ( const int32_t val = compare_packets( left->root, right->root ); val == 1 )
			{
				correct_index_sum += packet_index;
			}
		}
		//Sum of Correct indices
		return correct_index_sum;
	}

	int32_t part_2( const Input& packets )
	{
		std::vector<packet_node*> sorted_array{};
		for ( const std::unique_ptr<packet>& p : packets )
		{
			sorted_array.push_back( p->root );
		}

		//part 2 - sort the list of packets
		//create divider packets and insert them into the array
		const std::unique_ptr<packet_node> first_divider = std::make_unique<packet_node>();
		first_divider->children.push_back( new packet_node() );
		first_divider->children.back()->parent = first_divider.get();
		first_divider->children.back()->children.push_back( new packet_data_node( first_divider->children.back(), 2 ) );
		sorted_array.push_back( first_divider.get() );

		const std::unique_ptr<packet_node> second_divider = std::make_unique<packet_node>();
		second_divider->children.push_back( new packet_node() );
		second_divider->children.back()->parent = second_divider.get();
		second_divider->children.back()->children.push_back( new packet_data_node( second_divider->children.back(), 6 ) );
		sorted_array.push_back( second_divider.get() );

		std::sort( sorted_array.begin(), sorted_array.end(), []( packet_node* a, packet_node* b ){ return ( compare_packets( a, b ) == 1 ) ? true : false; } );

		int32_t index{ 1 };
		int32_t value{ 1 };
		for ( auto p : sorted_array )
		{
			if ( p == first_divider.get() || p == second_divider.get() )
			{
				value *= index;
			}
			++index;
		}

		//Decoder Key Value
		return value;
	}
}

AOC_DAY( 2022, 13, "Distress Signal", parse, part_1, part_2 )
