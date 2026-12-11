using ll = long long;
using namespace std;
ll modpow(ll b, ll e, ll q) {
	ll ans = 1;
	for (int i = 62; i >= 0; i--) {
		ans = ans * ans;
		ans %= q;
		if ((e >> i) & 1) {
			ans *= b;
		}
		ans %= q;
	}
	return ans;
}