// experiment with bitmask // 18.12.26 // ZeroK
#include <bits/stdc++.h>

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);


	enum { up= 0, down= 1, eleft= 2, eright= 3 };
	bitset<4> pos;
	pos.set(up);
	pos.reset(down);
	pos.reset(eleft);
	pos.set(eright);

	cout << "in air  : " << ( pos.test(up)  ? "yes\n" : "no\n" );
	cout << "on land : " << ( pos.test(down)? "yes\n" : "no\n" );


	// positional bitmasks
	constexpr uint8_t  pos_up    { 0b0001 };
	constexpr uint8_t  pos_down  { 0b0010 };
	constexpr uint8_t  pos_right { 0b0100 };
	constexpr uint8_t  pos_left  { 0b1000 };

	uint8_t player_pos { 0b0010 };	// default pos = down, not moving

	// '~' causes integer promotion to int 
	// need to cast back to uint8_t
	player_pos &= static_cast<uint8_t>( ~pos_down );  // clear down bit
	player_pos |= ( pos_up | pos_right );	// jump right

	cout << "in air  : " << ( player_pos & pos_up   ? "Yes\n" : "No\n" );
	cout << "on land : " << ( player_pos & pos_down ? "Yes\n" : "No\n" );

	return 0;
}
