#include<bits/stdc++.h>
using namespace std;
using ll = long long;
bool chmax(auto &a, auto b) {
    if (a >= b)return 0;
    a = b;
    return 1;
}
bool chmin(auto& a, auto b) {
    if (a <= b)return 0;
    a = b;
    return 1;
}

void solve() {
    return;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TESTCASES = 1;
    //次の行はコメントアウト以降を省略しないで書いて下さい
    //cin >> TESTCASES;
    while (TESTCASES--) {
        solve();
    }

    return 0;
}

/*
Math Memo
2 ^ 31 = 2147483648
2 ^ 32 = 4294967296
2 ^ 63 = 9223372036854775808
2 ^ 64 = 18446744073709551616

998244353 = 119 * 2 ^ 23 + 1
min primordial root = 3

1107296257 = 33 * 2 ^ 25 + 1
min primordial root = 10

可換環上の形式的冪級数F,G,Hが
F(G(x))= x , G(x) = xH(G(x))
をみたすとき
[x^n]G(x)^k = k/n・[x^(-k)]F(x)^(-n)
[x^n]G(x)^k = [x^(-k-1)]F(x)^(-n-1)・F'(x)
[x^n]G(x)^k = k/n・[x^(n-k)]H(x)^n
[x^n]G(x)^k = [x^(n-k)]H(x)^(n-1)・(H(x)-xH'(x))

Our Information

National Institute of Technology, Gunma Collage
Mulberry Field 
1135350
*/