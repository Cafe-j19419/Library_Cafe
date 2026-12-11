#include<bits/stdc++.h>
#define ll __int128_t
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

//合成数確定なら0，おそらく素数なら1
bool Miller(ll X) {
	bool small = 0;
	const ll TBL[7] = { 2,325,9375,28178,450775,9780504,1795265022 };
	if (X < LLONG_MAX) {
		small = 1;
	}
	if (!(X & 1)) {
		if (X <= 2) {
			return 1;
		}
		else {
			return 0;
		}
	}
	ll S = (X - 1) & (1 - X);
	ll T = (X - 1) / S;
	int chk = small ? 7 : 32;
	while (chk--) {
		ll A = small ? TBL[chk] : rand() + 2;
		ll M = modpow(A, T, X);
		if (M != 1) {
			ll j;
			for (j = 1;j < S;j <<= 1) {
				if (X - 1 == M)break;
				M = modpow(M, 2, X);
			}
			if (j == S)return 0;
		}
	}
	return 1;
}

vector<long long> rho(long long inN) {
	ll N = inN;
	vector<long long>V, P;
	while (1) {
		if (N <= 1'000'000'000'000) {
			V.push_back(N);
			break;
		}
		if (Miller(N)) {
			P.push_back(N);
			break;
		}
		ll X = rand() + 2;
		ll Y = (modpow(X, 2, N) + 1LL) % N;
		while (1) {
			ll Z = min(abs(X - Y), N);
			ll G = max(abs(X - Y), N);
			while (Z) {
				ll T = G % Z;
				G = Z;
				Z = T;
			}
			if (1 < G) {
				if (G == N) {
					X = rand() + 2;
					Y = (modpow(Y, 2, N) + 1LL) % N;
				}
				if (G * G < N) {
					V.push_back(G);
					N /= G;
				}
				else {
					V.push_back(N / G);
					N = G;
				}
				break;
			}
			X = (modpow(X, 2, N) + 1LL) % N;
			Y = (modpow(Y, 2, N) + 1LL) % N;
			Y = (modpow(Y, 2, N) + 1LL) % N;
		}
	}
	static bool fir = 0;
	static bool notPrime[1000000] = { 0 };
	if (!fir) {
		fir = 1;
		notPrime[0] = notPrime[1] = 1;
		for (int i = 2;i < 1000000;i++) {
			if (notPrime[i])continue;
			for (int j = 2 * i;j < 1000000;j += i) {
				notPrime[j] = 1;
			}
		}
	}
	for (int i = 0;i < V.size();i++) {
		long long now = V[i];
		for (long long j = 2;j < 1000000;j++) {
			while (now % j == 0) {
				now /= j;
				P.push_back(j);
			}
			if (now == 1)break;
		}
		if (now != 1)P.push_back(now);
	}
	sort(P.begin(), P.end());
	return P;
}

int main() {
	long long ininN;
	cin >> ininN;
	auto PPP = rho(ininN);
	for (int i = 0;i < PPP.size();i++) {
		cout << PPP[i] << " ";
	}
}