#include <iostream>
#include <numeric>
#include <algorithm>
#include <vector>
#include <map>
using ll = long long;
using namespace std;

vector<int> sa_is(const vector<int>& S, int upper) {
    if (S.size() == 0) return {};
    if (S.size() == 1) return { 0 };
    if (S.size() == 2) {
        if (S[0] < S[1]) {
            return { 0, 1 };
        }
        else {
            return { 1, 0 };
        }
    }
    vector<int> sa(S.size());
    vector<bool> ls(S.size());
    for (int i = S.size() - 2; i >= 0; i--) {
        ls[i] = (S[i] == S[i + 1]) ? ls[i + 1] : (S[i] < S[i + 1]);
    }
    vector<int> sum_l(upper + 1), sum_s(upper + 1);
    for (int i = 0; i < S.size(); i++) {
        if (!ls[i]) {
            sum_s[S[i]]++;
        }
        else {
            sum_l[S[i] + 1]++;
        }
    }
    for (int i = 0; i <= upper; i++) {
        sum_s[i] += sum_l[i];
        if (i < upper) sum_l[i + 1] += sum_s[i];
    }

    auto induce = [&](const vector<int>& lms) {
        fill(sa.begin(), sa.end(), -1);
        vector<int> buf(upper + 1);
        copy(sum_s.begin(), sum_s.end(), buf.begin());
        for (auto d : lms) {
            if (d == S.size()) continue;
            sa[buf[S[d]]++] = d;
        }
        copy(sum_l.begin(), sum_l.end(), buf.begin());
        sa[buf[S[S.size() - 1]]++] = S.size() - 1;
        for (int i = 0; i < S.size(); i++) {
            int v = sa[i];
            if (v >= 1 && !ls[v - 1]) {
                sa[buf[S[v - 1]]++] = v - 1;
            }
        }
        copy(sum_l.begin(), sum_l.end(), buf.begin());
        for (int i = S.size() - 1; i >= 0; i--) {
            int v = sa[i];
            if (v >= 1 && ls[v - 1]) {
                sa[--buf[S[v - 1] + 1]] = v - 1;
            }
        }
        };
    vector<int> lms_map(S.size() + 1, -1);
    int m = 0;
    for (int i = 1; i < S.size(); i++) {
        if (!ls[i - 1] && ls[i]) {
            lms_map[i] = m++;
        }
    }
    vector<int> lms;
    lms.reserve(m);
    for (int i = 1; i < S.size(); i++) {
        if (!ls[i - 1] && ls[i]) {
            lms.push_back(i);
        }
    }

    induce(lms);

    if (m) {
        vector<int> sorted_lms;
        sorted_lms.reserve(m);
        for (int v : sa) {
            if (lms_map[v] != -1) sorted_lms.push_back(v);
        }
        vector<int> rec_s(m);
        int rec_upper = 0;
        rec_s[lms_map[sorted_lms[0]]] = 0;
        for (int i = 1; i < m; i++) {
            int l = sorted_lms[i - 1], r = sorted_lms[i];
            int end_l = (lms_map[l] + 1 < m) ? lms[lms_map[l] + 1] : S.size();
            int end_r = (lms_map[r] + 1 < m) ? lms[lms_map[r] + 1] : S.size();
            bool same = true;
            if (end_l - l != end_r - r) {
                same = false;
            }
            else {
                while (l < end_l) {
                    if (S[l] != S[r]) {
                        break;
                    }
                    l++;
                    r++;
                }
                if (l == S.size() || S[l] != S[r]) same = false;
            }
            if (!same) rec_upper++;
            rec_s[lms_map[sorted_lms[i]]] = rec_upper;
        }
        auto rec_sa = sa_is(rec_s, rec_upper);
        for (int i = 0; i < m; i++) {
            sorted_lms[i] = lms[rec_sa[i]];
        }
        induce(sorted_lms);
    }
    return sa;
}


template <class T> vector<int> suffix_array(const vector<T>& S) {
    vector<int> idx(S.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int l, int r) { return S[l] < S[r]; });
    vector<int> S2(S.size());
    int now = 0;
    for (int i = 0; i < S.size(); i++) {
        if (i && S[idx[i - 1]] != S[idx[i]]) now++;
        S2[idx[i]] = now;
    }
    return sa_is(S2, now);
}

vector<int> suffix_array(const string& S) {
    vector<int> S2(S.size());
    for (int i = 0; i < S.size(); i++) {
        S2[i] = S[i];
    }
    /*
    map<char, int>TBL;
    for (int i = 0; i < S.size(); i++) {
        TBL[S[i]] = 0;
    }
    int cnt = 0;
    for (auto itr = TBL.begin();itr != TBL.end();itr++) {
        (*itr).second = cnt++;
    }
    for (int i = 0; i < S.size(); i++) {
        S2[i] = TBL[S[i]];
    }
    */
    return sa_is(S2, 256);//•K—v‚É‰ž‚¶‚Äcnt‚Ü‚½‚Í128
}

template <class T>
vector<int> lcp_array(vector<T>& S, vector<int>& SA) {
    vector<int> rnk(S.size());
    for (int i = 0; i < S.size(); i++) {
        rnk[SA[i]] = i;
    }
    vector<int> lcp(S.size() - 1);
    int h = 0;
    for (int i = 0; i < S.size(); i++) {
        if (h > 0) h--;
        if (rnk[i] == 0) continue;
        int j = SA[rnk[i] - 1];
        for (; j + h < S.size() && i + h < S.size(); h++) {
            if (S[j + h] != S[i + h]) break;
        }
        lcp[rnk[i] - 1] = h;
    }
    return lcp;
}

vector<int> lcp_array(string& S, vector<int>& SA) {
    vector<int> S2(S.size());
    for (int i = 0; i < S.size(); i++) {
        S2[i] = S[i];
    }
    /*
    map<char, int>TBL;
    for (int i = 0; i < S.size(); i++) {
        TBL[S[i]] = 0;
    }
    int cnt = 0;
    for (auto itr = TBL.begin();itr != TBL.end();itr++) {
        (*itr).second = cnt++;
    }
    for (int i = 0; i < S.size(); i++) {
        S2[i] = TBL[S[i]];
    }
    */
    return lcp_array(S2, SA);
}

//Using Sample : ACL Practice Contest - I
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    cin >> S;
    auto X = suffix_array(S);
    auto Y = lcp_array(S, X);
    ll ans = (ll)S.size() * (ll)S.size() + (ll)S.size();
    ans >>= 1;
    for (int i = 0;i < Y.size();i++) {
        ans -= (ll)Y[i];
    }
    cout << ans;
    return 0;
}

