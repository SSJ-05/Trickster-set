// working example of perfect forwarding // 30.12.26 // ZeroK
/* Intro:
 * constructs Entry into a cache aligned Slot
 * using perfect forwarding
 * then check 'consume' func if it sees lvalues as lvalues
 * and temporaries as rvalues
 * */

#include <print>
#include <utility>	// for std::forward
#include <cstdlib>
#include <cstddef>
#include <cstdint>
#include <memory>

struct Entry {
	std::uint64_t id {};
	const char* label {};	
};	// size 16 bytes

template <typename T>
struct Slot {
	alignas(64) std::byte storage[ sizeof( T ) ];
	T* ptr {};

	// pass variadic ctor for in-place construction to avoid
	// making copies of temporaries on the way to storage
	template <typename... Args>
	T& emplace ( Args&&... args ) {
		if (ptr) std::destroy_at(ptr);	// run dtor first when overwriting ptr
		ptr = std::construct_at( 
			reinterpret_cast<T*>(storage),
			std::forward<Args>(args)... 
		      );

		return *ptr;
	}

	~Slot() {
		if (ptr) std::destroy_at(ptr);
	}
};

void consume ( Entry& e ) { std::println( "Lvalue: {}", e.id ); }
void consume ( Entry&& e ) { std::println( "Rvalue: {}", e.id ); }

// preserve the value of x, whether its 
// lvalue or rvalue when passed to this func
template <typename T>
void forward_to_consume ( T&& x ) {
	consume( std::forward<T>(x) );
}

int main() {
	
	Slot<Entry> slot;
	auto& e = slot.emplace( 555, "ok" );

	forward_to_consume(e);				// lvalue
	forward_to_consume( Entry{777, "temp"} );	// rvalue

	return EXIT_SUCCESS;	
}
