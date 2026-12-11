#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>
using namespace std;

vector<double> GJ_Elim(int N, vector<vector<double>>A, vector<double>B) { // A・X = B
	double eps = 1e-10;
	vector<double>X(N);
	vector<int>trance(N); // i行目がtrance[i]番目の未知変数を管理
	iota(trance.begin(), trance.end(), 0);
	for (int k = 0;k < N;k++) {
		for (int j = k;j <= N;j++) {
			if (j == N) {
				return vector<double>(0);
			}
			if (abs(A[k][j]) > eps) {
				if (j != k) { //0除算回避のため、行列の一部入れ替えが必要な場合
					swap(trance[j], trance[k]);
					for (int i = 0;i < N;i++) {
						swap(A[i][j], A[i][k]);
					}
				}
				break;
			}
		}
		double piv = A[k][k];
		for (int j = k;j < N;j++) {
			A[k][j] /= piv;
		}
		B[k] /= piv;
		for (int i = 0;i < N;i++) {
			if (i == k)continue;
			double rate = A[i][k];
			for (int j = k;j < N;j++) {
				A[i][j] -= A[k][j] * rate;
			}
			B[i] -= B[k] * rate;
		}
	}
	for (int i = 0;i < N;i++) {
		X[trance[i]] = B[i];
	}
	return X;
}

int main() {
	vector<vector<double>>A = {
		{4,1,1},
		{2,0,2},
		{1,2,6},
	};
	vector<double>B = { 8,2,-2 };
	auto X = GJ_Elim(3, A, B);
	for (int i = 0;i < 3;i++) {
		cout << X[i] << "\n";
	}
}