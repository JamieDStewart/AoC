// Replaces global operator new / delete with versions that count bytes.
//
// Each block carries its requested size in a small header just before the
// pointer handed out, so delete knows how much to take off the live count.

#include "aoc/memory.h"

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <new>

#if defined( _MSC_VER )
#include <malloc.h>
#endif

namespace
{
	std::atomic<size_t> s_live_bytes{ 0 };
	std::atomic<size_t> s_peak_bytes{ 0 };
	std::atomic<size_t> s_allocations{ 0 };

	constexpr size_t HEADER_SIZE = alignof( std::max_align_t );
	constexpr size_t DEFAULT_ALIGNMENT = __STDCPP_DEFAULT_NEW_ALIGNMENT__;

	void note_allocation( const size_t size )
	{
		const size_t live = s_live_bytes.fetch_add( size, std::memory_order_relaxed ) + size;
		s_allocations.fetch_add( 1, std::memory_order_relaxed );
		size_t peak = s_peak_bytes.load( std::memory_order_relaxed );
		while ( live > peak && !s_peak_bytes.compare_exchange_weak( peak, live, std::memory_order_relaxed ) )
		{
		}
	}

	size_t header_offset( const size_t alignment )
	{
		return std::max( HEADER_SIZE, alignment );
	}

	void* raw_allocate( const size_t total, const size_t alignment )
	{
		if ( alignment <= DEFAULT_ALIGNMENT )
		{
			return std::malloc( total );
		}
#if defined( _MSC_VER )
		return _aligned_malloc( total, alignment );
#else
		const size_t rounded = ( total + alignment - 1 ) / alignment * alignment;
		return std::aligned_alloc( alignment, rounded );
#endif
	}

	void raw_free( void* raw, const size_t alignment )
	{
		if ( alignment <= DEFAULT_ALIGNMENT )
		{
			std::free( raw );
			return;
		}
#if defined( _MSC_VER )
		_aligned_free( raw );
#else
		std::free( raw );
#endif
	}

	void* tracked_allocate( size_t size, const size_t alignment ) noexcept
	{
		if ( size == 0 )
		{
			size = 1;
		}
		const size_t offset = header_offset( alignment );
		void* raw = raw_allocate( size + offset, alignment );
		if ( raw == nullptr )
		{
			return nullptr;
		}
		std::byte* user = static_cast<std::byte*>( raw ) + offset;
		std::memcpy( user - sizeof( size_t ), &size, sizeof( size_t ) );
		note_allocation( size );
		return user;
	}

	void tracked_free( void* pointer, const size_t alignment ) noexcept
	{
		if ( pointer == nullptr )
		{
			return;
		}
		std::byte* user = static_cast<std::byte*>( pointer );
		size_t size = 0;
		std::memcpy( &size, user - sizeof( size_t ), sizeof( size_t ) );
		s_live_bytes.fetch_sub( size, std::memory_order_relaxed );
		raw_free( user - header_offset( alignment ), alignment );
	}

	// Throwing new retries through the new-handler, as the standard requires.
	void* allocate_or_throw( const size_t size, const size_t alignment )
	{
		while ( true )
		{
			if ( void* pointer = tracked_allocate( size, alignment ) )
			{
				return pointer;
			}
			const std::new_handler handler = std::get_new_handler();
			if ( handler == nullptr )
			{
				throw std::bad_alloc();
			}
			handler();
		}
	}
}

aoc::memory::Stats aoc::memory::current()
{
	return { s_live_bytes.load( std::memory_order_relaxed ), s_peak_bytes.load( std::memory_order_relaxed ), s_allocations.load( std::memory_order_relaxed ) };
}

void aoc::memory::reset_peak()
{
	s_peak_bytes.store( s_live_bytes.load( std::memory_order_relaxed ), std::memory_order_relaxed );
}

// clang-format off
void* operator new( size_t size )                                                    { return allocate_or_throw( size, DEFAULT_ALIGNMENT ); }
void* operator new[]( size_t size )                                                  { return allocate_or_throw( size, DEFAULT_ALIGNMENT ); }
void* operator new( size_t size, std::align_val_t align )                            { return allocate_or_throw( size, static_cast<size_t>( align ) ); }
void* operator new[]( size_t size, std::align_val_t align )                          { return allocate_or_throw( size, static_cast<size_t>( align ) ); }
void* operator new( size_t size, const std::nothrow_t& ) noexcept                    { return tracked_allocate( size, DEFAULT_ALIGNMENT ); }
void* operator new[]( size_t size, const std::nothrow_t& ) noexcept                  { return tracked_allocate( size, DEFAULT_ALIGNMENT ); }
void* operator new( size_t size, std::align_val_t align, const std::nothrow_t& ) noexcept   { return tracked_allocate( size, static_cast<size_t>( align ) ); }
void* operator new[]( size_t size, std::align_val_t align, const std::nothrow_t& ) noexcept { return tracked_allocate( size, static_cast<size_t>( align ) ); }

void operator delete( void* pointer ) noexcept                                       { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete[]( void* pointer ) noexcept                                     { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete( void* pointer, size_t ) noexcept                               { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete[]( void* pointer, size_t ) noexcept                             { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete( void* pointer, std::align_val_t align ) noexcept               { tracked_free( pointer, static_cast<size_t>( align ) ); }
void operator delete[]( void* pointer, std::align_val_t align ) noexcept             { tracked_free( pointer, static_cast<size_t>( align ) ); }
void operator delete( void* pointer, size_t, std::align_val_t align ) noexcept       { tracked_free( pointer, static_cast<size_t>( align ) ); }
void operator delete[]( void* pointer, size_t, std::align_val_t align ) noexcept     { tracked_free( pointer, static_cast<size_t>( align ) ); }
void operator delete( void* pointer, const std::nothrow_t& ) noexcept                { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete[]( void* pointer, const std::nothrow_t& ) noexcept              { tracked_free( pointer, DEFAULT_ALIGNMENT ); }
void operator delete( void* pointer, std::align_val_t align, const std::nothrow_t& ) noexcept   { tracked_free( pointer, static_cast<size_t>( align ) ); }
void operator delete[]( void* pointer, std::align_val_t align, const std::nothrow_t& ) noexcept { tracked_free( pointer, static_cast<size_t>( align ) ); }
// clang-format on
