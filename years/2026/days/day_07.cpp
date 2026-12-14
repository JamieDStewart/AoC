//\==============================================================================
// Advent of code 2026 Day 7
// Question: https://adventofcode.com/2026/day/7
// Gist:  Lava Flows -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <set>
#include <stack>
#include <string>
#include <vector>
#include <algorithm>

namespace
{
	struct Vec2
	{
		int64_t x; int64_t y;
		Vec2 operator +(Vec2 b) const
		{
			return Vec2( x + b.x, y + b.y);
		}
		Vec2 operator-(Vec2 b) const
		{
			return Vec2{ x - b.x, y - b.y };
		}
		Vec2 between( Vec2 b ) const
		{
			return Vec2( (x + b.x)>>1, (y + b.y)>>1 );
		}
		Vec2 inv_between( Vec2 b ) const
		{
			return Vec2( 2 * x - b.x, 2 * y - b.y );
		}
	};

	enum class RuleKind { At, Offset, Between, InvBetween, Unknown };

	struct Rule
	{
		RuleKind rulekind;
		std::vector<std::string> relies_on;
		Vec2 value; // RuleKind::At = position, RuleKind::Offset = offset, unused for RuleKind::Between
	};

	using Input = std::map<std::string, std::vector<Rule>>;

	Input parse( std::string_view text )
	{
		//strip plus symbol
		auto strip_plus_symbol = [](std::string_view sv)
		{
			if (sv.starts_with('+')) 
			{
				sv.remove_prefix(1);
			}
			return sv;
		};

		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			//split line on spaces
			const auto params = aoc::split( line, ' ');
			const auto key = std::string(params[0]);
			
			Rule rule;
			// param[2] will either be 'between', 'at' or '+/-' a number
			if( params[2] == "between")
			{
				std::vector<std::string> dependencies;
				dependencies.emplace_back( params[3] );
				dependencies.emplace_back( params[5]);
				rule = { RuleKind::Between, dependencies, {0,0}};
			}
			else if( params[2] == "at" )
			{
				const auto components = aoc::split( params[3], ',');
				rule = { RuleKind::At, {}, {aoc::to_number(strip_plus_symbol(components[0])), aoc::to_number(strip_plus_symbol(components[1]))}};
			}
			else
			{
				//this type of location is an offset from another location
				std::vector<std::string> dependencies;				
				dependencies.emplace_back( params[4]);
				const auto components = aoc::split( params[2], ',');				
				rule = { RuleKind::Offset, dependencies, {aoc::to_number(strip_plus_symbol(components[0])), aoc::to_number(strip_plus_symbol(components[1]))}};
			}
			if( input.contains(key))
			{
				input[key].push_back(rule);
			}
			else
			{
				input[key] = {rule};
			}
		}
		return input;
	}

	std::string part_1( const Input& input )
	{
		//ok need to start from shovel and work our way back so that there are no unknown's on the queue
		std::map<std::string, Vec2> positions;
		//map out any known positions already
		for( const auto& [key, rules] : input )
		{
			for( const auto& rule : rules )
			{
				if( rule.rulekind == RuleKind::At )
				{
					positions[key] = rule.value;
				}
			}
		}

		//get the shovel and add it to the starting stack
		std::stack<std::string> path;
		path.push("SHOVEL");

		while( !path.empty() )
		{
			const std::vector<Rule>& top_rules = input.at(path.top());
			auto pending_dependencies = 0;
			for( const auto& rule : top_rules)
			{
				for( const auto& dependent : rule.relies_on)
				{
					//if the dependent is known then we can discount it from the pending deps
					if( positions.contains(dependent) ){continue;}
					//it's not known, so add it to the stack to process
					path.push(dependent);
					pending_dependencies++;
				}
				//there are no pending dependencies so this top location can be worked out
				if( pending_dependencies == 0 )
				{
					Vec2 a = positions[rule.relies_on[0]];
					//two dependencies is a "between" instruction
					if( rule.rulekind == RuleKind::Between )
					{
						Vec2 b = positions[rule.relies_on[1]];
						positions[path.top()] = a.between(b);
					}
					//one dependency is a offset instruction
					else if( rule.rulekind == RuleKind::Offset)
					{
						positions[path.top()] = a + rule.value;
					}
					path.pop();
				}
			}
		}

		Vec2 shovel = positions["SHOVEL"];		
		std::string shovel_loc_str = std::to_string( shovel.x ) + "," + std::to_string( shovel.y );
		return shovel_loc_str;
	}

	std::set<std::string> rhs_only_labels( const Input& input )
	{
		// there are some rhs only identifiers in the input, register these in the dictionary
		std::set<std::string> rhs_only_labels;
		for (const auto& [_, rules] : input)
		{
			for( auto& rule : rules )
			{
				for (const auto& dep : rule.relies_on)
				{
					if (!input.contains(dep))
					{
						rhs_only_labels.insert(dep);
					}
				}
			}
		}		
		return rhs_only_labels;
	}

	std::size_t rule_count( const Input& input)
	{
		std::size_t count = 0;
		for (const auto& [_, rules] : input)
		{
			count += rules.size();
		}
		return count;
	}
	
	struct Matrix
	{
		uint32_t rows = 0, cols = 0;	//Width and height -- in this columns are labels
		std::vector<double> m;			// Matrix as a vector of length rows * (cols + 2) will store x, y pos in final 2 columns
		uint32_t width() const { return cols + 2; }
		double& at( uint32_t r, uint32_t c ){ return m[r* width() + c];}
		const double& at( uint32_t r, uint32_t c ) const { return m[r* width() + c];}
		void set_pos( uint32_t r, Vec2 pos ){ m[r* width() + cols] = static_cast<double>( pos.x ); m[r* width() + cols + 1] = static_cast<double>( pos.y );}
	};

	// a very small epsilon value
	constexpr double Epsilon = 1e-9;

	int32_t reduce_row_eschelon_form( Matrix& m, std::vector<int32_t>& pivot_row )
	{
		const uint32_t W = m.width();
		pivot_row.assign( m.cols, -1); // fill pivot row with -1's

		uint32_t r = 0;

		for( uint32_t c = 0; c < m.cols && r < m.rows; ++c )
		{
			// find pivot row: largest value in column c at or below row 'r'
			uint32_t best_row = r;
			double best_value = 0.0;
			for( uint32_t i = r; i < m.rows; ++i )
			{
				const double value = std::abs( m.at( i, c));
				if( value > best_value )
				{
					best_value = value;
					best_row = i;
				}
			}
			if( best_value <= Epsilon )
			{
				continue;
			}
			// swap this row with the current row
			if( best_row != r )
			{
				std::swap_ranges( &m.at(r,0), &m.at(r,0) + W, &m.at( best_row, 0));
			}
			// scale the pivot to 1.
			const double pivot_value = m.at(r, c);
			for( auto k = c; k < W; ++k )
			{
				m.at(r, k) /= pivot_value;
			}
			// clear column c from every other row
			for( uint32_t i = 0; i < m.rows; ++i )
			{
				// don't need to modify the column at the current row
				if( i == r ) { continue; }
				const double f = m.at(i, c);
				// if column is already zero nothing to modify
				if ( f == 0.0 ) { continue; } 
				// need to reduce the value in c to 0
				for( auto k = c; k < W; ++k )
				{
					double & v = m.at( i, k);
					v -= f * m.at(r,k);
					if( std::abs(v) < Epsilon) v = 0.0; // move to 0 when small value
				}
			}
			pivot_row[c] = r++;
		}
		return r; //return r as rank, rows r to end are now all zero on the left hand side
	}

	bool solve_for( const Matrix& m, const std::vector<int32_t>& pivot_row, uint32_t column_id, double& x_pos, double& y_pos )
	{
		const auto r = pivot_row[column_id];
		if( r < 0 ) return false;
		for( uint32_t k = 0; k < m.cols; ++k )
		{
			//test to see if this column depends on an unknown
			if( k != column_id && m.at(r, k) != 0.0 )
			{
				return false;
			}
		}
		x_pos = std::round( m.at( r, m.cols));
		y_pos = std::round( m.at( r, m.cols + 1));
		return true;
	}

	std::string part_2( const Input& input )
	{
		//create a list of id's for rules from input so an int id maps to a dictionary entry.
		//need to include any rhs only labels in the column count
		const auto rhs_only = rhs_only_labels(input);

		std::map<std::string, uint32_t> column_indices;
		uint32_t index = 0;
		for( const auto& [key, _] : input )
		{
			column_indices[key] = index++;
		}
		//need to include any rhs only labels in the indicies list
		for( const auto& key : rhs_only )
		{
			column_indices[key] = index++;
		}
		

		Matrix mat;
		mat.rows = static_cast<uint32_t>(rule_count(input));
		mat.cols = static_cast<uint32_t>(column_indices.size());
		mat.m = std::vector<double>(mat.rows * mat.width(), 0.0);
		//fill this matrix with the rules
		uint32_t row = 0;
		for( const auto& [key, rules] : input )
		{			
			for( const auto& rule : rules )
			{				
				switch(rule.rulekind)
				{
					case (RuleKind::At):
					{
						uint32_t a = column_indices[key];
						mat.at(row, a) += 1.0;						
						break;
					}
					case (RuleKind::Offset):
					{
						uint32_t a = column_indices[key];
						uint32_t b = column_indices[rule.relies_on[0]];
						mat.at(row, a) +=  1.0;
						mat.at(row, b) += -1.0;
						break;
					}
					default: //RuleKind::Between
					{
						uint32_t a = column_indices[key];
						uint32_t b = column_indices[rule.relies_on[0]];
						uint32_t c = column_indices[rule.relies_on[1]];
						mat.at(row, a) +=  2.0;
						mat.at(row, b) += -1.0;
						mat.at(row, c) += -1.0;
						break;
					}
				}
				mat.set_pos(row, rule.value);
				row++;
			}
		}
		
		//now that the rules are represented in a matrix the matrix can be iterated over to produce it's reduced row eschelon form
		std::vector<int32_t> pivot_row;
		reduce_row_eschelon_form( mat, pivot_row);

		//now try to solve for x
		double x_pos = 0.0; double y_pos = 0.0;
		solve_for( mat, pivot_row, column_indices["X"], x_pos, y_pos );
	
		std::string dig_loc_str = std::to_string( static_cast<int32_t>(x_pos) ) + "," + std::to_string( static_cast<int32_t>(y_pos) );
		return dig_loc_str;
	}
}

AOC_DAY( 2026, 7, "Lava Flows", parse, part_1, part_2 )
