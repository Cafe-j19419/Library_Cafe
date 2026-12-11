#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int N;
int tmp_dist[200002];
vector<pair<int, int>>nxt[200002];//行先,距離
bool cent[200002];//削除フラグ
unordered_map<int, int>enable[200002];
ll ans;//最終解答の集計
int centroid_cand;
int search_center(int now, int parent, int size) {//与えられた部分木内の重心を見つける　変更非推奨
    int res = 1;
    bool ok = 1;
    for (int j = 0;j < nxt[now].size();j++) {
        if (parent != nxt[now][j].first && !cent[nxt[now][j].first]) {
            auto X = search_center(nxt[now][j].first, now, size);
            if (X > size / 2) {
                ok = 0;
            }
            res += X;
        }
    }
    if (size - res > size / 2) {
        ok = 0;
    }
    if (ok) {
        centroid_cand = now;
    }
    return res;
}

int size_dfs(int now, int parent) {//与えられた部分木内の頂点数を数える　変更非推奨
    int res = 1;
    bool ok = 1;
    for (int j = 0;j < nxt[now].size();j++) {
        if (parent != nxt[now][j].first && !cent[nxt[now][j].first]) {
            auto X = size_dfs(nxt[now][j].first, now);
            res += X;
        }
    }
    return res;
}

void adhoc_subtree(int now, int parent, int root, int dist, int cnt) {
    if (enable[root].find(/**/) != enable[root].end()) {//重心を跨いだ他部分木に対しての寄与反映
        ans += /**/
    }
    for (int j = 0;j < nxt[now].size();j++) {
        if (parent != nxt[now][j].first && !cent[nxt[now][j].first]) {
            adhoc_subtree(nxt[now][j].first, now, root, dist + nxt[now][j].second, cnt + 1);
        }
    }
}

void apply_subtree(int now, int parent, int root, int dist, int cnt) {
    if (enable[root].find(/**/) != enable[root].end()) {//寄与データをApplyする
        enable[root][/**/] += /**/
    }
    else {
        enable[root][/**/] = /**/
    }
    for (int j = 0;j < nxt[now].size();j++) {
        if (parent != nxt[now][j].first && !cent[nxt[now][j].first]) {
            apply_subtree(nxt[now][j].first, now, root, dist + nxt[now][j].second, cnt + 1);
        }
    }
}

void conq(int now) {
    search_center(now, -1, size_dfs(now, -1));
    int C = centroid_cand;
    cent[C] = 1;
    enable[C][/**/] = /**/ // 重心そのものによる寄与
    for (int i = 0;i < nxt[C].size();i++) {//重心によって切られた各部分木を舐める
        if (cent[nxt[C][i].first])continue;
        adhoc_subtree(nxt[C][i].first, C, C, nxt[C][i].second, 1);
        apply_subtree(nxt[C][i].first, C, C, nxt[C][i].second, 1);
    }
    for (int i = 0;i < nxt[C].size();i++) {//この重心を跨がないパスを再帰的に計算
        if (cent[nxt[C][i].first])continue;
        conq(nxt[C][i].first);
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    for (int i = 1;i < N;i++) {
        int U, V;
        cin >> U >> V;
        U--;
        V--;
        nxt[U].push_back({ V,0 });
        nxt[V].push_back({ U,0 });
    }
    ans = 0;//例
    conq(0);//例
    cout << ans;
    return 0;
}