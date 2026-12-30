// returning the address of func // 28.12.26 // ZeroK
/*
 * using operator& doesnt work - compile error - cannot take address of rvalue 
 * &retbyval() would invoke the func returning a prvalue
 *
 * also std::ref and std::reference_wrapper wouldnt work
 * std::ref(retbyval()) would invoke the func and wrap the return value in reference
 * returning compile error
 * these features are for wrapping in reference - not returning addresses
 *
 * we tried to pass w/o invoking the func - retbyval and &retbyval
 * both instances decayed to function ptr which is then implicitly converted to bool
 * std::ostream doesnt have an overload for function ptr
 * bool is processed to be true for non null and prints 1
 * (for null it evaluates to false and prints 0)
 * 
 * therefore we use reinterpret_cast<const void*> and 
 * pass the name of func w/o invocations.
 *
 * WHY const void* - 
 	* std::ostream  has overload for const void*, unlike func ptr
 	* this overload formats a ptr as hexadecimal to get address
	* const for read-only inspection and const objects
	* alternatives - 
		std::printf("%p\n", (void*)retbyref );
 * */
#include <bits/stdc++.h>

int retbyval() { int x = 4; return x; }

int main() {
	std::cout << ("main starts...") << '\n';

	// std::cout << &retbyref() << '\n';	// error
	// std::cout << &retbyref << '\n';	// returns 1
	
	std::cout << reinterpret_cast<const void*>(retbyval) << '\n'; // prints address of func

	std::printf("%p\n", (void*)retbyref );	// same ABI, output

	std::cout << ("main ends...") << '\n';
	return EXIT_SUCCESS;
}
