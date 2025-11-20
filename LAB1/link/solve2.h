int solve2(int* matrix,int n,int m,int x,int y,int a,int b)
{
     static long long rowsum[2000][2001];
     for(int i=0;i<n;++i){
         rowsum[i][0] = 0;
         for(int j=1;j<=m;++j){
             rowsum[i][j] = rowsum[i][j-1] + matrix[i*m+j-1];
         }
     }
     long long sum=0;
     for(int j=0;j<a;++j){
         sum += rowsum[x+j-1][y+b-1] - rowsum[x+j-1][y-1];
     }
     return sum;
}