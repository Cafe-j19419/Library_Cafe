#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <queue>
using namespace std;

vector<map<char, int>>Tr(1);
vector<bool>Ac(1);
vector<int>fail;
void add(string S) {
    int now = 0;
    for (int i = 0;i < S.size();i++) {
        if (Tr[now].find(S[i]) == Tr[now].end()) {
            Tr.push_back(map<char, int>());
            Ac.push_back(0);
            Tr[now][S[i]] = Tr.size() - 1;
            now = Tr.size() - 1;
        }
        else {
            now = Tr[now][S[i]];
        }
    }
    Ac[now] = 1;
}
bool match(string S) {
    int now = 0;
    for (int i = 0;i < S.size();i++) {
        if (Tr[now].find(S[i]) == Tr[now].end()) {
            return 0;
        }
        else {
            now = Tr[now][S[i]];
        }
    }
    return Ac[now];
}
void calc_failure_link() {
    fail.resize(Tr.size());
    fail[0] = 0;
    queue<int>Q, search;
    for (auto itr = Tr[0].begin();itr != Tr[0].end();itr++) {
        int j = (*itr).second;
        fail[j] = 0;
        Q.push(j);
    }
    while (!Q.empty()) {
        int now = Q.front();
        Q.pop();
        for (auto itr = Tr[now].begin();itr != Tr[now].end();itr++) {
            char c = (*itr).first;
            int f = fail[now];
            while (Tr[f].find(c) == Tr[f].end()) {
                f = fail[f];
                if (f == 0) {
                    break;
                }
            }
            int j = (*itr).second;
            if (f == 0 && Tr[f].find(c) == Tr[f].end()) {
                fail[j] = 0;
            }
            else {
                fail[j] = Tr[f][c];
            }
            Q.push(j);
        }
    }
    vector<pair<int, int>>invfail;
    for (int i = 1;i < Ac.size();i++) {
        if (fail[i] != 0) {
            invfail.push_back({ fail[i],i });
        }
    }
    sort(invfail.begin(), invfail.end());
    vector<int>Lv(Ac.size(), -1);
    Lv[0] = 0;
    Q.push(0);
    while (!Q.empty()) {
        int now = Q.front();
        Q.pop();
        for (auto itr = Tr[now].begin();itr != Tr[now].end();itr++) {
            int j = (*itr).second;
            Lv[j] = Lv[now] + 1;
            Q.push(j);
            search.push(j);
        }
    }
    while (!search.empty()) {
        int now = search.front();
        search.pop();
        if (Ac[now]) {
            auto itr2 = lower_bound(invfail.begin(), invfail.end(), make_pair(now + 1, 0));
            for (auto itr = Tr[now].begin();itr != Tr[now].end();itr++) {
                int j = (*itr).second;
                Ac[j] = 1;
                Q.push(j);
            }
            for (auto itr = lower_bound(invfail.begin(), invfail.end(), make_pair(now, 0));itr != itr2;itr++) {
                int j = (*itr).second;
                Ac[j] = 1;
                Q.push(j);
            }
        }
    }
}
bool Aho_Corasick(string S) {
    int now = 0;
    for (int i = 0;i < S.size();i++) {
        while (Tr[now].find(S[i]) == Tr[now].end()) {
            if (now == 0) {
                i++;
                if (i == S.size()) {
                    return 0;
                }
            }
            now = fail[now];
        }
        now = Tr[now][S[i]];
        if (Ac[now]) {
            return 1;
        }
    }
    return 0;
}