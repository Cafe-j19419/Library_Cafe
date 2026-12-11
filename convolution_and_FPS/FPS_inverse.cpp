//A[0]+A[1]x+...A[A.size()-1]x^(A.size()-1)ÇÃèÊñ@ãtå≥(mod x^limit)
vector<ll> inverse(vector<ll> A, int limit) {
	vector<ll>res(1, modpow(A[0], modP - 2, modP));
	vector<ll>AA(1, A[0]);
	int ap = 1;
	AA.reserve(A.size());
	while (res.size() < limit) {
		vector<ll>nxt = res;
		for (int i = 0; i < nxt.size(); i++) {
			nxt[i] = rem(nxt[i] << 1);
		}
		nxt.resize(nxt.size() << 1);
		res = convolution(res, res);
		while (ap < min(nxt.size(), A.size())) {
			AA.push_back(A[ap++]);
		}
		res = convolution(AA, res);
		for (int i = 0; i < nxt.size(); i++) {
			res[i] = rem(nxt[i] - res[i] + modP);
		}
		res.resize(nxt.size());
	}
	return res;
}