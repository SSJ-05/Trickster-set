// unnamed enums // 31.12.26 // ZeroK

/* WHAT: 
 * A strictly un-addressable compile time constants
 * inside a single .cpp file, or a class
 *
 * WHEN:
 * we want accidental refs &kVar/ ref binding to fail at compile time
 * we want integral constants with no enum symbol in .o file
 *
 * NOTE: for public headers, namespace wrapping stays the default
 * unscoped named enums - 
     * named enums introduces named type in type name and ADL ( Argument Dependent Lookup )
     * still leaks enumerators into enclosing scope 
 
 * scoped enums - 
     * fixes name leakage, but loses implicit conversion to std::size_t in this case
     * writing static_cast<std::size_t>(Sizes::kCacheSize) or std::to_underlying
 * */

#include <cstdint>
#include <cstdlib>
#include <cstddef>
#include <print>
#include <memory>

enum : std::size_t {
	kCacheSize = 1uz << 6,
	kLen = 1uz << 5
};

namespace Constants {
	inline constexpr std::size_t kCacheSize { 1uz << 6 };
	inline constexpr std::size_t kLen { 1uz << 5 };
}

int main() {
	
	constexpr std::uint32_t sample { 42 };

	alignas(kCacheSize) 
	std::uint32_t storage_a [ kLen ] {};

	storage_a[0] = sample;
	std::println("{}", storage_a[0]);


	alignas(Constants::kCacheSize)
	std::uint32_t storage_b [ Constants::kLen ] {};

	storage_b[0] = sample;
	std::println("{}", storage_b[0]);

	auto p = std::addressof( Constants::kCacheSize );
	// auto q = std::addressof( kCacheSize );	// fails to compile

	return EXIT_SUCCESS;
}

