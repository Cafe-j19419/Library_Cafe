#include <iostream>
#include <unordered_map>
#include <vector>
using ll = long long;
using namespace std;
template <class S, S(*op)(S, S), S(*e)()> class SegTree2D_comp {
public:
    ll segLenX, segLenY;
    unordered_map<ll, S>segT;
    SegTree2D_comp(ll X, ll Y) {
        segLenX = segLenY = 1;
        while (segLenX < X) {
            segLenX *= 2;
        }
        while (segLenY < Y) {
            segLenY *= 2;
        }
    }
    S q(ll X, ll Y) {
        if (segT.find(X * 2 * segLenY + Y) == segT.end()) {
            return e();
        }
        return segT[X * 2 * segLenY + Y];
    }
    void update(ll X, ll Y, S V) {
        segT[(X + segLenX) * 2 * segLenY + Y + segLenY] = V;
        ll i = X + segLenX;
        while (i >= 1) {
            ll j = Y + segLenY;
            if (i != X + segLenX) {
                segT[i * 2 * segLenY + j] = op(q(i * 2, j), q(i * 2 + 1, j));
            }
            while (j > 1) {
                j /= 2;
                segT[i * 2 * segLenY + j] = op(q(i, j * 2),q(i, j * 2 + 1));
            }
            i /= 2;
        }
    }
    vector<ll>inter(ll L, ll R, ll segLen) {
        vector<ll>res;
        while (L != R) {
            ll len = L + segLen;
            len = (len & (-len));
            while (L + len > R) {
                len /= 2;
            }
            res.push_back((L + segLen) / len);
            L += len;
        }
        return res;
    }
    S getS(ll XL, ll XR, ll YL, ll YR) {
        vector<ll>interX = inter(XL, XR, segLenX);
        vector<ll>interY = inter(YL, YR, segLenY);
        S res = e();
        for (ll i = 0;i < interX.size();i++) {
            for (ll j = 0;j < interY.size();j++) {
                res = op(res, q(interX[i], interY[j]));
            }
        }
        return res;
    }
};