int solve1(int* matrix,int n,int m,int x,int y,int a,int b)
{
     long long sum=0;
        for(int j=0;j<a;++j){
            for(int k=0;k<b;++k){
                sum += matrix[(x+j-1)*m+y+k-1];
            }
     }
     return sum;
}