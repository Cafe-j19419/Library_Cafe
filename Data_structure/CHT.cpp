#include<bits/stdc++.h>
using namespace std;
using ll = long long;

ll div_floor(ll a, ll b) {
    return a / b - (a % b < 0);
}
struct Line {
    mutable ll k, m, p;
    bool operator< (Line o) const {
        return k < o.k;
    }
    bool operator< (ll x) const {
        return p < x;
    }
};
struct LineContainer : set<Line, less<>> {
    bool isect(iterator x, iterator y) {
        x->p = div_floor(x->m - y->m, y->k - x->k);
        return x->p >= y->p;
    }
    void add(ll k, ll m) {
        auto [x, f] = emplace(k, m, LLONG_MAX);
        if (!f && ((x->m) < m)) {
            x->m = m;
        }
        auto y = next(x);
        while (y != end() && isect(x, y)) {
            y = erase(y);
        }
        if (x != begin() && isect(--x, --y)) {
            isect(x, y = erase(y));
        }
        while (x != begin() && (--x)->p >= (--y)->p) {
            isect(x, y = erase(y));
        }
    }
    ll get(ll x) {
        auto [k, m, p] = *lower_bound(x);
        return k * x + m;
    }
};

//Using Sample : EDPC-Z

int main() {
    int N;
    ll C, H[200002];
    cin >> N >> C;
    for (int i = 0;i < N;i++) {
        cin >> H[i];
    }
    LineContainer S;
    ll dp[200002] = { 0 };
    for (int i = 1;i < N;i++) {
        S.add(2 * H[i - 1], -dp[i - 1] - H[i - 1] * H[i - 1]);
        dp[i] = C + H[i] * H[i] - S.get(H[i]);
    }
    cout << dp[N - 1];
    return 0;
}
