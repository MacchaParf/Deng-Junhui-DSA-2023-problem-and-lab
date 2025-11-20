#include <cstdio>
#include <cstdlib>
int max(int a, int b)
{
    return a>b?a:b;
}
//二分查找，返回不大于qx的最大端点的位置（相同点返回最右边的），如果没有返回-1
int binSearchL(int *endpoint, int lo, int hi, int qx)
{
    if(qx<endpoint[lo]) return -1;
    if(qx>=endpoint[hi]) return hi;
    while(lo<hi)
    {
        int mid=(lo+hi)>>1;
        qx<endpoint[mid]?hi=mid:lo=mid+1;
    }
    return lo-1;
}
//二分查找，返回不小于qx的最小端点的位置（相同点返回最左边的），如果没有返回-1
int binSearchR(int *endpoint, int lo, int hi, int qx)
{
    if(qx>endpoint[hi]) return -1;
    if(qx<=endpoint[lo]) return lo;
    while(lo<hi)
    {
        int mid=(lo+hi)>>1;
        qx>endpoint[mid]?lo=mid+1:hi=mid;
    }
    return lo;
}
//对所有点在数轴的位置进行排序，对应端点和属性值跟着变化
void mergeSort(int *endpoint, int *rpoint, int *v, int left, int right)
{
    if(left>=right) return;
    int mid = (left+right)/2;
    mergeSort(endpoint,rpoint,v,left,mid);
    mergeSort(endpoint,rpoint,v,mid+1,right);
    int i=left,j=mid+1,k=0;
    int *tmp=new int[right-left+1],*tmp2=new int[right-left+1],*tmp3=new int[right-left+1];
    while(i<=mid && j<=right)
    {
        if(endpoint[i]<endpoint[j])
        {
            tmp[k]=endpoint[i];
            tmp2[k]=rpoint[i];
            tmp3[k++]=v[i++];
        }
        else
        {
            tmp[k]=endpoint[j];
            tmp2[k]=rpoint[j];
            tmp3[k++]=v[j++];
        }
    }
    while(i<=mid)
    {
        tmp[k]=endpoint[i];
        tmp2[k]=rpoint[i];
        tmp3[k++]=v[i++];
    }
    while(j<=right)
    {
        tmp[k]=endpoint[j];
        tmp2[k]=rpoint[j];
        tmp3[k++]=v[j++];
    }
    for(int i=left;i<=right;i++)
    {
        endpoint[i]=tmp[i-left];
        rpoint[i]=tmp2[i-left];
        v[i]=tmp3[i-left];
    }
    delete []tmp,tmp2,tmp3;
}
//对所有点在数轴的位置进行排序，对应属性值跟着变化
struct treeNode
{
    treeNode *lc, *rc, *parent;
    int median;//对应的中点的位置
    int maxi;//包含median的区间的最大属性值
    int num_of_mid;//包含median的区间的数量
    int *ml,*mr,*mlv,*mrv;//包含meidian的区间的左端点，右端点 和 对应的属性值
    treeNode(treeNode *p=NULL)
    {
        parent = p;
        lc = rc = NULL;
    }

    void build(int *endpoint, int *copoint, int *v, int n)//建立区间树，n为区间数量
    {
        int n1=2*(n>>1);
        int *endpoint1=new int[n1], *copoint1=new int[n1], *v1=new int[n1];//左区间的端点,右端点和属性值
        int *endpoint2=new int[n1], *copoint2=new int[n1], *v2=new int[n1];//右区间的端点,右端点和属性值
        
        this->median=endpoint[n];//中间的位置
        this->num_of_mid=0;//包含median的区间的数量
        int num_of_left=0;//左区间的数量
        int num_of_right=0;//右区间的数量
        int j=0;//左区间的端点的数量(计数器)
        int i=0;
        //如果点在median的左边
        for(;endpoint[i]<median;i++)
        {
            //另一个端点在median的左边
            if(copoint[i]<median)
            {
                endpoint1[j]=endpoint[i];
                copoint1[j]=copoint[i];
                v1[j]=v[i];
                j++;
            }
            //另一个端点在median的右边/被median命中
            else
            {
                num_of_mid++;
            }
        }
        num_of_left=j>>1;
        //如果点刚好被median命中
        for(;endpoint[i]==median&&i<2*n;i++)
        {
            num_of_mid++;
        }
        //剩下的点都在median的右边
        j=0;//右区间的端点的数量(计数器)
        for(;i<2*n;i++)
        {
            //另一个端点在median的右边
            if(copoint[i]>median)
            {
                endpoint2[j]=endpoint[i];
                copoint2[j]=copoint[i];
                v2[j]=v[i];
                j++;
            }
            //另一个端点在median的左边/被median命中
            else
            {
                num_of_mid++;
            }
        }
        num_of_right=j>>1;
        num_of_mid=num_of_mid>>1;
        ml=new int[num_of_mid];
        mr=new int[num_of_mid];
        mlv=new int[num_of_mid];
        mrv=new int[num_of_mid];
        //记录包含median的区间的左端点，右端点 和 对应的属性值
        int kl=0,kr=0;
        i=0;
        maxi=-1;
        for(;endpoint[i]<median;i++)
        {
            if(copoint[i]>=median)
            {
                ml[kl]=endpoint[i];
                mlv[kl]=v[i];
                kl++;
                maxi=max(maxi,v[i]);
            }
        }
        for(;endpoint[i]==median&&kr<num_of_mid;i++)
        {
            if(copoint[i]>median)
            {
                ml[kl]=endpoint[i];
                mlv[kl]=v[i];
                kl++;
                maxi=max(maxi,v[i]);
            }
            else if(copoint[i]<median)
            {
                mr[kr]=endpoint[i];
                mrv[kr]=v[i];
                kr++;
            }
            else
            {
                if(kl<num_of_mid)//左端点不够就记为左端点
                {
                ml[kl]=endpoint[i];
                mlv[kl]=v[i];
                kl++;
                maxi=max(maxi,v[i]);
                }
                else//左端点满了就记为右端点
                {
                mr[kr]=endpoint[i];
                mrv[kr]=v[i];
                kr++;
                maxi=max(maxi,v[i]);
                }
            }
        }
        for(;i<2*n&&kr<num_of_mid;i++)
        {
            if(copoint[i]<=median)
            {
                mr[kr]=endpoint[i];
                mrv[kr]=v[i];
                kr++;
            }
        }
        //预处理，将mlv,mrv存为相应范围的最属性大值
        for(int i=1;i<num_of_mid;i++)
        {
            mlv[i]=max(mlv[i],mlv[i-1]);
        }
        for(int i=num_of_mid-2;i>=0;i--)
        {
            mrv[i]=max(mrv[i],mrv[i+1]);
        }
        //递归建立左右区间的区间树
        if(num_of_left>0)
        {
            lc=new treeNode(this);
            lc->build(endpoint1,copoint1,v1,num_of_left);
        }
        delete []endpoint1,copoint1,v1;
        if(num_of_right>0)
        {
            rc=new treeNode(this);
            rc->build(endpoint2,copoint2,v2,num_of_right);
        }
        delete []endpoint2,copoint2,v2;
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
    //查询qx所在的区间的最大属性值
    int query_max(int qx)
    {
        treeNode *p=root;
        int maxdata=-1;//记录最大属性值
        while(p)//自顶向下查询
        {
            if(qx==p->median)//刚好命中中点，返回包含median区间的最大属性值
            {
                maxdata=max(p->maxi,maxdata);
                break;
            }
            else if(qx<p->median)//qx在median的左边
            {
                int tmp=binSearchL(p->ml,0,p->num_of_mid-1,qx);
                if(tmp!=-1) maxdata=max(maxdata,p->mlv[tmp]);
                p=p->lc;
            }
            else//qx在median的右边
            {
                int tmp=binSearchR(p->mr,0,p->num_of_mid-1,qx);
                if(tmp!=-1) maxdata=max(maxdata,p->mrv[tmp]);
                p=p->rc;
            }
        }
        return maxdata;
    }
};

//建立intervalTree
intervalTree *build_in_tree(int *endpoint, int *copoint, int *v, int n)
{
    intervalTree *tree = new intervalTree();
    tree->root->build(endpoint,copoint,v,n);
    return tree;
}

int main()
{
    int n,q,m;//区间数量，询问次数 和 整数范围
    scanf("%d %d %d",&n,&q,&m);
    int *endpoint=new int[2*n];//所有的端点
    int *copoint=new int[2*n];//所有的端点
    int *v=new int[2*n];//所有的属性值
    for(int i=0;i<n;i++)
    {
        scanf("%d %d %d",&endpoint[2*i],&endpoint[2*i+1],&v[2*i]);
        endpoint[2*i]+=m+1;
        endpoint[2*i+1]+=m-1;
        copoint[2*i]=endpoint[2*i+1];
        copoint[2*i+1]=endpoint[2*i];
        v[2*i+1]=v[2*i];
        if(endpoint[2*i]>endpoint[2*i+1])//左端点大于右端点，无效区间
        {
            i--;n--;
        }
    }
    mergeSort(endpoint,copoint,v,0,2*n-1);//所有的端点排序，对应端点和属性值跟着变化
    intervalTree *tree=build_in_tree(endpoint,copoint,v,n);//建立区间树
    int qx;//询问的点
    //询问qx所在的区间的最大属性值
    for(int i=0;i<q;i++)
    {
        scanf("%d",&qx);
        qx+=m;//平移到自然数范围
        int ans1=tree->query_max(qx);
        printf("%d\n",ans1);
    }
    delete []endpoint,copoint,v;
    return 0;
}