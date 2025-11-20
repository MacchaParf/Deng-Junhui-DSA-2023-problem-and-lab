#include <cstdio>

using namespace std;
int max(int a, int b)
{
    return a>b?a:b;
}
int main()//蛮力法
{
    int n,q,m;//区间数量，询问次数 和 整数范围
    scanf("%d %d %d",&n,&q,&m);
    int l[n],r[n],v[n];//区间左端点，右端点 和 属性值
    
    for(int i=0;i<n;i++)
    {
        
        scanf("%d %d %d",&l[i],&r[i],&v[i]);
        l[i]+=m+1;
        r[i]+=m-1;//平移到自然数范围，转换为闭区间
    }
    int qx;//询问的点
    int ans2;//存储答案
    for(int i=0;i<q;i++)
    {
        
        scanf("%d",&qx);
        qx+=m;//平移到自然数范围
        int maxdata=-1;
        for(int j=0;j<n;j++)
        {
            if(qx>=l[j]&&qx<=r[j])
            {
                maxdata=max(v[j],maxdata);
            }
        }
        ans2=maxdata;
        printf("%d\n",ans2);
    }

    return 0;
}