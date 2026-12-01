#pragma once

// Registration API for a day's solution.
//
// A day file provides three free functions and registers them with AOC_DAY:
//
//     namespace
//     {
//         Input  parse( std::string_view text );     // any Input type; may also take aoc::InputKind
//         auto   part_1( const Input& input );        // any formattable answer
//         auto   part_2( const Input& input );
//     }
//     AOC_DAY( 2025, 1, "Secret Entrance", parse, part_1, part_2 )
//
// The runner times parse / part_1 / part_2 separately and tracks heap use, so
// day code does no timing or file handling of its own.

#include <concepts>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace aoc
{
	// Return this from a part that isn't solved yet; it shows as "-".
	struct Unsolved
	{
	};
	inline constexpr Unsolved unsolved{};

	template <typename T>
	std::string to_answer( const T& value )
	{
		if constexpr ( std::same_as<T, Unsolved> )
		{
			return "-";
		}
		else if constexpr ( std::convertible_to<const T&, std::string_view> )
		{
			return std::string( std::string_view( value ) );
		}
		else
		{
			return std::format( "{}", value );
		}
	}

	// Which file the runner read. Most days ignore this; a day whose puzzle text gives
	// the example different sizes from the real puzzle (a grid size, a step count)
	// takes it as a second parse argument.
	enum class InputKind
	{
		puzzle,
		sample,
	};

	// One run of a day: parse once, then each part against the parsed input.
	class DayRun
	{
	public:
		virtual ~DayRun() = default;
		virtual void parse( std::string_view text, InputKind kind ) = 0;
		virtual std::string part_1() = 0;
		virtual std::string part_2() = 0;
	};

	struct DayInfo
	{
		int32_t year;
		int32_t day;
		std::string_view title;
		std::unique_ptr<DayRun> ( *create )();
	};

	void register_day( const DayInfo& info );

	// Every registered day, sorted by year then day.
	std::span<const DayInfo> registered_days();

	namespace detail
	{
		template <auto Parse>
		auto call_parse( std::string_view text, InputKind kind )
		{
			if constexpr ( std::invocable<decltype( Parse ), std::string_view, InputKind> )
			{
				return Parse( text, kind );
			}
			else
			{
				return Parse( text );
			}
		}

		template <auto Parse, auto Part1, auto Part2>
		class DayRunImpl final : public DayRun
		{
			using Input = std::remove_cvref_t<decltype( call_parse<Parse>( std::string_view{}, InputKind::puzzle ) )>;

		public:
			void parse( std::string_view text, InputKind kind ) override { m_input.emplace( call_parse<Parse>( text, kind ) ); }
			std::string part_1() override { return to_answer( Part1( *m_input ) ); }
			std::string part_2() override { return to_answer( Part2( *m_input ) ); }

		private:
			std::optional<Input> m_input;
		};

		template <auto Parse, auto Part1, auto Part2>
		struct Registrar
		{
			Registrar( int32_t year, int32_t day, std::string_view title )
			{
				register_day( { year, day, title, [] () -> std::unique_ptr<DayRun> { return std::make_unique<DayRunImpl<Parse, Part1, Part2>>(); } } );
			}
		};
	}
}

#define AOC_DAY( year, day, title, parse_fn, part_1_fn, part_2_fn )                                    \
	namespace                                                                                          \
	{                                                                                                  \
		const ::aoc::detail::Registrar<parse_fn, part_1_fn, part_2_fn> aoc_day_registrar{ year, day, title }; \
	}
