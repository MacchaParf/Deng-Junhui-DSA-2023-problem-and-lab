#include <stdio.h>
#define MAXN 4000010  // 4 * m，考虑到线段树数组大小的需要
#define INF 0x7fffffff  // 最大的32位有符号整数，即2^31 - 1

int max(int a, int b) {
    return a > b ? a : b;
}

int tree[MAXN << 2], lazy[MAXN << 2];

void pushUp(int rt) {
    tree[rt] = max(tree[rt << 1], tree[rt << 1 | 1]);
}

void pushDown(int rt) {
    if (lazy[rt]) {
        lazy[rt << 1] = lazy[rt << 1 | 1] = lazy[rt];
        tree[rt << 1] = tree[rt << 1 | 1] = lazy[rt];
        lazy[rt] = 0;
    }
} 

void build(int l, int r, int rt) {
    lazy[rt] = 0;
    if (l == r) {
        tree[rt] = -INF;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, rt << 1);
    build(mid + 1, r, rt << 1 | 1);
    pushUp(rt);
}

void update(int L, int R, int c, int l, int r, int rt) {
    if (L <= l && r <= R) {
        lazy[rt] = tree[rt] = c;
        return;
    }
    pushDown(rt);
    int mid = (l + r) >> 1;
    if (L <= mid) update(L, R, c, l, mid, rt << 1);
    if (R > mid) update(L, R, c, mid + 1, r, rt << 1 | 1);
    pushUp(rt);
}

int query(int p, int l, int r, int rt) {
    if (l == r) return tree[rt];
    pushDown(rt);
    int mid = (l + r) >> 1;
    if (p <= mid) return query(p, l, mid, rt << 1);
    else return query(p, mid + 1, r, rt << 1 | 1);
}

int main() {
    int n, q, m;
    scanf("%d%d%d", &n, &q, &m);
    m += 10000;
    build(1, m, 1);
    while (n--) {
        int l, r, v;
        scanf("%d%d%d", &l, &r, &v);
        l += 10000; r += 10000;
        update(l + 1, r-1, v, 1, m, 1);
    }
    while (q--) {
        int a;
        scanf("%d", &a);
        a += 10000;
        int ans = query(a, 1, m, 1);
        if (ans == -INF) printf("-1\n");
        else printf("%d\n", ans);
    }
    return 0;
}