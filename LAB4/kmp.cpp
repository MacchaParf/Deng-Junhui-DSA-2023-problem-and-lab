//“对每个模板串进行一次KMP算法”的多模板串匹配算法，获得每个模板串的出现次数

#include <cstdio>
#include <cstring>
#include <cstdlib>

int* buildNext ( char* P ) 
{ //构造模式串P的next表（改进版本）
    size_t m = strlen(P), j = 0;
    int* next = new int[m];
    int t = next[0] = -1;
    while ( j < m - 1 )
    if ( 0 > t || P[t] == P[j] ) { //匹配
    ++t; ++j; next[j] = t; 
    } else 
    t = next[t]; //继续尝试下一位置
    return next;
}
int match ( char* P, char* T ) {  //KMP算法，获得模板串的出现次数
    int* next = buildNext ( P ); 
    int n = (int) strlen ( T ), i = 0; 
    int m = (int) strlen ( P ), j = 0; 
    int cnt = 0; //匹配计数器
    while ( j < m && i < n ) 
    {
        if ( 0 > j || T[i] == P[j] ) //若匹配，或P已移出最左侧
        {   i++; j++; //转到下一字符
        }
        else 
            j = next[j]; 
        if ( j == m ) //若匹配成功
        {   cnt++; //计数器加一
            j = next[j-1]; //模式串右移
            i--;
        }
    }
    delete [] next; //释放next表
    return cnt; //返回匹配计数
}

int main()
{
    int n,m;
    scanf("%d",&n);
    char* T=new char[n+1];//文本串
    scanf("%s",T);
    int num_of_P;//模式串的个数
    scanf("%d",&num_of_P);
    for(int i=0;i<num_of_P;i++)
    {
        scanf("%d",&m);
        char* P=new char[m+1];//模式串
        scanf("%s",P);
        printf("%d\n",match(P,T));
        delete [] P;
    }
    delete [] T;
    return 0;
}