//\==============================================================================
// Advent of code 2026 Day 9
// Question: https://adventofcode.com/2026/day/9
// Gist:  Peaceful Parlor -
//\==============================================================================

#include "aoc/day.h"
#include "aoc/util.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace
{
	using Input = std::vector<std::string>;

	// non-const member var to live between part 1 & 2.
	std::vector<std::string> circuit_board;
	//Enum for connection types, cardinal directions can be OR'd together
	typedef enum Connection	{ None = 0, North = 1 << 0, East = 1 << 1, South = 1 << 2, West = 1 << 3, }Connection;
	// overloaded operators for enum to allow bitwise operations
	constexpr Connection operator|( Connection lhs, Connection rhs ){ return static_cast<Connection>( static_cast<unsigned>( lhs ) | static_cast<unsigned>( rhs ) ); }	
	constexpr Connection operator&( Connection lhs, Connection rhs ){ return static_cast<Connection>( static_cast<unsigned>( lhs ) & static_cast<unsigned>( rhs ) ); }

	// A struct for traces, has a connection and print time cost.
	struct Trace
	{
		Connection connections;
		uint64_t print_time;
	};

	//populate traces dictionalry with connections available per type and printing time costs
	std::map<char, Trace> traces = {
		{'#', {Connection::None, 0}},
		{'|', {Connection::North | Connection::South, 2}},
		{'-', {Connection::East | Connection::West, 3}},
		{'F', {Connection::East | Connection::South, 5}},
		{'7', {Connection::West | Connection::South, 7}},
		{'L', {Connection::East | Connection::North, 11}},
		{'J', {Connection::West | Connection::North, 13}},
		{'.', {Connection::North | Connection::South | Connection::East | Connection::West, 0}},
	};

	// A map used to get the replacement character for the circuit board from the connection criteria
	std::map<Connection, char> replacement_char = {
		{Connection::North | Connection::South, '|'},
		{Connection::East | Connection::West, '-'},
		{Connection::East | Connection::South, 'F'},
		{Connection::West | Connection::South, '7'},
		{Connection::East | Connection::North, 'L'},
		{Connection::West | Connection::North, 'J'},		
	};

	// A structure for possible neighbours, separating concrete neighbours from potential
	struct Possible_Neighbours
	{
		//possible connections
		uint8_t count;
		Connection connections;
		// known due to existing symbols on board
		uint8_t concrete_count;
		Connection concrete_connections;		
	};

	// if the possibilities for a tile can be found by looking for the id of connections for concrete neighbours or concrete neighbours or'd with potential then 
	// that should be the trace for the tile location based off it's neighbours, if that is still ambigious then no deduction can be made.
	const char deduce_from_neighbours(Possible_Neighbours possibilities)
	{
		//try deduce from known neighbours
		Connection neighbour_id = possibilities.concrete_connections;
		if( auto located = replacement_char.find(neighbour_id); located != replacement_char.end() )
		{
			return replacement_char[neighbour_id];			
		}
		//dudce from known and potential combined
		neighbour_id = possibilities.concrete_connections | possibilities.connections;
		if( auto located = replacement_char.find(neighbour_id); located != replacement_char.end() )
		{
			return replacement_char[neighbour_id];			
		}
		// no suitable neighbour found so return the '.' empty character
		return '.';
	}	

	//returns a structure of potiential neighbours, with the count of potential and concrete neighbours and the direction that the neighbour is located
	Possible_Neighbours get_neighbours_connections( int64_t x, int64_t y, int64_t width, int64_t height)
	{
		uint8_t count = 0;
		Connection connections = Connection::None;
		Connection concrete_neighbours = Connection::None;
		uint8_t concrete_count = 0;
		//North y - 1, x
		if( y > 0 && (static_cast<unsigned>( traces[circuit_board[y-1][x]].connections ) & static_cast<unsigned>( Connection::South )) != 0 )
		{
			if( circuit_board[y-1][x] != '.' ){ concrete_neighbours = concrete_neighbours | Connection::North; concrete_count++;}
			else{ connections = connections | Connection::North; count++;}
		}
		//east x +1
		if( x+1 < width && (static_cast<unsigned>( traces[circuit_board[y][x+1]].connections ) & static_cast<unsigned>( Connection::West )) != 0 )
		{
			if( circuit_board[y][x+1] != '.' ){ concrete_neighbours = concrete_neighbours | Connection::East; concrete_count++;}
			else{ connections = connections | Connection::East; count++;}
		}
		//South y + 1
		if( y+1 < height && (static_cast<unsigned>( traces[circuit_board[y+1][x]].connections ) & static_cast<unsigned>( Connection::North )) != 0 )
		{
			if( circuit_board[y+1][x] != '.' ){ concrete_neighbours = concrete_neighbours | Connection::South; concrete_count++;}
			else{ connections = connections | Connection::South; count++;}
		}
		//West x - 1
		if( x > 0 && (static_cast<unsigned>( traces[circuit_board[y][x-1]].connections ) & static_cast<unsigned>( Connection::East )) != 0 )
		{
			if( circuit_board[y][x-1] != '.' ){ concrete_neighbours = concrete_neighbours | Connection::West; concrete_count++;}
			else{ connections = connections | Connection::West; count++;}
		}
		return { count,  connections, concrete_count, concrete_neighbours, };
	}	

	// traverse the circuit board array and accumulate the costs to print in time microseconds
	uint64_t get_print_time(int64_t width, int64_t height)
	{
		uint64_t microseconds = 0;
		for ( auto y = 0; y < height; ++y )
		{
			for ( auto x = 0; x < width; ++x )
			{
				uint64_t cost = traces[circuit_board[y][x]].print_time * ( 1 + y + (x * 1000)); 
				microseconds += cost;
			}
		}
		return microseconds;
	}
	
	//parse the input - nothing fancy here just a vector of strings.
	Input parse( std::string_view text )
	{
		Input input;
		for ( const std::string_view line : aoc::lines( text ) )
		{
			input.emplace_back( line );
		}
		return input;
	}

	// in part 1 we need to set the corners of the circuit board to the only candidates if they aren't already set
	void set_corner_circuit_symbols( int64_t width, int64_t height )
	{
		if( circuit_board[0][0] == '.' )
		{
			//this is a dot in the top left corner make it a 'F'
			circuit_board[0][0] = 'F';
		}
		if( circuit_board[0][width-1] == '.' )
		{
			//this is a dot in the top left corner make it a '7'
			circuit_board[0][width-1] = '7';
		}
		if( circuit_board[height-1][0] == '.' )
		{
			//this is a dot in the top left corner make it a 'L'
			circuit_board[height-1][0] = 'L';
		}
		if( circuit_board[height-1][width-1] == '.' )
		{
			//this is a dot in the top left corner make it a 'J'
			circuit_board[height-1][width-1] = 'J';
		}
	}
	
	//Part 1 is iterate over the circuit board and deduce neighbours where only one output is possible based on surrounding trace data
	uint64_t part_1( const Input& input )
	{
		//make a copy of the input that can be edited in place
		circuit_board  = input;
		//set the corner pieces
		int64_t height = circuit_board.size();
		int64_t width = circuit_board[0].size();
		set_corner_circuit_symbols(width, height);
		bool altered = false;
		do
		{
			altered = false;
			//now iterate over the board and place down a piece only where there is a single option to be deduced
			for ( auto y = 0; y < height; ++y )
			{
				for ( auto x = 0; x < width; ++x )
				{
					if( circuit_board[y][x] != '.' ) { continue;}
					// only process '.' characters everything else is known
					Possible_Neighbours available = get_neighbours_connections( x, y, width, height);
					if( const auto& trace = deduce_from_neighbours(available); trace != '.')
					{
						circuit_board[y][x] = trace;
						altered = true;
					}
				}
			}
		} while (altered);
		
		return get_print_time(width, height);
	}	

	using Position = std::pair<int64_t, int64_t>;

	struct Dir_with_connection { int8_t x; int8_t y; Connection c;};
	// A vector of cardinal direction with the connection type the location in that direction must have
	// if moving north the north square needs to have a connection to the south.
	using Directions = std::vector<Dir_with_connection>;
	Directions neighbours = {{0, -1, Connection::South}, {1, 0, Connection::West}, {0,1, Connection::North}, {-1, 0, Connection::East}};

	//Get the connection direction to the previous location that was looked at
	Connection get_connection_to_previous_location( int8_t nx, int8_t ny)
	{
		if( nx == -1 ) { return Connection::East; }
		if( nx == 1 ) { return Connection::West; }
		if( ny == -1 ) { return Connection::South; }
		else{ return Connection::North; }
	}

	// get the next direction of travel from the connection type we want to move along
	Dir_with_connection get_next_direction( Connection c )
	{
		if ( c & Connection::North ){ return neighbours[0];}
		if ( c & Connection::East ){ return neighbours[1];}
		if ( c & Connection::South ){ return neighbours[2];}
		else{ return neighbours[3];}
	}

	uint64_t part_2( const Input& input )
	{
		(void)input;
		int64_t height = circuit_board.size();
		int64_t width = circuit_board[0].size();

		// Gather remaining open positions
		std::vector<Position> open_positions;
		for ( auto y = 0; y < height; ++y )
		{
			for ( auto x = 0; x < width; ++x )
			{
				if( circuit_board[y][x] == '.') 
				{ 
					open_positions.push_back(std::make_pair(x, y));
				}
			}
		}
		
		// Loop over all open positions and while this list is not empty
		while( !open_positions.empty() )
		{
			//now iterate over the board and place down a piece only where there is a single option to be deduced
			for ( const auto& [x, y] : open_positions )
			{
				// Get the potential neighbours for this location
				Possible_Neighbours potential_neighbours = get_neighbours_connections( x, y, width, height);
				//if we can get a neighbour from just the known possible neighbours then we should do that
				if( const auto& trace = deduce_from_neighbours(potential_neighbours); trace != '.')
				{
					circuit_board[y][x] = trace;
					continue;
				}
				// if we have no known neighbours, and a neighbour count greater than 2 we cannot deduce this yet
				if( potential_neighbours.concrete_count == 0 || potential_neighbours.count > 2 )
				{
					continue;
				}
				// Ok we have ruled out the easy options now to choose a connection and move to the unknown '.' next to it and see if this loops
				std::vector<Connection> valid_trace;
				for( const auto& [nx, ny, c] : neighbours)
				{
					int64_t xx = x + nx; int64_t yy = y + ny;
					// make sure that neighbours are within the scope of the grid
					if( xx < 0 || xx >= width || yy < 0 || yy >= height ){ continue; }
					if( circuit_board[yy][xx] != '.'){ continue; } //skip known neighbours only interest is other open neighbours
					//work out what connection this needs to be given the direction we have just arrived from
					Possible_Neighbours next_neighbours = get_neighbours_connections( xx, yy, width, height);
					next_neighbours.concrete_connections = next_neighbours.concrete_connections | c;
					//
					const auto& trace = deduce_from_neighbours(next_neighbours);
					// Cannot deduce next point to anything other than a . but that could make it valid still when moving to this location if all other directions cause
					// a loop, then the sybmol that leads to this square must be the only option.
					if( trace == '.'){ valid_trace.push_back(c); continue; }
					// if we get here then we can move through the loop and if we end up back at x, y then we looped 
					char cp = trace;
					//get the next_location to move to
					int64_t cx = xx; int64_t cy = yy;
					Connection previous = get_connection_to_previous_location(nx, ny);
					bool valid = true;
					while( cp != '.' )
					{
						//rule out the location we just came from
						Trace t = traces[cp];
						Dir_with_connection next = get_next_direction( t.connections & static_cast<Connection>( ~static_cast<unsigned>( previous ) ) );
						cx += next.x; cy += next.y;
						previous = next.c;
						cp = circuit_board[cy][cx];
						//shouldn't need to validate positions as canny go off road!
						if( cx == x && cy == y )
						{
							//we have looped onto ourself this choice of connection was not valid
							valid = false;
						}
					}
					if( valid )
					{
						// There was no loop an we reached an open node before looping so this must be a good outcome.
						valid_trace.push_back(c);
					}
				}
				//if there is only one valid path out then it must be the right connection type so choose it.
				if( valid_trace.size() == 1 )
				{
					auto next = get_next_direction(valid_trace[0]);
					potential_neighbours.concrete_connections = potential_neighbours.concrete_connections | next.c;
					if( const auto& trace = deduce_from_neighbours(potential_neighbours); trace != '.')
					{
						circuit_board[y][x] = trace;						
					}
				}
			}
			//remove anything that has been discovered already
			std::erase_if( open_positions, [&](const auto& pos){ return circuit_board[pos.second][pos.first] != '.';});
		}
		return get_print_time(width, height);
	}
}

AOC_DAY( 2026, 9, "Peaceful Parlor", parse, part_1, part_2 )
