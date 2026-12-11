#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using ll = long long;
using namespace std;

vector<pair<ll, ll>> convex_hull(int N, vector<pair<ll, ll>>P) {
    sort(P.begin(), P.end());
    stack<pair<ll, ll>>top, bot;
    top.push(P[0]);
    top.push(P[1]);
    for (int i = 2;i < N;i++) {
        while (1) {
            pair<ll, ll> top0 = top.top();
            top.pop();
            if ((top0.first - top.top().first) * (P[i].second - top0.second) < (top0.second - top.top().second) * (P[i].first - top0.first)) {
                top.push(top0);
                top.push(P[i]);
                break;
            }
            else if (top.size() == 1) {
                top.push(P[i]);
                break;
            }
        }
    }
    bot.push(P[0]);
    bot.push(P[1]);
    for (int i = 2;i < N;i++) {
        while (1) {
            pair<ll, ll> top0 = bot.top();
            bot.pop();
            if ((top0.first - bot.top().first) * (P[i].second - top0.second) > (top0.second - bot.top().second) * (P[i].first - top0.first)) {
                bot.push(top0);
                bot.push(P[i]);
                break;
            }
            else if (bot.size() == 1) {
                bot.push(P[i]);
                break;
            }
        }
    }
    while (bot.top() == top.top()) {
        bot.pop();
    }
    vector<pair<ll, ll>>R;
    while (!top.empty()) {
        R.push_back(top.top());
        top.pop();
    }
    reverse(R.begin(), R.end());
    while (!bot.empty()) {
        R.push_back(bot.top());
        bot.pop();
    }
    R.pop_back();
    return R;
}