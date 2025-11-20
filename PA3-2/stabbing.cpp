#include <cstdio>

int max(int a, int b)
{
    return a>b?a:b;
}
//对所有点在数轴的位置进行排序，属性值和位置一一对应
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

struct listNode
{
    int position;//位置
    int data;//属性值
    listNode *next;
    listNode(int p,int d)
    {
        data = d;
        position = p;
        next = NULL;
    }
};

class list
{
    public:
    listNode *first;
    list(listNode *p=NULL)
    {
        first = p;
    }
};

struct treeNode
{
    treeNode *lc, *rc, *parent;
    int median;//对应的中点的位置
    list lp, rp;//包含median的区间的左端点，右端点（lp从左往右，rp从右往左）
    treeNode(treeNode *p=NULL)
    {
        parent = p;
        lc = rc = NULL;
    }

    void build(int *l, int *r, int *v, int n)//建立区间树，n为区间数量
    {
        int mid_k=(n+1)>>1;//中间的左端点对应第mid_k个区间
        int n1=n>>1;
        int *l1=new int[n1],*r1=new int[n1],*v1=new int[n1];//左区间的左端点，右端点 和 属性值
        int *l2=new int[n1],*r2=new int[n1],*v2=new int[n1];//右区间的左端点，右端点 和 属性值
        int *l3=new int[n],*r3=new int[n],*v3=new int[n];//包含median的区间的右端点 和 属性值
        median=l[mid_k-1];//中间的位置
        int num_of_median=0;//包含median的区间的数量
        int num_of_left=0;//左区间的数量
        int num_of_right=0;//右区间的数量
        
        int i=0;
        //先找到所有左边的区间
        while(r[i]<median)
        {
            l1[i]=l[i];
            r1[i]=r[i];
            v1[i]=v[i];
            num_of_left++;
            i++;
        }
        //找到所有包含median的区间
        lp.first=new listNode(l[i],v[i]);
        l3[0]=l[i];
        r3[0]=r[i];
        v3[0]=v[i];
        i++,num_of_median++;
        listNode *pos_temp=lp.first;
        while(l[i]<=median && i<n)
        {
            pos_temp->next=new listNode(l[i],v[i]);
            pos_temp=pos_temp->next;
            l3[num_of_median]=l[i];
            r3[num_of_median]=r[i];
            v3[num_of_median]=v[i];
            i++,num_of_median++;
        }

        mergeSort(r3,v3,l3,0,num_of_median-1);//对包含median的区间的右端点排序
        rp.first=new listNode(r3[num_of_median-1],v3[num_of_median-1]);
        pos_temp=rp.first;
        for(int j=num_of_median-2;j>=0;j--)
        {
            pos_temp->next=new listNode(r3[j],v3[j]);
            pos_temp=pos_temp->next;
        }
        
        //找到所有右边的区间
        num_of_right=n-i;
        int j=0;
        for(;i<n;i++)
        {
            l2[j]=l[i];
            r2[j]=r[i];
            v2[j]=v[i];
            j++;
        }
        
        
        delete []l3,r3,v3;
        
        //递归建立左右子树
        if(num_of_left>0)
        {
            lc=new treeNode(this);
            lc->build(l1,r1,v1,num_of_left);
        } 
        delete []l1,r1,v1;
        if(num_of_right>0)
        {
            rc=new treeNode(this);
            rc->build(l2,r2,v2,num_of_right);
        }
        delete []l2,r2,v2;
    }   
};

class intervalTree
{
    public:
    treeNode *root;
    intervalTree(treeNode *p=NULL)
    {
        root = new treeNode(p);
    }
    int query_max(int qx)//查询qx所在的区间的最大属性值
    {
        treeNode *p=root;
        int maxdata=-1;//记录最大属性值
        while(p)
        {
            if(qx==p->median)//刚好命中中点，返回包含median区间的最大属性值
            {
                listNode *pos_temp=p->lp.first;
                while (pos_temp)
                {
                    maxdata=max(pos_temp->data,maxdata);
                    pos_temp=pos_temp->next;
                }
                break;
            }
            else if(qx<p->median)
            {
                listNode *pos_temp=p->lp.first;
                while (pos_temp)
                {
                    if(pos_temp->position<=qx)
                    { 
                        maxdata=max(pos_temp->data,maxdata); 
                        pos_temp=pos_temp->next;
                    }
                    else
                    { break;}
                }
                p=p->lc;
            }
            else
            {
                listNode *pos_temp=p->rp.first;
                while (pos_temp)
                {
                    if(pos_temp->position>=qx)
                    { 
                        maxdata=max(pos_temp->data,maxdata);
                        //printf("maxdata:%d\n",maxdata);
                        pos_temp=pos_temp->next;}
                    else
                    { break;}
                }
                p=p->rc;
            }
        }
        return maxdata;
    }
};

//建立intervalTree
intervalTree *build_in_tree(int *l, int *r, int *v, int n)
{
    intervalTree *tree = new intervalTree();
    tree->root->build(l,r,v,n);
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
        l[i]+=m+1;
        r[i]+=m-1;//平移到自然数范围，转换为闭区间
        if(l[i]>r[i]) l[i]=-2,r[i]=-1;//如果左端点大于右端点，说明区间为空
    }
    int qx;//询问的点

    mergeSort(l,r,v,0,n-1);//左端点排序，右端点和属性值跟着变化
    
    intervalTree *tree=build_in_tree(l,r,v,n);//建立区间树
    //询问qx所在的区间的最大属性值
    for(int i=0;i<q;i++)
    {
        scanf("%d",&qx);
        qx+=m;//平移到自然数范围
        int ans1=tree->query_max(qx);
        printf("%d\n",ans1);
    }

    return 0;
}