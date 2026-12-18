#pragma once
#include <cstdint>

namespace math
{
    template <typename T = int64_t> struct V2
    {
        T x;
        T y;

        auto operator<=>(const V2&) const = default;
        
        bool operator ==( const V2<T>& r ) const
        {
            return ( x == r.x && y == r.y );
        }

        V2<T>& operator +=( const V2<T>& r )
        {
            x += r.x; y += r.y;
            return *this;
        }

        V2<T> operator +( const V2<T>& r ) const
        {
            return { x + r.x, y + r.y };
        }

        V2<T> operator *( const T s ) const
		{
			return { x * s, y * s };
		}
    };
}