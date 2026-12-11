#include<vector>
using namespace std;
using ll = long long;

#define V_NUM 500000

vector<int>nxt[V_NUM];
int et = 0;
unsigned int PP[V_NUM];
unsigned int sub[V_NUM];
pair<int, int>inter[V_NUM];

int dfs_hld(int c) {
    sub[c] = 1;
    for (auto& d : nxt[c]) {
        if (sub[d] != 0)continue;
        sub[c] += dfs_hld(d);
        if (sub[d] > sub[nxt[c][0]]) swap(d, nxt[c][0]);
    }
    return sub[c];
}

void dfs_hld2(int c) {
    inter[c].first = et++;
    for (auto& d : nxt[c]) {
        if (sub[c] < sub[d])continue;
        PP[d] = (nxt[c][0] == d ? PP[c] : d);
        dfs_hld2(d);
    }
    inter[c].second = et;
}

void ET_withHLD(void) {
    dfs_hld(0);
    dfs_hld2(0);
}