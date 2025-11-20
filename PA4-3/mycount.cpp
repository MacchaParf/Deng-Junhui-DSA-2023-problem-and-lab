#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#define LChild(i) (1+((i)<<1))
#define RChild(i) (((i)+1)<<1)
#define Parent(i) (((i)-1)>>1)
using namespace std;
struct Node{
    int idx;//该区间内label最小的元素的下标
    int minlabel;//该区间内label最小的元素的label
    int l;//该区间的左端点(闭)
    int r;//该区间的右端点(开)
};
vector<Node> tree;//向量实现线段树

struct point{
    int label;
    int value;
};
bool cmp(point a, point b){
    return a.value < b.value;
}

void build(int i, int l, int r, int *nlabels){//建树
    tree[i].l = l;
    tree[i].r = r;
    if(r-l==1){//叶子节点，区间长为1
        tree[i].idx = l;
        tree[i].minlabel = nlabels[l];
        return;
    }
    int mid = (l+r)>>1;
    build(LChild(i),l,mid,nlabels);
    build(RChild(i),mid,r,nlabels);
    tree[i].idx = tree[LChild(i)].minlabel < tree[RChild(i)].minlabel ? tree[LChild(i)].idx : tree[RChild(i)].idx;
    tree[i].minlabel = nlabels[tree[i].idx];
}

Node query(int i, int L, int R){//查询区间[L,R)中最小的label及其对应的元素的下标
    if(tree[i].l==L && tree[i].r==R)return tree[i];
    int mid = (tree[i].l+tree[i].r)>>1;
    if(R<=mid)return query(LChild(i),L,R);
    else if(L>=mid)return query(RChild(i),L,R);
    else 
    {
        Node n1 = query(LChild(i),L,mid);
        Node n2 = query(RChild(i),mid,R);
        return n1.minlabel < n2.minlabel ? n1 : n2;
    }
}

unsigned long long  cnt=0;//比较、交换次数
int count(int L,int R)
{
    if(R<=L+1)//区间长度为1，做插入排序比较、交换次数为0
    {
        return 0;
    }
    cnt+=(R-L)<<1;
    int pivot=query(0,L,R).idx;//pivot是[L,R)中label最小的元素的下标(是第pivot小的元素)
    count(L,pivot);
    count(pivot+1,R);
    return cnt;
}

int main()
{
    int n,LIMIT;
    scanf("%d %d",&n,&LIMIT);
    vector<point> data(n);
    for(int i=0;i<n;++i){
        scanf("%d",&data[i].value);
        data[i].label = i;
    }
    stable_sort(data.begin(),data.end(),cmp);//对所有点按照value从小到大排序
    int *nlabels = new int[n];//nlabels[i]表示排序后data[i]的label
    for(int i=0;i<n;++i){
        nlabels[i] = data[i].label;
    }
    tree.resize(4*n);
    build(0,0,n, nlabels);//建树
    count(0,n);
    printf("%llu\n",cnt);
    return 0;
}