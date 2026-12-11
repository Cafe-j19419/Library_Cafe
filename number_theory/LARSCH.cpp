#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int N;
ll C, H[200002];
vector<ll> dp;
vector<int> argmin;

void upd(int i, int k) {
    ll cur = dp[k] + C + (H[k] - H[i]) * (H[k] - H[i]);//A[i][k]
    if (cur < dp[i]) {
        dp[i] = cur;
        argmin[i] = k;
    }
}

void dfs(int l, int r) {
    if (r - l == 1) return;
    int m = (l + r) / 2;
    for (int k = argmin[l]; k <= argmin[r]; k++) upd(m, k);
    dfs(l, m);
    for (int k = l + 1; k <= m; k++) upd(r, k);
    dfs(m, r);
}

void larsch(int N) {
    dp = vector<ll>(N + 1, 8e18);
    argmin = vector<int>(N + 1, 0);
    dp[0] = 0;
    upd(N, 0);
    dfs(0, N);
}
/*
dp[0] = c
dp[i] = min(0<=j<i) A[i][j]
A[i][j] = dp[j] + cost[j][i] (j < i)(costはMonge)
型の行最小値問題を解くことが出来る。O(NlogN)

事前条件
・[0,r]行の最小値は完全に計算済
・第 r 行の最小値が第[0,r]列の範囲で計算済
事後条件
・[0,r] 行の最小値が完全に計算済
出力
・dp[i](i=0,1,2,...,N)
*/

int main() {
    // Sample 問題 EDPC-Z Flog3
    cin >> N >> C;
    for (int i = 0;i < N;i++) {
        cin >> H[i];
    }
    larsch(N - 1);
    cout << dp[N - 1];
    return 0;
}
