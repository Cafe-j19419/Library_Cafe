#include<iostream>
using namespace std;

#define MAX_V 1010000
int Parent[MAX_V];
int connect_time[MAX_V];
int partSize[MAX_V];
int gen;

void init() {
    gen = 0;
    for (int i = 0;i < MAX_V;i++) {
        Parent[i] = -1;
        connect_time[i] = 1e9;
        partSize[i] = 1;
    }
}

int find(int x, int t) {
    if (Parent[x] == -1 || connect_time[x] > t) {
        return x;
    }
    else {
        return find(Parent[x], t);
    }
}

void unite(int x, int y) {
    int a = find(x, gen);
    int b = find(y, gen);
    if (a != b) {
        if (partSize[a] < partSize[b]) {
            partSize[b] += partSize[a];
            Parent[a] = b;
            connect_time[a] = gen;
        }
        else {
            partSize[a] += partSize[b];
            Parent[b] = a;
            connect_time[b] = gen;
        }
    }
    gen++;
}
