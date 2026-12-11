#define MAX_V 1010000
int Parent[MAX_V];
int partSize[MAX_V];

void init() {
    for (int i = 0;i < MAX_V;i++) {
        Parent[i] = -1;
        partSize[i] = 1;
    }
}

int find(int x) {
    if (Parent[x] == -1) {
        return x;
    }
    else {
        Parent[x] = find(Parent[x]);
        return Parent[x];
    }
}

void unite(int x, int y) {
    int a = find(x);
    int b = find(y);
    if (a != b) {
        if (partSize[a] < partSize[b]) {
            partSize[b] += partSize[a];
            Parent[a] = b;
        }
        else {
            partSize[a] += partSize[b];
            Parent[b] = a;
        }
    }
}
