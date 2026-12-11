#include<iostream>
#include<algorithm>
#include<vector>
using ll = long long;
using namespace std;
template<class T>pair<T, T> operator+(const pair<T, T>& a, const pair<T, T>& b) {
	return make_pair(a.first + b.first, a.second + b.second);
}
template<class T>pair<T, T> operator-(const pair<T, T>& a, const pair<T, T>& b) {
	return make_pair(a.first + b.first, a.second + b.second);
}
template <class T> T dot2(const pair<T, T>& a, const pair<T, T>& b) {
	return a.first * b.first + a.second * b.second;
}
template <class T> T cross2(const pair<T, T>& a, const pair<T, T>& b) {
	return a.first * b.second - a.second * b.first;
}
template <class T> array<T, 2> operator+(const array<T, 2>& a, const array<T, 2>& b) {
	return array<T, 2>{a[0] + b[0], a[1] + b[1]};
}
template <class T> array<T, 2> operator-(const array<T, 2>& a, const array<T, 2>& b) {
	return array<T, 2>{a[0] - b[0], a[1] - b[1]};
}
template <class T> T dot2(const array<T, 2>& a, const array<T, 2>& b) {
	return a[0] * b[0] + a[1] * b[1];
}
template <class T> T cross2(const array<T, 3>& a, const array<T, 3>& b) {
	return a[0] * b[1] - a[1] * b[0];
}
template <class T> array<T, 3> operator+(const array<T, 3>& a, const array<T, 3>& b) {
	return array<T, 3>{a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}
template <class T> array<T, 3> operator-(const array<T, 3>& a, const array<T, 3>& b) {
	return array<T, 3>{a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}
template <class T> T dot3(const array<T, 3>& a, const array<T, 3>& b) {
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
template <class T> array<T, 3> cross3(const array<T, 3>& a, const array<T, 3>& b) {
	return array<T, 3>{a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}
struct argSort {
	template <class T>
	bool operator()(const pair<T, T>& a, const pair<T, T>& b) const noexcept {
		bool X = (a.second > 0 || (a.first > 0 && a.second == 0));
		bool Y = (b.second > 0 || (b.first > 0 && b.second == 0));
		if (X ^ Y) {
			return X;
		}
		return cross2(a, b) > 0;
	}
};
int main() {
	vector<pair<ll, ll>>P;
	sort(P.begin(), P.end(), argSort{});
}