// Advent of Code runner: picks the days to run from the command line, runs
// each one, and prints a table of answers, timings and heap use.

#include "aoc/day.h"
#include "aoc/memory.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace
{
	using Clock = std::chrono::steady_clock;
	using Nanoseconds = std::chrono::nanoseconds;

	constexpr int32_t FIRST_AOC_YEAR = 2015;

	const char* const USAGE = R"(Usage: aoc [year [day]] [options]

  aoc                 run every day of the latest year
  aoc 2015            run every day of 2015
  aoc 2015 4          run 2015 day 4
  aoc --all           run every year

Options:
  -s, --sample        read sample/day_XX.txt instead of input/day_XX.txt
  -d, --data <dir>    folder holding the <year>/input and <year>/sample folders
                      (default: the years folder in the source tree)
  -h, --help          show this help
)";

	struct Options
	{
		std::filesystem::path data_dir = AOC_DATA_DIR;
		std::optional<int32_t> year;
		std::optional<int32_t> day;
		bool all_years = false;
		bool sample = false;
	};

	struct PhaseResult
	{
		std::string answer;
		Nanoseconds time{};
		bool ok = true;
	};

	struct DayResult
	{
		const aoc::DayInfo* info = nullptr;
		PhaseResult parse;
		PhaseResult part_1;
		PhaseResult part_2;
		size_t peak_heap = 0;
		size_t allocations = 0;
		std::vector<std::string> notes;
		bool has_input = true;
	};

	// Returns nothing when the program should exit straight away with exit_code.
	std::optional<Options> parse_command_line( const int argc, char* argv[], int& exit_code )
	{
		exit_code = 1;
		Options options;
		std::vector<int32_t> numbers;
		for ( int32_t i = 1; i < argc; ++i )
		{
			const std::string_view arg = argv[i];
			if ( arg == "-h" || arg == "--help" )
			{
				std::cout << USAGE;
				exit_code = 0;
				return std::nullopt;
			}
			if ( arg == "-s" || arg == "--sample" )
			{
				options.sample = true;
			}
			else if ( arg == "--all" )
			{
				options.all_years = true;
			}
			else if ( arg == "-d" || arg == "--data" )
			{
				if ( i + 1 >= argc )
				{
					std::cerr << "--data needs a folder\n";
					return std::nullopt;
				}
				options.data_dir = argv[++i];
			}
			else
			{
				try
				{
					size_t used = 0;
					numbers.push_back( std::stoi( std::string( arg ), &used ) );
					if ( used != arg.size() )
					{
						throw std::invalid_argument( "trailing characters" );
					}
				}
				catch ( const std::exception& )
				{
					std::cerr << "Unrecognised argument '" << arg << "'\n\n" << USAGE;
					return std::nullopt;
				}
			}
		}

		if ( numbers.size() > 2 )
		{
			std::cerr << "Expected at most a year and a day\n\n" << USAGE;
			return std::nullopt;
		}
		if ( !numbers.empty() )
		{
			options.year = numbers[0];
			if ( *options.year < FIRST_AOC_YEAR )
			{
				std::cerr << "Year " << *options.year << " is before Advent of Code started (" << FIRST_AOC_YEAR << ")\n";
				return std::nullopt;
			}
		}
		if ( numbers.size() == 2 )
		{
			options.day = numbers[1];
		}
		return options;
	}

	std::optional<std::string> read_file( const std::filesystem::path& path )
	{
		std::ifstream file( path, std::ios::binary );
		if ( !file )
		{
			return std::nullopt;
		}
		std::stringstream contents;
		contents << file.rdbuf();
		return contents.str();
	}

	template <typename Function>
	PhaseResult run_phase( Function&& function, std::string_view phase_name, std::vector<std::string>& notes )
	{
		PhaseResult result;
		const auto start = Clock::now();
		try
		{
			result.answer = function();
		}
		catch ( const std::exception& error )
		{
			result.answer = "error";
			result.ok = false;
			notes.push_back( std::format( "{} threw: {}", phase_name, error.what() ) );
		}
		result.time = std::chrono::duration_cast<Nanoseconds>( Clock::now() - start );
		return result;
	}

	DayResult run_day( const aoc::DayInfo& info, const Options& options )
	{
		DayResult result;
		result.info = &info;

		const std::filesystem::path input_path = options.data_dir / std::to_string( info.year ) / ( options.sample ? "sample" : "input" ) / std::format( "day_{:02}.txt", info.day );
		const std::optional<std::string> text = read_file( input_path );
		if ( !text )
		{
			result.parse = { "-", {}, false };
			result.part_1 = { "-", {}, false };
			result.part_2 = { "-", {}, false };
			result.has_input = false;
			result.notes.push_back( std::format( "missing input: {}", input_path.string() ) );
			return result;
		}

		std::unique_ptr<aoc::DayRun> run = info.create();

		// Measured from here so the raw input text isn't counted against the day.
		aoc::memory::reset_peak();
		const aoc::memory::Stats before = aoc::memory::current();

		result.parse = run_phase( [&] { run->parse( *text, options.sample ? aoc::InputKind::sample : aoc::InputKind::puzzle ); return std::string(); }, "parse", result.notes );
		if ( result.parse.ok )
		{
			result.part_1 = run_phase( [&] { return run->part_1(); }, "part 1", result.notes );
			result.part_2 = run_phase( [&] { return run->part_2(); }, "part 2", result.notes );
		}
		else
		{
			result.part_1 = { "-", {}, false };
			result.part_2 = { "-", {}, false };
		}

		const aoc::memory::Stats after = aoc::memory::current();
		result.peak_heap = after.peak_bytes - before.live_bytes;
		result.allocations = after.allocations - before.allocations;
		return result;
	}

	std::string format_time( const Nanoseconds time )
	{
		const double ns = static_cast<double>( time.count() );
		if ( ns < 1e3 )
		{
			return std::format( "{:.0f} ns", ns );
		}
		if ( ns < 1e6 )
		{
			return std::format( "{:.1f} us", ns / 1e3 );
		}
		if ( ns < 1e9 )
		{
			return std::format( "{:.2f} ms", ns / 1e6 );
		}
		return std::format( "{:.3f} s", ns / 1e9 );
	}

	std::string format_bytes( const size_t bytes )
	{
		constexpr double KIB = 1024.0;
		const double value = static_cast<double>( bytes );
		if ( value < KIB )
		{
			return std::format( "{} B", bytes );
		}
		if ( value < KIB * KIB )
		{
			return std::format( "{:.1f} KiB", value / KIB );
		}
		return std::format( "{:.2f} MiB", value / ( KIB * KIB ) );
	}

	// A multi-line answer (ASCII-art letters) can't sit in a table cell, so
	// it is printed under the table instead.
	std::string answer_cell( const PhaseResult& phase, std::string_view part_name, std::vector<std::string>& notes )
	{
		if ( phase.answer.find( '\n' ) == std::string::npos )
		{
			return phase.answer;
		}
		notes.push_back( std::format( "{}:\n{}", part_name, phase.answer ) );
		return "(see below)";
	}

	std::string time_cell( const PhaseResult& phase )
	{
		return phase.ok ? format_time( phase.time ) : "-";
	}

	struct Column
	{
		std::string_view header;
		bool right_align;
	};

	void print_table( const std::vector<Column>& columns, const std::vector<std::vector<std::string>>& rows, const size_t total_row_index )
	{
		std::vector<size_t> widths;
		for ( const Column& column : columns )
		{
			widths.push_back( column.header.size() );
		}
		for ( const auto& row : rows )
		{
			for ( size_t i = 0; i < row.size(); ++i )
			{
				widths[i] = std::max( widths[i], row[i].size() );
			}
		}

		std::string rule = "+";
		for ( const size_t width : widths )
		{
			rule += std::string( width + 2, '-' ) + "+";
		}

		auto print_row = [&] ( const auto& cells, const bool is_header )
		{
			std::string line = "|";
			for ( size_t i = 0; i < columns.size(); ++i )
			{
				const std::string_view cell = cells[i];
				line += ( columns[i].right_align && !is_header ) ? std::format( " {:>{}} |", cell, widths[i] ) : std::format( " {:<{}} |", cell, widths[i] );
			}
			std::cout << line << '\n';
		};

		std::cout << rule << '\n';
		std::vector<std::string_view> headers;
		for ( const Column& column : columns )
		{
			headers.push_back( column.header );
		}
		print_row( headers, true );
		std::cout << rule << '\n';
		for ( size_t i = 0; i < rows.size(); ++i )
		{
			if ( i == total_row_index )
			{
				std::cout << rule << '\n';
			}
			print_row( rows[i], false );
		}
		std::cout << rule << '\n';
	}

	void print_year( const int32_t year, const std::vector<DayResult>& results, const bool sample )
	{
		std::cout << std::format( "\nAdvent of Code {}{}\n", year, sample ? "  (sample input)" : "" );

		const std::vector<Column> columns = {
			{ "Day", true },
			{ "Name", false },
			{ "Part 1", false },
			{ "Part 2", false },
			{ "Parse", true },
			{ "Part 1 time", true },
			{ "Part 2 time", true },
			{ "Total", true },
			{ "Peak heap", true },
			{ "Allocs", true },
		};

		std::vector<std::vector<std::string>> rows;
		std::vector<std::string> notes;
		Nanoseconds total_time{};
		size_t max_peak = 0;
		size_t total_allocations = 0;

		for ( const DayResult& result : results )
		{
			const aoc::DayInfo& info = *result.info;
			std::vector<std::string> day_notes;
			const std::string part_1 = answer_cell( result.part_1, "Part 1", day_notes );
			const std::string part_2 = answer_cell( result.part_2, "Part 2", day_notes );
			const Nanoseconds day_time = result.parse.time + result.part_1.time + result.part_2.time;
			const bool ran = result.has_input;

			rows.push_back( {
				std::to_string( info.day ),
				std::string( info.title ),
				part_1,
				part_2,
				time_cell( result.parse ),
				time_cell( result.part_1 ),
				time_cell( result.part_2 ),
				ran ? format_time( day_time ) : "-",
				ran ? format_bytes( result.peak_heap ) : "-",
				ran ? std::to_string( result.allocations ) : "-",
			} );

			total_time += day_time;
			max_peak = std::max( max_peak, result.peak_heap );
			total_allocations += result.allocations;

			for ( const std::string& note : result.notes )
			{
				notes.push_back( std::format( "Day {}: {}", info.day, note ) );
			}
			for ( const std::string& note : day_notes )
			{
				notes.push_back( std::format( "Day {} {}", info.day, note ) );
			}
		}

		const size_t total_row_index = rows.size();
		rows.push_back( { "", "Total", "", "", "", "", "", format_time( total_time ), format_bytes( max_peak ) + " max", std::to_string( total_allocations ) } );

		print_table( columns, rows, total_row_index );
		for ( const std::string& note : notes )
		{
			std::cout << note << '\n';
		}
	}
}

int main( int argc, char* argv[] )
{
	int exit_code = 0;
	const std::optional<Options> parsed = parse_command_line( argc, argv, exit_code );
	if ( !parsed )
	{
		return exit_code;
	}
	const Options& options = *parsed;

	const std::span<const aoc::DayInfo> days = aoc::registered_days();
	if ( days.empty() )
	{
		std::cerr << "No days are registered.\n";
		return 1;
	}

	const int32_t year = options.year.value_or( days.back().year );
	std::vector<const aoc::DayInfo*> selected;
	for ( const aoc::DayInfo& info : days )
	{
		const bool year_matches = options.all_years || info.year == year;
		const bool day_matches = !options.day || info.day == *options.day;
		if ( year_matches && day_matches )
		{
			selected.push_back( &info );
		}
	}
	if ( selected.empty() )
	{
		std::cerr << ( options.day ? std::format( "No solution registered for {} day {}\n", year, *options.day ) : std::format( "No solutions registered for {}\n", year ) );
		return 1;
	}

#if !defined( NDEBUG )
	std::cout << "Debug build: timings are not representative. Use a Release build to compare.\n";
#endif

	std::vector<DayResult> year_results;
	for ( size_t i = 0; i < selected.size(); ++i )
	{
		year_results.push_back( run_day( *selected[i], options ) );
		const bool last_of_year = i + 1 == selected.size() || selected[i + 1]->year != selected[i]->year;
		if ( last_of_year )
		{
			print_year( selected[i]->year, year_results, options.sample );
			year_results.clear();
		}
	}
	return 0;
}
