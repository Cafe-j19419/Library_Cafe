//K + 1：漸化式の階数
//N：求めるべき項a_N
//A[]：初項k項(a_0,...,a_k-1)
//C[]：漸化式の係数(a_k = c_k-1*a_0+...+c_0*a_k-1)
int BostanMori(int K, ll N, vector<ll>A, vector<ll>C) {
	int divCnt = 1;
	while ((K + K + 1) > (1 << divCnt))divCnt++;
	vector<ll>bot(K + 1);
	bot[0] = 1;
	for (int i = 0;i < K;i++) {
		if (C[i]) {
			bot[i + 1] = modP - C[i];
		}
		else {
			bot[i + 1] = 0;
		}
	}
	vector<ll>top = convolution(A, bot);
	bot.resize(1 << divCnt);
	top.resize(K);
	top.resize(1 << divCnt);
	while (N) {
		vector<ll>botNeg = bot;
		for (int i = 1;i <= K;i += 2) {
			botNeg[i] = bot[i] ? modP - bot[i] : 0;
		}
		NTT(botNeg, divCnt, 1);
		NTT(bot, divCnt, 1);
		NTT(top, divCnt, 1);
		for (int i = 0;i < (1 << divCnt);i++) {
			top[i] = rem(top[i] * botNeg[i]);
		}
		for (int i = 0;i < (1 << divCnt);i++) {
			bot[i] = rem(bot[i] * botNeg[i]);
		}
		NTT(bot, divCnt, 0);
		NTT(top, divCnt, 0);
		for (int i = 1;i <= K;i++) {
			bot[i] = bot[i * 2];
			bot[i * 2] = 0;
		}
		top[0] = top[N & 1];
		top[1] = 0;
		for (int i = 1;i < K;i++) {
			top[i] = top[(i * 2) + (N & 1)];
			top[i * 2] = 0;
			top[i * 2 + 1] = 0;
		}
		N >>= 1;
	}
	return rem(top[0] * modpow(bot[0], modP - 2, modP));
}