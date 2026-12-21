// template func for comparing floats // 21.12.26 // ZeroK
#include <algorithm>
#include <cmath>
#include <limits>
#include <concepts>
#include <iostream>

template<std::floating_point T>
constexpr bool approxEqual ( T a, T b ) noexcept 
{
	const T scale { std::max( { T{1}, std::abs(a), std::abs(b) } ) };

	return ( std::abs(a - b) <= scale * std::numeric_limits<T>::epsilon() );
}


int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr); std::cout.tie(nullptr);

	constexpr float a { 0.0f };
	constexpr float b { 1.0e-7f };
	
	constexpr bool ok { approxEqual( a, b ) };
	std::cout << ( ok ? "yes\n" : "no\n" );

	return 0;
}
