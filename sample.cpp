// a toy gaming project // turn based game // 18.12.26 // ZeroK
// experiment - compressing Enemy size thru bitfields and testing designated initializers in C++20
#include <bits/stdc++.h>

using namespace std;



int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);

	struct Enemy {
		uint32_t isAlive : 1	{ 1 };
		uint32_t health  : 10	{};
		uint32_t attack  : 4	{};
		uint32_t 	     : 17; 	// padding (optional) - to reach 4 bytes
	};
	static_assert( sizeof(Enemy) == 4 );
	Enemy en { .isAlive= 1, .health= 100, .attack= 8 };
	
	struct Hero {
		uint32_t isAlive { 1 };
		uint32_t health {};
		uint32_t attack {};

		[[ maybe_unused ]]
		uint32_t pad {};
		// or
		// uint32_t : 31;		// padding to reach 16 bytes
	};
	static_assert( sizeof(Hero) == 16 );
	Hero he { .health= 500, .attack= 10 };
	
	cout << sizeof(Enemy) << ' ' << sizeof (Hero) << '\n';

	while ( en.isAlive && he.isAlive ) {

		en.health -= he.attack;
		if ( en.health <= 0 ) { 
			en.health  = 0; 
			en.isAlive = 0; 
			break;
		}
		cout << "Hero attacks. Enemy health reduces to " << en.health << '\n';

		he.health -= en.attack;
		if ( he.health <= 0 ) { 
			he.health  = 0; 
			he.isAlive = 0; 
			break;
		}
		cout << "Enemy attacks. Hero health reduces to " << he.health << '\n';
	}
	cout << ( he.isAlive ? "Hero wins\n" : "Enemy wins\n" );


	return 0;
}
