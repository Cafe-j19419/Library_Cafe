#include <iostream>
#include <vector>
pair<int, int> ope(pair<int, int>X, pair<int, int>Y) {
    return X;
}
pair<int, int> ide() {
    return make_pair(-1,1);
}

class undoAble_UnionFind {
public:
    PersistentSegTree<pair<int, int>, ope, ide> SGT;
    undoAble_UnionFind (int N) {
        SGT = PersistentSegTree<pair<int, int>, ope, ide>(vector< pair<int, int>>(N, ide()));
    }
    int find(int x) {
        if (SGT.get_latest(x, x+1).first == -1) {
            return x;
        }
        else {
            return find(SGT.get_latest(x, x + 1).first);
        }
    }
    void unite(int x, int y) {
        int a = find(x);
        int b = find(y);
        if (a != b) {
            int as = SGT.get_latest(a, a + 1).second;
            int bs = SGT.get_latest(a, a + 1).second;
            if (as < bs) {
                SGT.update_latest(b, { -1, as + bs });
                SGT.update_latest(a, { b, as + bs });
            }
            else {
                SGT.update_latest(a, { -1, as + bs });
                SGT.update_latest(b, { a, as + bs });
            }
        }
    }
    void undo() {
        if (SGT.roots.size() > 1) {
            SGT.roots.pop_back();
            SGT.roots.pop_back();
        }
    }
};
