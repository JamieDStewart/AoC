# Advent of Code

Every year in one C++20 CMake project. One `aoc` executable runs the days and prints each answer with its parse / part 1 / part 2 time, peak heap use and allocation count.

## Layout

```
core/include/aoc/day.h      AOC_DAY registration, aoc::unsolved
core/include/aoc/util.h     lines / split / trim / to_number
core/src/                   runner (main.cpp), registry, heap tracking
years/<YYYY>/days/day_XX.cpp
years/<YYYY>/input/day_XX.txt     puzzle input (git-ignored)
years/<YYYY>/sample/day_XX.txt    example from the puzzle text
templates/day.cpp.template
scripts/new_day.ps1
```

## A day

```cpp
namespace
{
    Input parse( std::string_view text );     // whole input file
    auto  part_1( const Input& input );       // any std::format-able answer, or aoc::unsolved
    auto  part_2( const Input& input );
}
AOC_DAY( 2026, 1, "Puzzle Title", parse, part_1, part_2 )
```

The runner reads the file, then times `parse`, `part_1` and `part_2` separately. Days do no timing or file handling. A multi-line answer (ASCII-art letters) prints under the table.

When the puzzle gives the example different numbers from the real puzzle (a grid size, a step count), take an `aoc::InputKind` as a second `parse` argument and pick them there; it's `aoc::InputKind::sample` under `--sample`. See `years/2024/days/day_14.cpp`.

## New day

VS Code: **Terminal > Run Task > AoC: new day**, or:

```powershell
./scripts/new_day.ps1 -Year 2026 -Day 1 "Puzzle Title"
```

This creates the day file from the template and empty input / sample files. The next build picks it up; a new `years/<YYYY>` folder needs nothing else. A year that needs an extra library gets its own `CMakeLists.txt` calling `aoc_add_year` (see `years/2015`).

## Build and run

VS Code with the CMake Tools extension: open the folder, pick the **MSVC (Ninja)** configure preset and a Debug / Release build preset, then use the **AoC: ...** launch configs (F5).

From any terminal, no developer prompt needed:

```powershell
cmake --preset vs
cmake --build --preset vs-release
./build/vs/Release/aoc.exe 2015 4
```

```
aoc                 every day of the latest year
aoc 2015            every day of 2015
aoc 2015 4          2015 day 4
aoc --all           every year
aoc 2015 4 --sample use years/2015/sample/day_04.txt
aoc --data <dir>    read inputs from another years folder
```

Use a Release build when comparing times; a Debug build says so at the top.

## What the measurements mean

- **Times** are wall-clock (`steady_clock`) per phase. Reading the file isn't counted.
- **Peak heap** is the most heap memory the day held at once, above what was live before `parse` started. The raw input text isn't counted. Global `operator new` / `delete` are replaced to count it, so it covers every container and string. Stack and static data aren't counted.
- **Allocs** is how many heap allocations the day made.
