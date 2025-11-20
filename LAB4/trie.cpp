//用字典树进行蛮力匹配,获得每个模板串的出现次数
#include <cstdio>
#include <cstring>
#include <cstdlib>

#define LEN 26
#define LBound 97
const int MAXN=1000000;
int trie[MAXN][LEN];//字典树
int cnt[MAXN];//该节点对应的模式串编号（0表示不对应模式串）
int id;//节点编号
int counter=0;//已经插入的模式串的个数
int maxlenth=0;//字典树(模式串)的最大长度
void insert(char* P)//将模式串P插入字典树
{
    int p=0;
    int lenth=strlen(P);
    for(int i=0;i<lenth;i++)
    {
        int c=P[i]-LBound;
        if(trie[p][c]==0)
        {
            trie[p][c]=++id;
        }
        p=trie[p][c];
    }
    if(cnt[p]==0)
    {
        cnt[p]=++counter;
    }
}

void search(char* T,int* num_of_occ)//在T中查找所有模式串，计算其出现次数
{
    int p=0;
    int lenth=strlen(T);
    for(int i=0;i<lenth;i++)
    {
        for(int j=0;j<maxlenth;j++)
        {
            if(i+j>=lenth)
            {
                break;
            }
            int c=T[i+j]-LBound;
            if(trie[p][c]==0)
            {
                break;
            }
            p=trie[p][c];
            if(cnt[p]!=0)
            {
                num_of_occ[cnt[p]-1]++;
            }
        }
        p=0;
    }
}

int main()
{
    int n,m;
    scanf("%d",&n);
    char* T=new char[n+1];//文本串
    scanf("%s",T);
    int num_of_P;//模式串的个数
    int num_of_occ[num_of_P];
    scanf("%d",&num_of_P);
    for(int i=0;i<num_of_P;i++)
    {
        scanf("%d",&m);
        char* P=new char[m+1];//模式串
        scanf("%s",P);
        insert(P);//将模式串P插入字典树
        maxlenth=maxlenth>m?maxlenth:m;
        delete [] P;
        num_of_occ[i]=0;
    }
    search(T,num_of_occ);//在T中查找所有模式串，计算其出现次数
    for(int i=0;i<num_of_P;i++)
    {
        printf("%d\n",num_of_occ[i]);
    }
    delete [] T;
    return 0;
}