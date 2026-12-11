/*
pb_ds チートシート

C++ std::set,multiset の上位互換で、以下のメゾット等が存在する
find_by_order(k)：0-indexed で k 番目に小さい要素のイテレータを取得
order_of_key(x)：x 未満の要素数を取得
*/

#include <bits/stdc++.h>
using ll = long long;
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;
typedef tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
typedef tree<ll, null_type, less_equal<ll>, rb_tree_tag, tree_order_statistics_node_update> multi_ordered_set;

// Using Sample : ABC484-E

int main() {
    //count (i,j) that L <= A[i]+...+A[j] <= R
    int N;
    cin >> N;
    ll L, R;
    cin >> L >> R;

    vector<ll>A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
    vector<ll>S(N + 1);
    multi_ordered_set ST;
    for (int i = 0; i < N; i++) {
        S[i + 1] = A[i] + S[i];
    }
    ll ans = 0;
    ST.insert(S[0]);
    for (int i = 1; i <= N; i++) {
        ans += (ll)(N - ST.order_of_key(S[i] - R));
        ans -= (ll)(N - ST.order_of_key(S[i] - (L - 1)));
        ST.insert(S[i]);
    }
    cout << ans;
    return 0;
}
