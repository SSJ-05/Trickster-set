// compare ints of diff sizes // 21.12.26 // ZeroK
#include <utility>
#include <cstdint>
#include <iostream>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr); std::cout.tie(nullptr);

	int a { -4 };
	auto b { 4ull };
	auto c { static_cast<std::make_unsigned_t<decltype(b)>>(a) };

	std::cout << c << '\n';
	std::cout << std::cmp_less( a, b ) << '\n';	// 1 = true
	std::cout << ( b >= c ) << '\n';		// 0 = false

	// as you can see variable c overflows after conversion
	// therefore its safe to use std::cmp_less/equal/greater
	// when comparing ints of diff sizes


	return 0;
}
