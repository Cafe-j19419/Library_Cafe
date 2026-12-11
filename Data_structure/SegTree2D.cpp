#include <iostream>
#include <vector>
using namespace std;

template <class S, S(*op)(S, S), S(*e)()> class SegTree2D {
public:
    int segLenX;
    int segLenY;
    vector<vector<S>>segT;
    SegTree2D(int X, int Y) {
        segLenX = segLenY = 1;
        while (segLenX < X) {
            segLenX *= 2;
        }
        while (segLenY < Y) {
            segLenY *= 2;
        }
        segT = vector<vector<S>>(segLenX * 2, vector<S>(segLenY * 2, e()));
    }
    void update(int X, int Y, S V) {
        segT[X + segLenX][Y + segLenY] = V;
        int i = X + segLenX;
        while (i >= 1) {
            int j = Y + segLenY;
            if (i != X + segLenX) {
                segT[i][j] = op(segT[i * 2][j], segT[i * 2 + 1][j]);
            }
            while (j > 1) {
                j /= 2;
                segT[i][j] = op(segT[i][j * 2], segT[i][j * 2 + 1]);
            }
            i /= 2;
        }
    }
    vector<int>inter(int L, int R, int segLen) {
        vector<int>res;
        while (L != R) {
            int len = L + segLen;
            len = (len & (-len));
            while (L + len > R) {
                len /= 2;
            }
            res.push_back((L + segLen) / len);
            L += len;
        }
        return res;
    }
    S getS(int XL, int XR, int YL, int YR) {
        vector<int>interX = inter(XL, XR, segLenX);
        vector<int>interY = inter(YL, YR, segLenY);
        S res = e();
        for (int i = 0;i < interX.size();i++) {
            for (int j = 0;j < interY.size();j++) {
                res = op(res, segT[interX[i]][interY[j]]);
            }
        }
        return res;
    }
};