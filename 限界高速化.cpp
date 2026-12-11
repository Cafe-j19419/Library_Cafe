#include<iostream>
using ll = long long;
using namespace std;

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
    
ll F[20000002];
ll IV[20000002];
ll IVF[20000002];
void init() {
    F[0] = 1;
    for (int i = 1; i <= 20000000; i++) {
        F[i] = rem(F[i - 1] * (ll)i);
    }
    IV[1] = 1;
    for (int i = 2; i <= 20000000; i++) {
        IV[i] = rem((ll)(modP - IV[modP % i]) * (ll)(modP / i));
    }
    IVF[0] = 1;
    for (int i = 1; i <= 20000000; i++) {
        IVF[i] = rem(IVF[i - 1] * IV[i]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return 0;
}