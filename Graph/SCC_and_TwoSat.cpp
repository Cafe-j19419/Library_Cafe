#include <vector>
using namespace std;

void dfs(int c, vector<vector<int>>& nxt, vector<bool>& v, vector<int>& res) {
	v[c] = 1;
	for (int i = 0;i < nxt[c].size();i++) {
		if (v[nxt[c][i]])continue;
		dfs(nxt[c][i], nxt, v, res);
	}
	res.push_back(c);
}

vector<vector<int>> SCC(int N, vector<vector<int>>& nxt) {
	vector<bool>vis(N, 0);
	vector<int>tmp, stk;
	for (int i = 0;i < N;i++) {
		if (vis[i])continue;
		dfs(i, nxt, vis, tmp);
		stk.insert(stk.end(), tmp.begin(), tmp.end());
		tmp.clear();
	}
	vector<vector<int>>res, rev(N, vector<int>());
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < nxt[i].size();j++) {
			rev[nxt[i][j]].push_back(i);
		}
	}
	vis = vector<bool>(N, 0);
	for (int i = N - 1;i >= 0;i--) {
		if (vis[stk[i]])continue;
		dfs(stk[i], rev, vis, tmp);
		res.push_back(tmp);
		tmp.clear();
	}
	return res;
}

vector<bool> TwoSat(int N, vector<pair<pair<int, bool>, pair<int, bool>>>OR) {
	vector<vector<int>>nxt(2 * N, vector<int>());
	for (int i = 0;i < OR.size();i++) {
		int A = OR[i].first.first + (int)(!OR[i].first.second) * N;
		int B = OR[i].second.first + (int)(!OR[i].second.second) * N;
		nxt[(A + N) % (2 * N)].push_back(B);
		nxt[(B + N) % (2 * N)].push_back(A);
	}
	auto X = SCC(2 * N, nxt);
	vector<int> Lv(2 * N);
	for (int i = 0;i < X.size();i++) {
		for (int j = 0;j < X[i].size();j++) {
			Lv[X[i][j]] = i;
		}
	}
	vector<bool>res(N), unsat(0);
	for (int i = 0;i < N;i++) {
		if (Lv[i] > Lv[i + N]) {
			res[i] = 1;
		}
		else if (Lv[i] == Lv[i + N]) {
			return unsat;
		}
	}
	return res;
}