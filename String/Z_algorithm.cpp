#include <iostream>
#include <vector>
using namespace std;

template <class T> vector<int> z_algorithm(const vector<T>& S) {
    if (S.size() == 0) return {};
    vector<int> z(S.size());
    z[0] = 0;
    for (int i = 1, j = 0; i < S.size(); i++) {
        int& k = z[i];
        k = (j + z[j] <= i) ? 0 : min(j + z[j] - i, z[i - j]);
        while (i + k < S.size() && S[k] == S[i + k]) k++;
        if (j + z[j] < i + z[i]) j = i;
    }
    z[0] = S.size();
    return z;
}

vector<int> z_algorithm(const string& S) {
    vector<int> S2(S.size());
    for (int i = 0; i < S.size(); i++) {
        S2[i] = S[i];
    }
    return z_algorithm(S2);
}