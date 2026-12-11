#include <vector>
using namespace std;

template <class S, S(*op)(S, S), S(*e)(), class F, S(*mpp)(F, S), F(*cmp)(F, F), F(*ef)()> class LazySegTree {
public:
    int layer;
    int segL;
    vector<S>segT;
    vector<F>lazy;

    LazySegTree(int N) {
        layer = 0;
        while (N > (1 << layer)) {
            layer++;
        }
        segL = 1 << layer;
        lazy = vector<F>(2 * segL, ef());
        segT = vector<S>(2 * segL, e());
    }

    LazySegTree(vector<S>V) {
        layer = 0;
        while (V.size() > (1 << layer)) {
            layer++;
        }
        segL = 1 << layer;
        lazy = vector<F>(2 * segL, ef());
        segT.resize(segL);
        segT.reserve(2 * segL);
        segT.insert(segT.end(), V.begin(), V.end());
        while (segT.size() < 2 * segL) {
            segT.push_back(e());
        }
        for (int i = segL - 1;i;i--) {
            segT[i] = op(segT[2 * i], segT[2 * i + 1]);
        }
    }

    void push(int id) {
        lazy[id * 2] = cmp(lazy[id * 2], lazy[id]);
        lazy[id * 2 + 1] = cmp(lazy[id * 2 + 1], lazy[id]);
        segT[id * 2] = mpp(lazy[id], segT[id * 2]);
        segT[id * 2 + 1] = mpp(lazy[id], segT[id * 2 + 1]);
        lazy[id] = ef();
        return;

    }

    void opr0(int L, int R, int id, int iL, int iR, F f) {
        if (R <= iL || iR <= L) {
            return;
        }
        if (L <= iL && iR <= R) {
            segT[id] = mpp(f, segT[id]);
            lazy[id] = cmp(lazy[id], f);
            return;
        }
        push(id);
        opr0(L, R, id * 2, iL, (iL + iR) / 2, f);
        opr0(L, R, id * 2 + 1, (iL + iR) / 2, iR, f);
        segT[id] = op(segT[id * 2], segT[id * 2 + 1]);
        return;
    }

    void opr(int L, int R, F f) {
        opr0(L, R, 1, 0, segL, f);
        return;
    }

    S get0(int L, int R, int id, int iL, int iR) {
        if (R <= iL || iR <= L) {
            return e();
        }
        if (L <= iL && iR <= R) {
            return segT[id];
        }
        push(id);
        return op(get0(L, R, id * 2, iL, (iL + iR) / 2), get0(L, R, id * 2 + 1, (iL + iR) / 2, iR));
    }

    S get(int L, int R) {
        return get0(L, R, 1, 0, segL);
    }

    template <class G> int max_right(int L, G g) {
        if (g(get(L, segL))) {
            return segL;
        }
        S sm = e();
        L += segL;
        L = L / (L & (-L));
        while (g(op(sm, segT[L]))) {
            sm = op(sm, segT[L++]);
            L = L / (L & (-L));
        }
        while (L < segL) {
            push(L);
            L = 2 * L;
            if (g(op(sm, segT[L]))) {
                sm = op(sm, segT[L++]);
            }
        }
        return L - segL;
    }

    template <class G> int min_left(int R, G g) {
        if (g(get(0, R))) {
            return 0;
        }
        S sm = e();
        R += segL;
        R = max((R - 1) / (R & (-R)), 1);
        while (g(op(segT[R], sm))) {
            sm = op(segT[R], sm);
            R = max((R - 1) / (R & (-R)), 1);
        }
        while (R < segL) {
            push(R);
            R = 2 * R + 1;
            if (g(op(segT[R], sm))) {
                sm = op(segT[R--], sm);
            }
        }
        return R + 1 - segL;
    }
};