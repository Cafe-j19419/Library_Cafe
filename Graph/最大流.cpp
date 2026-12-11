#include <bits/stdc++.h>
using ll = long long;
using namespace std;

#define GRAPH_SIZE 190003
vector<int>chk(GRAPH_SIZE), level;
vector<vector<pair<int, pair<ll, int>>>>G(GRAPH_SIZE);

ll dfs(int S, const int T, ll able) {
    if (S == T)return able;
    while (chk[S] < G[S].size()) {
        int j = chk[S];
        if (G[S][j].second.first > 0 && level[S] < level[G[S][j].first]) {
            ll flow = dfs(G[S][j].first, T, min(able, G[S][j].second.first));
            if (flow > 0) {
                G[S][j].second.first -= flow;
                G[G[S][j].first][G[S][j].second.second].second.first += flow;
                return flow;
            }
        }
        chk[S]++;
    }
    return 0;
}

void add_edge(int U, int V, ll cap) {
    G[U].push_back({ V,{cap, G[V].size()} });
    G[V].push_back({ U,{0, G[U].size() - 1} });
}

ll maxFlow(int S, int T) {
    ll res = 0;
    while (1) {
        vector<int>levell(GRAPH_SIZE, -1);
        levell[S] = 0;
        queue<int>Q;
        Q.push(S);
        while (!Q.empty()) {
            int now = Q.front();
            Q.pop();
            for (int j = 0;j < G[now].size();j++) {
                if (G[now][j].second.first > 0 && levell[G[now][j].first] == -1) {
                    levell[G[now][j].first] = levell[now] + 1;
                    Q.push(G[now][j].first);
                }
            }
        }
        if (levell[T] == -1)break;
        level = levell;
        for (int i = 0;i < GRAPH_SIZE;i++)chk[i] = 0;
        while (1) {
            ll flow = dfs(S, T, 4e18);
            if (flow == 0)break;
            res += flow;
        }
    }
    return res;
}



