#include <iostream>
#include <vector>
using namespace std;

template <class S, S(*op)(S, S), S(*e)()> class PersistentSegTree {
public:
    struct Node {
        S value;
        int lef;
        int rig;
    };
    int segL;
    vector<Node> data;
    vector<int> roots;
    PersistentSegTree(int N) {
        segL = 1;
        while (N > segL) {
            segL *= 2;
        }
        roots.push_back(gene0(0, segL, vector<S>(segL, e())));
    }
    PersistentSegTree(vector<S> V) {
        segL = 1;
        while (V.size() > segL) {
            segL *= 2;
        }
        roots.push_back(gene0(0, segL, V));
    }
    int my_new(S X) {
        data.push_back({ X, -1, -1 });
        return data.size() - 1;
    }
    int merge(int L, int R) {
        data.push_back({ op(data[L].value, data[R].value), L, R });
        return data.size() - 1;
    }
    int gene0(int L, int R, vector<S>& V) {
        if (L + 1 == R) {
            return my_new(L < V.size() ? V[L] : e());
        }
        return merge(gene0(L, (L + R) / 2, V), gene0((L + R) / 2, R, V));
    }
    int update0(int idx, S X, int p, int L, int R) {
        if (L + 1 == R) {
            return my_new(X);
        }
        if (idx < (L + R) / 2) {
            return merge(update0(idx, X, data[p].lef, L, (L + R) / 2), data[p].rig);
        }
        return merge(data[p].lef, update0(idx, X, data[p].rig, (L + R) / 2, R));
    }
    void update(int gen, int idx, S X) {
        roots.push_back(update0(idx, X, roots[gen], 0, segL));
    }
    void update_latest(int idx, S X) {
        update(roots.size() - 1, idx, X);
    }
    S get0(int L, int R, int p, int iL, int iR) {
        if (p == -1 || iR <= L || R <= iL) {
            return e();
        }
        if (L <= iL && iR <= R) {
            return data[p].value;
        }
        return op(get0(L, R, data[p].lef, iL, (iL + iR) / 2), get0(L, R, data[p].rig, (iL + iR) / 2, iR));
    }
    S get(int gen, int L, int R) {
        return get0(L, R, roots[gen], 0, segL);
    }
    S get_latest(int L, int R) {
        return get(roots.size() - 1, L, R);
    }
    template <class F> S max_right_up(int L, int& R, int p, int iL, int iR, F f) {
        if (p == -1 || iR <= L) {
            return e();
        }
        if (L <= iL) {
            return data[p].value;
        }
        S sumL = max_right_up(L, R, data[p].lef, iL, (iL + iR) / 2, f);
        if (f(sumL)) {
            R = max(R, (iL + iR) / 2);
            return op(sumL, max_right_up(L, R, data[p].rig, (iL + iR) / 2, iR, f));
        }
        return sumL;
    }
    template <class F> int max_right_down(S cur, int& R, int p, int iL, int iR, F f) {
        if (iL != R) {
            if (R < (iL + iR) / 2) {
                return max_right_down(cur, R, data[p].lef, iL, (iL + iR) / 2, f);
            }
            else {
                return max_right_down(cur, R, data[p].rig, (iL + iR) / 2, iR, f);
            }
        }
        if (data[p].lef == -1) {
            return R;
        }
        S sumL = op(cur, data[data[p].lef].value);
        if (f(sumL)) {
            R = (iL + iR) / 2;
            return max_right_down(sumL, R, data[p].rig, (iL + iR) / 2, iR, f);
        }
        return max_right_down(cur, R, data[p].lef, iL, (iL + iR) / 2, f);
    }
    template <class F> int max_right(int gen, int L, F f) {
        int R = L;
        if (f(max_right_up(L, R, roots[gen], 0, segL, f))) {
            return segL;
        }
        return max_right_down(get(gen, L, R), R, roots[gen], 0, segL, f);
    }
    template <class F> int max_right_latest(int gen, int L, F f) {
        return max_right(roots.size() - 1, L, f);
    }
    template <class F> S min_left_up(int& L, int R, int p, int iL, int iR, F f) {
        if (p == -1 || R <= iL) {
            return e();
        }
        if (iR <= R) {
            return data[p].value;
        }
        S sumR = min_left_up(L, R, data[p].rig, (iL + iR) / 2, iR, f);
        if (f(sumR)) {
            L = min(L, (iL + iR) / 2);
            return op(sumR, min_left_up(L, R, data[p].lef, iL, (iL + iR) / 2, f));
        }
        return sumR;
    }
    template <class F> int min_left_down(S cur, int& L, int p, int iL, int iR, F f) {
        if (iR != L) {
            if (L <= (iL + iR) / 2) {
                return min_left_down(cur, L, data[p].lef, iL, (iL + iR) / 2, f);
            }
            else {
                return min_left_down(cur, L, data[p].rig, (iL + iR) / 2, iR, f);
            }
        }
        if (data[p].rig == -1) {
            return L;
        }
        S sumR = op(cur, data[data[p].rig].value);
        if (f(sumR)) {
            L = (iL + iR) / 2;
            return min_left_down(sumR, L, data[p].lef, iL, (iL + iR) / 2, f);
        }
        return min_left_down(cur, L, data[p].rig, (iL + iR) / 2, iR, f);
    }
    template <class F> int min_left(int gen, int R, F f) {
        int L = R;
        if (f(min_left_up(L, R, roots[gen], 0, segL, f))) {
            return 0;
        }
        return min_left_down(get(gen, L, R), L, roots[gen], 0, segL, f);
    }
    template <class F> int min_left_latest(int R, F f) {
        return min_left(roots.size() - 1, R, f);
    }
};