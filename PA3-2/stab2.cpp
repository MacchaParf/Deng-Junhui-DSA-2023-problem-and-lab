#include <cstdio>

void swap(int &a, int &b)
{
    int c = a;
    a = b;
    b = c;
}
int max(int a,int b)
{
    return a>b?a:b;
}
//将所有左端点排序，右端点和属性值一一对应
void mergeSort(int *l, int *r, int *v, int left, int right)
{
    if(left>=right) return;
    int mid = (left+right)/2;
    mergeSort(l,r,v,left,mid);
    mergeSort(l,r,v,mid+1,right);
    int i=left,j=mid+1,k=0;
    int tmp[right-left+1],tmp2[right-left+1],tmp3[right-left+1];
    while(i<=mid && j<=right)
    {
        if(l[i]<l[j])
        {
            tmp[k]=l[i];
            tmp2[k]=r[i];
            tmp3[k++]=v[i++];
        }
        else
        {
            tmp[k]=l[j];
            tmp2[k]=r[j];
            tmp3[k++]=v[j++];
        }
    }
    while(i<=mid)
    {
        tmp[k]=l[i];
        tmp2[k]=r[i];
        tmp3[k++]=v[i++];
    }
    while(j<=right)
    {
        tmp[k]=l[j];
        tmp2[k]=r[j];
        tmp3[k++]=v[j++];
    }
    for(int i=left;i<=right;i++)
    {
        l[i]=tmp[i-left];
        r[i]=tmp2[i-left];
        v[i]=tmp3[i-left];
    }
}

struct treeNode
{
    int begin,end,data;//区间左端点，右端点 和 属性值
    treeNode *lc,*rc,*parent;
    treeNode(treeNode *p=NULL)
    {
        parent=p;
        lc=rc=NULL;
    }

    void build_in_Tree(int *l, int *r, int *v,int first_inter, int last_inter)
    {
        if(first_inter==last_inter) 
        {
        begin=l[first_inter],end=r[first_inter];
        data=v[first_inter];
        return;
        }

        int median=(first_inter+last_inter+1)>>1;
        begin=l[median], end=r[median], data=v[median];

        int first_inter1=first_inter;//分给子节点
        int last_inter1=median-1;
        int first_inter2=median+1;
        int last_inter2=last_inter;
        if(first_inter1<=last_inter1){lc= new treeNode(this);lc->build_in_Tree(l,r,v,first_inter1,last_inter1);}
        if(first_inter2<=last_inter2){rc= new treeNode(this);rc->build_in_Tree(l,r,v,first_inter2,last_inter2);}
    }
};

class intervalTree
{
    public:
    treeNode *root;
    int query_max(int qx)
    {
        treeNode *p=root;
        int max_data=-1;
        while(p)
        {
        if(qx <=p->end && p->begin <=qx)
        {
            max_data=max(max_data,p->data); 
        }
        p = (qx <= p-> begin? p->lc : p->rc); 
        }
        return max_data;
    }
};

intervalTree *build_in_Tree(int *l, int *r, int *v, int n)
{
    intervalTree *tree=new intervalTree;
    tree->root=new treeNode;
    tree->root->build_in_Tree(l,r,v,0,n-1);
    return tree;
}

int main()
{
    int n,q,m;//区间数量，询问次数 和 整数范围
    
    scanf("%d %d %d",&n,&q,&m);
    int l[n],r[n],v[n];//区间左端点，右端点 和 属性值
    for(int i=0;i<n;i++)
    {
        scanf("%d %d %d",&l[i],&r[i],&v[i]);
        l[i]++;r[i]--;//开区间转闭区间
    }
    mergeSort(l,r,v,0,n-1);
 
    for(int i=0;i<n;i++)
    {
        printf("%d %d %d\n",l[i],r[i],v[i]);
    }

    int qx;//询问的点
    intervalTree *tree=build_in_Tree(l,r,v,n);
    for(int i=0;i<q;i++)
    {
        scanf("%d",&qx);
        printf("%d\n",tree->query_max(qx));
    }
    return 0;
}