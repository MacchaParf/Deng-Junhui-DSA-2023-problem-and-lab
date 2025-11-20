#include<cstdio>
int matrix[2000][2000];
int main(){
    int n,m,q;
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            scanf("%d",&matrix[i][j]);
        }
    }
    scanf("%d",&q);
    long long sum;
    for(int i=1;i<=q;++i){
        int x,y,a,b;
        sum=0;
        scanf("%d %d %d %d",&x,&y,&a,&b);
        for(int j=0;j<a;++j){
            for(int k=0;k<b;++k){
                sum += matrix[x+j-1][y+k-1];
            }
        }
        printf("%d\n",sum);
    }
    return 0;
}