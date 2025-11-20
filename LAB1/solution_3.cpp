#include<cstdio>
int matrix[2000][2000];
long long rowsum[2000][2001];
long long subsum[2001][2001];
int main(){
    int n,m,q;
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            scanf("%d",&matrix[i][j]);
        }
    }
    for(int i=0;i<n;++i){
        rowsum[i][0] = 0;
        for(int j=1;j<=m;++j){
            rowsum[i][j] = rowsum[i][j-1] + matrix[i][j-1];
        }
    }
    for(int i=0;i<=n;i++)//求所有左上角为（1,1）的所有子矩阵的元素和
     {
          subsum[i][0]=0;
     }
    for(int j=1;j<=m;j++)
    { subsum[0][j]=0;
      for(int i=1;i<=n;i++)
      {subsum[i][j]=subsum[i-1][j]+rowsum[i-1][j];
      }
    }

    scanf("%d",&q);
    long long sum;
    for(int i=1;i<=q;++i){
        int x,y,a,b;
        sum=0;
        scanf("%d %d %d %d",&x,&y,&a,&b);
        sum=subsum[x+a-1][y+b-1]-subsum[x-1][y+b-1]-subsum[x+a-1][y-1]+subsum[x-1][y-1];
        printf("%lld\n",sum);
    }
    return 0;
}