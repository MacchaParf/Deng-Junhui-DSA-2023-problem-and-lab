#include <cstdio>
const int MAXN = 2e5 + 5;
int tree[MAXN << 2], lazy[MAXN << 2];
int max(int a, int b)
{
    return a>b?a:b;
}
void push_up(int rt) {
    tree[rt] = max(tree[rt << 1], tree[rt << 1 | 1]);
}

void push_down(int rt) {
    if (lazy[rt]) {
        lazy[rt << 1] = lazy[rt << 1 | 1] = lazy[rt];
        tree[rt << 1] = tree[rt << 1 | 1] = lazy[rt];
        lazy[rt] = 0;
    }
}

void update(int L, int R, int val, int l, int r, int rt) {
    if (L <= l && r <= R) {
        tree[rt] = lazy[rt] = val;
        return;
    }
    push_down(rt);
    int mid = (l + r) >> 1;
    if (L <= mid) update(L, R, val, l, mid, rt << 1);
    if (R > mid) update(L, R, val, mid + 1, r, rt << 1 | 1);
    push_up(rt);
}

int query(int pos, int l, int r, int rt) {
    if (l == r) return tree[rt] ? tree[rt] : -1;
    push_down(rt);
    int mid = (l + r) >> 1;
    if (pos <= mid) return query(pos, l, mid, rt << 1);
    else return query(pos, mid + 1, r, rt << 1 | 1);
}

int main() {
    int n, q, m;
    scanf("%d %d %d", &n, &q, &m);
    m += 5;
    for (int i = 1; i <= n; i++) {
        int l, r, v;
        scanf("%d %d %d", &l, &r, &v);
        update(l + m + 1, r + m - 1 , v, 1, m << 1, 1);
    }
    while (q--) {
        int a;
        scanf("%d", &a);
        printf("%d\n", query(a + m, 1, m << 1, 1));
    }
    return 0;
}