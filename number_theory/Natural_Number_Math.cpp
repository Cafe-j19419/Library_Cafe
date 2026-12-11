#include <iostream>
using ll = long long;
using namespace std;

//sigma(0<=i<N)floor(Ai+B/M)
ll floor_sum(ll n, ll m, ll a, ll b) {
    ll a1 = a / m;
    ll a2 = a % m;
    ll s = a1 * n * (n - 1) / 2;
    ll b1 = b / m;
    ll b2 = b % m;
    if (a2 == 0) {
        return s + b1 * n;
    }
    ll k = (a2 * (n - 1LL) + b2) / m;
    return s + n * (k + b1) - floor_sum(k, a2, m, m + a2 - b2 - 1);
}

//aとbの最大公約数
ll gcd(ll a, ll b) {
    ll x, y, t;
    if (a > b) {
        x = a;
        y = b;
    }
    else {
        x = b;
        y = a;
    }
    while (y != 0) {
        t = x % y;
        x = y;
        y = t;
    }
    return x;
}

//ax + by = cを解き、(x,y)を返却
pair<ll, ll> ex_Euclidean(ll a, ll b, ll c) {
    if (b == 0) {
        return { c / a,0 };
    }
    else {
        pair<ll, ll>tmp;
        tmp = ex_Euclidean(b, a % b, c);
        return{ tmp.second,tmp.first - (a / b) * tmp.second };
    }
}

//中国剰余定理　div1で割るとrem1余り、div2で割るとrem2余る最小の整数
ll crt(ll rem1, ll div1, ll rem2, ll div2) {
    auto tmp = ex_Euclidean(div1, div2, 1);
    auto res = (rem1 * div2 * tmp.second + rem2 * div1 * tmp.first) % (div1 * div2);
    return (res + (div1 * div2)) % (div1 * div2);
}

//乗法逆元　modulo inverse
ll inv(ll a, ll m) {
    if (gcd(a, m) != 1)return -1;
    return (ex_Euclidean(a, m, 1).first + m) % m;
}