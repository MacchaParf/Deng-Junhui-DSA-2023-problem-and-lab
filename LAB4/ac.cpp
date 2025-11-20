/*AC自动机实现多模板字符串匹配算法，输出每个模版串在文本串中出现的次数*/
#include <cstdio>
#include <cstring>
#include <queue>
#define LEN 26
using namespace std;
const int MaxNode=1000000;
int idx(char c)
{return c-'a';}

struct AC_Trie
{
    int size;
    int trie[MaxNode][LEN];//字典树
    int val[MaxNode];//该节点对应的模式串编号（0表示不对应模式串）
    int fail[MaxNode];//失配指针
    int last[MaxNode];//last[j]表示节点j所对应的字符串的最长后缀回文串的编号
    AC_Trie()
    {
        size=0;
        memset(trie[0],0,sizeof(trie[0]));
    }
    void insert(char* s,int v)//插入模式串，v表示模式串的编号
    {
        int len=strlen(s);
        int now=0;//初始状态为root
        for(int i=0;i<len;i++)
        {
            int c=idx(s[i]);
            if(!trie[now][c])//节点不存在
            {
                memset(trie[size],0,sizeof(trie[size]));//新建节点
                val[size]=0;
                trie[now][c]=size++;
            }
            now=trie[now][c];
        }
        val[now]=v;//在节点now处设置模式串编号
    }
    void buildFail()//构建失配指针
    {
        queue<int> q;
        fail[0]=0;//root的fail指向自己
        for(int i=0;i<LEN;i++)
        {
            int u=trie[0][i];
            if(u)//将root的子节点fail指向root
            {
                fail[u]=0;
                q.push(u);
                last[u]=0;
            }
        }
        while(!q.empty())//BFS求fail指针
        {
            int r=q.front();
            q.pop();
            for(int i=0;i<LEN;i++)
            {
                int u=trie[r][i];
                if(!u)
                {
                    trie[r][i]=trie[fail[r]][i];//节点r的子节点不存在，将r的子节点的fail指向r的fail的相应子节点
                    continue;
                }
                q.push(u);
                int v=fail[r];
                while(v && !trie[v][i])v=fail[v];//节点r的子节点存在，将r的子节点的fail指向r的fail的相应子节点
                fail[u]=trie[v][i];
                last[u]=val[fail[u]]?fail[u]:last[fail[u]];//节点u的last指向节点fail[u]的last或fail[u]
            }
        }
    }
    void search(char* T,int* num_of_occ)//在T中查找所有模式串，计算其出现次数
    {
        int len=strlen(T);
        int now=0;
        for(int i=0;i<len;i++)
        {
            int c=idx(T[i]);
            now=trie[now][c];
            if(val[now])//若节点now对应的模式串编号不为0
            {num_of_occ[val[now]-1]++;//计数器加一
            }
            else if(last[now])//若节点now对应的模式串编号为0，但last[now]不为0
            {num_of_occ[val[last[now]]-1]++;//计数器加一
            }
        }
    }
};
int main()
{
    int n,m;
    scanf("%d",&n);
    char* T=new char[n+1];//文本串
    scanf("%s",T);
    int num_of_P;//模式串的个数
    scanf("%d",&num_of_P);
    AC_Trie ac;
    int num_of_occ[num_of_P];
    for(int i=0;i<num_of_P;i++)
    {
        scanf("%d",&m);
        char* P=new char[m+1];//模式串
        scanf("%s",P);
        delete [] P;
        num_of_occ[i]=0;
    }
    ac.buildFail();//构建AC自动机
    ac.search(T,num_of_occ);//在文本串中查找所有模式串
    for(int i=0;i<num_of_P;i++)
    {
        printf("%d\n",num_of_occ[i]);
    }
    delete [] T;
    return 0;
}
