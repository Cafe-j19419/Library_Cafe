#include <iostream>
#include <queue>
#include <vector>

using ll = long long;
using namespace std;

#define GRAPH_SIZE 5102
struct _edge {
    int to;
    int rev;
    ll cap;
    ll cost;
};

vector<pair<int, int>>pos;
vector<vector<_edge>>g(GRAPH_SIZE);
int add_edge(int from, int to, ll cap, ll cost) {
    int m = pos.size();
    pos.push_back({ from, g[from].size() });
    int from_id = (int)g[from].size();
    int to_id = (int)g[to].size();
    if (from == to) {
        to_id++;
    }
    g[from].push_back(_edge{ to, to_id, cap, cost });
    g[to].push_back(_edge{ from, from_id, 0, -cost });
    return m;
}

vector<pair<ll, ll>> slope(int s, int t, ll flow_limit) {
    vector<ll> dual(GRAPH_SIZE, 0);
    vector<ll> dist(GRAPH_SIZE, numeric_limits<ll>::max());
    vector<int> pv(GRAPH_SIZE, -1);
    vector<int> pe(GRAPH_SIZE, -1);
    vector<bool> vis(GRAPH_SIZE, 0);
    auto dual_ref = [&]() {
        fill(dist.begin(), dist.end(), numeric_limits<ll>::max());
        fill(pv.begin(), pv.end(), -1);
        fill(pe.begin(), pe.end(), -1);
        fill(vis.begin(), vis.end(), 0);
        struct Q {
            ll key;
            int to;
            bool operator<(Q r)const { return key > r.key; }
        };
        priority_queue<Q>que;
        dist[s] = 0;
        que.push(Q{ 0,s });
        while (que.size()) {
            int v = que.top().to;
            que.pop();
            if (vis[v]) continue;
            vis[v] = true;
            if (v == t) break;

            for (int i = 0; i < g[v].size(); i++) {
                auto e = g[v][i];
                if (vis[e.to] || !e.cap) continue;
                ll cost = e.cost - dual[e.to] + dual[v];
                if (dist[e.to] - dist[v] > cost) {
                    dist[e.to] = dist[v] + cost;
                    pv[e.to] = v;
                    pe[e.to] = i;
                    que.push(Q{ dist[e.to], e.to });
                }
            }
        }
        if (!vis[t]) {
            return false;
        }
        for (int v = 0; v < GRAPH_SIZE; v++) {
            if (!vis[v]) continue;
            dual[v] -= dist[t] - dist[v];
        }

        return true;
        };
    ll flow = 0, cost = 0, prev_cost_per_flow = -1;
    vector<pair<ll, ll>> result = { {0, 0} };

    while (flow < flow_limit) {
        if (!dual_ref()) break;
        ll c = flow_limit - flow;
        for (int v = t; v != s; v = pv[v]) {
            c = min(c, g[pv[v]][pe[v]].cap);
        }
        for (int v = t; v != s; v = pv[v]) {
            auto& e = g[pv[v]][pe[v]];
            e.cap -= c;
            g[v][e.rev].cap += c;
        }
        ll d = -dual[s];
        flow += c;
        cost += c * d;
        if (prev_cost_per_flow == d) {
            result.pop_back();
        }
        result.push_back({ flow, cost });
        prev_cost_per_flow = d;
    }
    return result;
}

ll minCost(int s, int t, ll flow_limit) {
    return slope(s, t, flow_limit).back().second;
}



