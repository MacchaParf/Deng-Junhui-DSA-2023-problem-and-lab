#include <cstdio>
#include <cstdlib>

int main() 
{
     int n, m;
     scanf("%d %d", &n, &m);//有n条直线，m个点
     int *a = new int[n];
     int *b = new int[n];
     int x,y;
     long long t;
     for(int i=0;i<n;++i){
         scanf("%d %d", &a[i], &b[i]);
     }

     for(int i=0;i<m;++i)
     { 
         scanf("%d %d", &x, &y);
         int lo=0,hi=n;    //二分查找
         while(lo<hi)
                {  int mid=(lo+hi)>>1;
                    t=(long long)a[mid]*b[mid]-(long long)a[mid]*y-(long long)b[mid]*x;
                    if(t>0)//判断点在直线的哪一侧,使用向量外积的方法,大于零判断在左侧
                        hi=mid;//查找范围变到左边
                    else
                        lo=mid+1;
                }
         printf("%d\n",lo);//返回点所在区域
     }
     delete []a;
     delete []b;
     return 0;
}
