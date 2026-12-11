#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class undoAbleConvexHullTrick {
public:
    struct lines {
        ll A, B, LX, RX, p;
        bool f;
    };
    struct linesList {
        lines L;
        ll nx;
    };
    struct cmp {
        bool operator()(const lines& L, const lines& R) const {
            if (L.f || R.f) {
                return L.LX < R.LX;
            }
            return L.A > R.A;
        }
    };
    ll div_floor(ll a, ll b) {
        return a / b - (a % b < 0);
    }
    ll div_ceil(ll a, ll b) {
        if (b < 0) {
            return div_floor(-a - b - 1, -b);
        }
        return div_floor(a + b - 1, b);
    }
    set < lines, cmp > bTree;
    vector<linesList>pool;
    vector<lines>history;
    undoAbleConvexHullTrick() {
        lines tmpL = { 1e9, 1e18, -2e9, 0, -1, 0 };
        bTree.insert(tmpL);
        history.push_back(tmpL);
        lines tmpR = { -1e9, 1e18, 0, 2e9, -1, 0 };
        bTree.insert(tmpR);
        history.push_back(tmpR);
    }
    ll store(linesList X) {
        pool.push_back(X);
        return (ll)pool.size() - 1;
    }
    void insert(ll inA, ll inB) {
        lines cur = { inA, inB, 0, 0, -1, 0 };
        auto itr = bTree.lower_bound(cur);
        if ((*itr).A == inA) {
            if ((*itr).B <= inB) {
                history.push_back(lines{ inA, inB, 1, -1, -1, 0 });
                return;
            }
        }
        else {
            ll hitX_ceil = div_ceil(inB - (*itr).B, ((*itr).A - inA));
            if (hitX_ceil <= (*itr).LX) {
                history.push_back(lines{ inA, inB, 1, -1, -1, 0 });
                return;
            }
        }
        ll pL = pool.size();
        auto upd1 = [&]() {
            pool.push_back(linesList{ (*itr), -1 });
            bTree.erase(itr);
            };
        while (1) {
            itr = bTree.lower_bound(cur);
            itr--;
            ll hitX_ceil = div_ceil(inB - (*itr).B, ((*itr).A - inA));
            if (hitX_ceil <= (*itr).LX) {
                upd1();
                continue;
            }
            lines upd = (*itr);
            upd.RX = cur.LX = hitX_ceil;
            bTree.erase(itr);
            bTree.insert(upd);
            break;
        }
        while (1) {
            itr = bTree.lower_bound(cur);
            ll hitX_ceil = div_ceil(inB - (*itr).B, ((*itr).A - inA));
            if ((*itr).A == inA || (*itr).RX <= hitX_ceil) {
                upd1();
                continue;
            }
            lines upd = (*itr);
            upd.LX = cur.RX = hitX_ceil;
            bTree.erase(itr);
            bTree.insert(upd);
            break;
        }
        for (ll i = pL;i < (ll)pool.size() - 1;i++) {
            pool[i].nx = i + 1;
        }
        cur.p = (pL == (ll)pool.size() ? -1 : pL);
        bTree.insert(cur);
        history.push_back(cur);
    }
    void undo() {
        if (history.size() == 2) {
            return;
        }
        if (history.back().RX < history.back().LX) {
            history.pop_back();
            return;
        }
        bTree.erase(history.back());
        auto itr1 = bTree.lower_bound(history.back());
        auto itr2 = itr1;
        itr1--;
        ll endL = div_ceil((*itr2).B - (*itr1).B, (*itr1).A - (*itr2).A);
        ll endR = endL;
        lines replaL = (*itr1);
        lines replaR = (*itr2);
        ll pt = history.back().p;
        while (pt != -1) {
            endL = min(endL, pool[pt].L.LX);
            endR = max(endR, pool[pt].L.RX);
            lines cur = pool[pt].L;
            bTree.insert(cur);
            pt = pool[pt].nx;
        }
        if (history.back().p >= 0) {
            pool.resize(history.back().p);
        }
        bTree.erase(replaL);
        bTree.erase(replaR);
        replaL.RX = endL;
        replaR.LX = endR;
        bTree.insert(replaL);
        bTree.insert(replaR);
        history.pop_back();
    }
    ll query(ll X) {
        auto itr = bTree.lower_bound(lines{ 0, 0, X, X, -1, 1 });
        if ((*itr).LX == X) {
            return (*itr).A * X + (*itr).B;
        }
        itr--;
        return (*itr).A * X + (*itr).B;
    }
};
