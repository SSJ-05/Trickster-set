// template func for comparing floats // 21.12.26 // ZeroK
#include <algorithm>
#include <cmath>
#include <concepts>
#include <iostream>

// relative floating point comparison
// return true if diff b/w a and b is within fractional tolerance of relEpsilon
template <std::floating_point T>
constexpr bool approxEqual_rel ( T a, T b, T relEpsilon ) noexcept 
{
	const T scale { std::max( std::abs(a), std::abs(b) ) };
	return ( std::abs(a - b) <= scale * relEpsilon );
}


// absEpsilon acts as near-zero floor before falling back to relEpsilon
// note the parameter order - relative epsilon before absolute epsilon
template <std::floating_point T>
constexpr bool approxEqual_abs ( T a, T b, T relEpsilon, T absEpsilon ) noexcept 
{
	if ( std::abs(a - b) <= absEpsilon ) return true;
	return  approxEqual_rel( a, b, relEpsilon );
}


int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr); std::cout.tie(nullptr);

	constexpr float a { 1.0e6f };
	constexpr float b { 1.0e6f + 0.005f };

	// domain tuned - not global values
	constexpr float relEps { 1e-8f };
	constexpr float absEps { 1e-12f };
	
	constexpr bool ok { approxEqual_abs( a, b, relEps, absEps ) };
	std::cout << ( ok ? "yes\n" : "no\n" );

	return 0;
}

