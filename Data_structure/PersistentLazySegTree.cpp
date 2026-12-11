#include <iostream>
#include <vector>
using namespace std;

template <class S, S(*op)(S, S), S(*e)(), class F, S(*mpp)(F, S), F(*cmp)(F, F), F(*ef)()> class  PersistentLazySegTree {
public:
    struct Node {
        S value;
        F lazy;
        int lef;
        int rig;
    };
    int segL;
    vector<Node> data;
    vector<int> roots;
    PersistentLazySegTree(int N) {
        segL = 1;
        while (N > segL) {
            segL *= 2;
        }
        roots.push_back(gene0(0, segL, vector<S>(segL, e())));
    }
    PersistentLazySegTree(vector<S> V) {
        segL = 1;
        while (V.size() > segL) {
            segL *= 2;
        }
        roots.push_back(gene0(0, segL, V));
    }
    int my_new(S X, F Y, int L, int R) {
        data.push_back({ X, Y, L, R });
        return data.size() - 1;
    }
    int merge(int L, int R) {
        data.push_back({ op(data[L].value, data[R].value), ef(), L, R });
        return data.size() - 1;
    }
    int gene0(int L, int R, vector<S>& V) {
        if (L + 1 == R) {
            return my_new(L < V.size() ? V[L] : e(), ef(), -1, -1);
        }
        return merge(gene0(L, (L + R) / 2, V), gene0((L + R) / 2, R, V));
    }
    void push(int p) {
        if (data[p].lazy != ef()) {
            data[p].lef = my_new(mpp(data[p].lazy, data[data[p].lef].value), cmp(data[data[p].lef].lazy, data[p].lazy), data[data[p].lef].lef, data[data[p].lef].rig);
            data[p].rig = my_new(mpp(data[p].lazy, data[data[p].rig].value), cmp(data[data[p].rig].lazy, data[p].lazy), data[data[p].rig].lef, data[data[p].rig].rig);
            data[p].lazy = ef();
        }
    }
    int opr0(int L, int R, int p, int iL, int iR, F f) {
        if (p == -1 || R <= iL || iR <= L) {
            return p;
        }
        if (L <= iL && iR <= R) {
            return my_new(mpp(f, data[p].value), cmp(data[p].lazy, f), data[p].lef, data[p].rig);
        }
        push(p);
        return merge(opr0(L, R, data[p].lef, iL, (iL + iR) / 2, f), opr0(L, R, data[p].rig, (iL + iR) / 2, iR, f));
    }
    void opr(int gen, int L, int R, F f) {
        roots.push_back(opr0(L, R, roots[gen], 0, segL, f));
    }
    void opr_latest(int L, int R, F f) {
        opr(roots.size() - 1, L, R, f);
    }
    S get0(int L, int R, int p, int iL, int iR) {
        if (p == -1 || iR <= L || R <= iL) {
            return e();
        }
        if (L <= iL && iR <= R) {
            return data[p].value;
        }
        push(p);
        return op(get0(L, R, data[p].lef, iL, (iL + iR) / 2), get0(L, R, data[p].rig, (iL + iR) / 2, iR));
    }
    S get(int gen, int L, int R) {
        return get0(L, R, roots[gen], 0, segL);
    }
    S get_latest(int L, int R) {
        return get(roots.size() - 1, L, R);
    }
    template <class G> S max_right_up(int L, int& R, int p, int iL, int iR, G g) {
        if (p == -1 || iR <= L) {
            return e();
        }
        if (L <= iL) {
            return data[p].value;
        }
        push(p);
        S sumL = max_right_up(L, R, data[p].lef, iL, (iL + iR) / 2, g);
        if (g(sumL)) {
            R = max(R, (iL + iR) / 2);
            return op(sumL, max_right_up(L, R, data[p].rig, (iL + iR) / 2, iR, g));
        }
        return sumL;
    }
    template <class G> int max_right_down(S cur, int& R, int p, int iL, int iR, G g) {
        if (data[p].lef == -1) {
            return R;
        }
        push(p);
        if (iL != R) {
            if (R < (iL + iR) / 2) {
                return max_right_down(cur, R, data[p].lef, iL, (iL + iR) / 2, g);
            }
            else {
                return max_right_down(cur, R, data[p].rig, (iL + iR) / 2, iR, g);
            }
        }
        S sumL = op(cur, data[data[p].lef].value);
        if (g(sumL)) {
            R = (iL + iR) / 2;
            return max_right_down(sumL, R, data[p].rig, (iL + iR) / 2, iR, g);
        }
        return max_right_down(cur, R, data[p].lef, iL, (iL + iR) / 2, g);
    }
    template <class G> int max_right(int gen, int L, G g) {
        int R = L;
        if (g(max_right_up(L, R, roots[gen], 0, segL, g))) {
            return segL;
        }
        return max_right_down(get(gen, L, R), R, roots[gen], 0, segL, g);
    }
    template <class G> int max_right_latest(int gen, int L, G g) {
        return max_right(roots.size() - 1, L, g);
    }
    template <class G> S min_left_up(int& L, int R, int p, int iL, int iR, G g) {
        if (p == -1 || R <= iL) {
            return e();
        }
        if (iR <= R) {
            return data[p].value;
        }
        push(p);
        S sumR = min_left_up(L, R, data[p].rig, (iL + iR) / 2, iR, g);
        if (g(sumR)) {
            L = min(L, (iL + iR) / 2);
            return op(sumR, min_left_up(L, R, data[p].lef, iL, (iL + iR) / 2, g));
        }
        return sumR;
    }
    template <class G> int min_left_down(S cur, int& L, int p, int iL, int iR, G g) {
        if (data[p].rig == -1) {
            return L;
        }
        push(p);
        if (iR != L) {
            if (L <= (iL + iR) / 2) {
                return min_left_down(cur, L, data[p].lef, iL, (iL + iR) / 2, g);
            }
            else {
                return min_left_down(cur, L, data[p].rig, (iL + iR) / 2, iR, g);
            }
        }
        S sumR = op(cur, data[data[p].rig].value);
        if (g(sumR)) {
            L = (iL + iR) / 2;
            return min_left_down(sumR, L, data[p].lef, iL, (iL + iR) / 2, g);
        }
        return min_left_down(cur, L, data[p].rig, (iL + iR) / 2, iR, g);
    }
    template <class G> int min_left(int gen, int R, G g) {
        int L = R;
        if (g(min_left_up(L, R, roots[gen], 0, segL, g))) {
            return 0;
        }
        return min_left_down(get(gen, L, R), L, roots[gen], 0, segL, g);
    }
    template <class G> int min_left_latest(int R, G g) {
        return min_left(roots.size() - 1, R, g);
    }
};