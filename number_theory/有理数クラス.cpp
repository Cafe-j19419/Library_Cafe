#include<iostream>
#include<vector>
using ll = long long;
using namespace std;

struct quo {
public:
	ll top = 0;
	ll bot = 1;
	void simple() {
		ll x = top;
		ll y = bot;
		while (y != 0) {
			ll t = x % y;
			x = y;
			y = t;
		}
		top /= x;
		bot /= x;
	}
};
quo operator+(const quo& a, const quo& b) {
	quo res;
	res.top = a.top * b.bot + b.top * a.bot;
	res.bot = a.bot * b.bot;
	res.simple();
	return res;
}
quo operator-(const quo& a, const quo& b) {
	quo res;
	res.top = a.top * b.bot - b.top * a.bot;
	res.bot = a.bot * b.bot;
	res.simple();
	return res;
}
quo operator*(const quo& a, const quo& b) {
	quo res;
	res.top = a.top * b.top;
	res.bot = a.bot * b.bot;
	res.simple();
	return res;
}
quo operator/(const quo& a, const quo& b) {
	quo res;
	res.top = a.top * b.bot;
	res.bot = a.bot * b.top;
	res.simple();
	return res;
}
bool operator<(const quo& a, const quo& b) {
	return a.top * b.bot < b.top * a.bot;
}
bool operator>(const quo& a, const quo& b) {
	return a.top * b.bot >= b.top * a.bot;
}
bool operator<=(const quo& a, const quo& b) {
	return a.top * b.bot <= b.top * a.bot;
}
bool operator>=(const quo& a, const quo& b) {
	return a.top * b.bot >= b.top * a.bot;
}