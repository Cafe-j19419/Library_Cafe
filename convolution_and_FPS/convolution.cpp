// this depends on modpow
#include <vector>
using ll = long long;
using namespace std;
#define modP 998244353
inline int rem(long long z) {
#ifdef __int128
    __int128 x = (__int128)z * 18479187003;
    x >>= 64;
    long long y = x * modP;
    return (int)(z - y + (z < y ? modP : 0));
#else
    return z % modP;
#endif
}
void NTT(vector<ll>& a, int d) {
    int n = a.size();
    static vector<ll> rt(2, 1);
    for (static int k = 2, s = 2; k < n; k *= 2, s++) {
        rt.resize(n);
        ll z[] = { 1, modpow(3, modP >> s, modP) };
        for (int i = k; i < 2 * k; i++) {
            rt[i] = rem(rt[i / 2] * z[i & 1]);
        }
    }
    vector<ll> rev(n);
    for (int i = 0; i < n; i++) {
        rev[i] = (rev[i / 2] | (i & 1) << d) / 2;
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    for (int k = 1; k < n; k *= 2) {
        for (int i = 0; i < n; i += 2 * k) {
            for (int j = 0; j < k; j++) {
                ll z = rem(rt[j + k] * a[i + j + k]);
                a[i + j + k] = rem(a[i + j] - z + modP);
                a[i + j] = rem(a[i + j] + z);
            }
        }
    }
}
vector<ll> convolution(vector<ll> a, vector<ll> b) {
    int s = a.size() + b.size() - 1;
    int d = 1;
    while (s > (1 << d)) {
        d++;
    }
    int n = 1 << d;
    a.resize(n);
    b.resize(n);
    NTT(a, d);
    NTT(b, d);
    for (int i = 0; i < n; i++) {
        a[i] = rem(a[i] * b[i]);
    }
    ll v = modP - (modP >> d);
    for (int i = 0; i < n; i++) {
        b[i] = rem(a[-i & (n - 1)] * v);
    }
    NTT(b, d);
    b.resize(s);
    return b;
}