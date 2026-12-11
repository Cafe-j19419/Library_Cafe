#include <iostream>
#include <vector>
using namespace std;

template <class S, S(*op)(S, S), S(*e)()> class SegTree {
public:
    int layer;
    int segL;
    vector<S>segT;

    SegTree(int N) {
        layer = 0;
        while (N > (1 << layer)) {
            layer++;
        }
        segL = 1 << layer;
        segT = vector<S>(2 * segL, e());
    }

    SegTree(vector<S>V) {
        layer = 0;
        while (V.size() > (1 << layer)) {
            layer++;
        }
        segL = 1 << layer;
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

    void update(int idx, S X) {
        int i = idx + segL;
        segT[i] = X;
        i /= 2;
        while (i >= 1) {
            segT[i] = op(segT[2 * i], segT[2 * i + 1]);
            i /= 2;
        }
    }

    S get(int L, int R) {
        S VL = e(), VR = e();
        L += segL;
        R += segL;
        while (L < R) {
            if (L & 1) VL = op(VL, segT[L++]);
            if (R & 1) VR = op(segT[--R], VR);
            L >>= 1;
            R >>= 1;
        }
        return op(VL, VR);
    }

    template <class F> int max_right(int L, F f) {
        if (f(get(L, segL))) {
            return segL;
        }
        S sm = e();
        L += segL;
        L = L / (L & (-L));
        while (f(op(sm, segT[L]))) {
            sm = op(sm, segT[L++]);
            L = L / (L & (-L));
        }
        while (L < segL) {
            L = 2 * L;
            if (f(op(sm, segT[L]))) {
                sm = op(sm, segT[L++]);
            }
        }
        return L - segL;
    }

    template <class F> int min_left(int R, F f) {
        if (f(get(0, R))) {
            return 0;
        }
        S sm = e();
        R += segL;
        R = max((R - 1) / (R & (-R)), 1);
        while (f(op(segT[R], sm))) {
            sm = op(segT[R], sm);
            R = max((R - 1) / (R & (-R)), 1);
        }
        while (R < segL) {
            R = 2 * R + 1;
            if (f(op(segT[R], sm))) {
                sm = op(segT[R--], sm);
            }
        }
        return R + 1 - segL;
    }
};

int f1(int X, int Y) {
    return X + Y;
}
int f2() {
    return 0;
}
bool f222(int X) {
    return X < 222;
}
int para;
bool fp(int X) {
    return X < para;
}

// how to use (especially, binary search on segtree)
int main() {
    int N, Q;
    cin >> N >> Q;
    SegTree <int, f1, f2>SGT(N);
    int Z = 10;
    cout << SGT.min_left(1, [](int x) { return x < 256; });
    cout << SGT.min_left(2, f222);
    cout << SGT.min_left(3, [N](int x) { return x < N * N; });
    cout << SGT.min_left(4, [Z, N](int x) { return x < 3 * N + Z; });
    para = 50;
    cout << SGT.min_left(5, fp);
    return 0;
}