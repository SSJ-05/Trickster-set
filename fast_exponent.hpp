// fast exponentiation // 14.10.26 // ZeroK

#pragma once
#include <cstdint>

// std::uint64_t might overflow for 2^64
// might need bigger mod or 'unsigned __int128'

namespace zerok {

// fast exponentiation
std::uint64_t power ( std::uint64_t base, 
		      std::uint64_t exp, std::uint64_t mod ) {

	std::uint64_t result { 1 };
	base %= mod;
	while ( exp > 0 ) {
		if ( exp & 1 ) result = result * base % mod;
		base = base * base % mod;
		exp >>= 1;
	}

	return result;
}

} // namespace

