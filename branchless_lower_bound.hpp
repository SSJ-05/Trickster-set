// lookup algos // 26.08.26 // ZeroK

#pragma once

#include <cstdint>
#include <immintrin.h>

namespace zerok {

// advantage: minimal asm, cmov
// invariant: n should be power of 2
template <typename T, typename U>
__attribute__(( hot ))
std::size_t branchless_lower_bound ( const T* arr, 
									 const std::size_t n, 
									 const U key ) 
{

	std::size_t pos {};

	for ( auto step { n }; (step >>= 1) > 0; ) {

		const std::size_t val  =  pos | step ;

		pos  =  ( arr[val - 1] < key )
				? val
				: pos;
	}
	return pos + ( arr[pos] < key );
}


// avx2 linear search
// algo: 1. broadcast key into 256bit register
// 	 2. load 4 64bit int values from array into 256bit register
// 	 3. compare for equality byte wise
// 	 4. move cmp mask to gen purpose register
// 	 5. if zero, move to next 4 elements in array
// 	 6. if not zero, find the index of element and return it
// 	 7. compile with -mavx2 flag

// invariant: n should be power of 2
// for best results, n <= 64
// template <typename T, typename U>
// __attribute__(( hot ))
// std::size_t avx2_linear_search ( const T* arr, const std::size_t n, const U key ) {
//
// 	// 8 lanes of 32bit
// 	const __m256i key_vec = 
// 		_mm256_set1_epi32( static_cast<std::size_t>(key) );	// broadcast key
//
//
// 	for ( auto i {0uz}; i + 8 <= n; i += 8 ) {
//
// 		// prefetch next 16 elements
// 		_mm_prefetch( &arr[ i + 16 ], _MM_HINT_T0 );
//
// 		const __m256i data  =  
// 			_mm256_loadu_si256( reinterpret_cast<const __m256i*>( &arr[i] ) );
//
// 		// compare 8 elements for equality
// 		const __m256i cmp  =  _mm256_cmpeq_epi32( data, key_vec );
//
// 		// get mask 1bit per element
// 		const unsigned mask  =  _mm256_movemask_epi8( cmp );	// 4 bits set if equal
//
//
// 		if ( mask ) {
//
// 			// find which element of the 4 matched
// 			return  i | ( __builtin_ctz( mask ) >> 2 );	
// 		}
// 	}
//
// 	return -1;
// }

} // namespace

