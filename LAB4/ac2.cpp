#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;
const int MaxNode=1000000;
int idx(char c) //用于返回一个字符的索引值
{
    return c-'a';
}
struct AC_Trie
{
    int next[MaxNode][26];//所有子结点
    int val[MaxNode];//结点的权值
    int size;//结点总数
    AC_Trie()//构造函数
    {
        size=0;
        memset(next[0],0,sizeof(next[0]));
    }
    void insert(char* str,int Value)//插入一个字符串
    {//详见Trie树解析
        int nodeNow=0,n=strlen(str);
        for(int i=0;i<n;i++)
        {
            int charNow=idx(str[i]);
            if(next[nodeNow][charNow]==0)
            {
                next[nodeNow][charNow]=++size;
                memset(next[size],0,sizeof(next[size]));
                val[size]=0;
            }
            nodeNow=next[nodeNow][charNow];
        }
        val[nodeNow]=Value;
    }
    int f[MaxNode];//失配函数
    int last[MaxNode];
    //last[i]表示如果结点j所代表的的模式串满足匹配
    //那么last[i]所表示的模式串也需要输出
    void print(int j)
    {
        if(j!=0)
        {
            printf("%d:%d\n",j,val[j]);
            print(last[j]);//递归输出last[j]
        }
    }//该print函数并不是很完备，完备的请同学们自己脑补一下吧
    int buildFail()//BFS计算失配边
    {
        queue<int>q;
        f[0]=0;//规定f[0]=0;
        for(int c=0;c<26;c++)//因为与0号结点相邻的结点前面只有0号结点一个结点
        {//所以f[零号结点的儿子]=0
            int nodeNow=next[0][c];
            if(nodeNow!=0)//如果这个儿子存在,接把他的失配边赋成0
            {
                f[nodeNow]=0;
                q.push(nodeNow);//顺道把这个儿子结点放入BFS队列中
                last[nodeNow]=0;
            }
        }
        while(q.empty()!=0)//BFS队列非空
        {
            int r=q.front();q.pop();//BFS队列中弹出一个结点
            for(int c=0;c<26;c++)//对于这个节点的所有儿子
            {
                int nodeNow=next[r][c];
                if(nodeNow==0)
                    continue;
                q.push(nodeNow);//当前结点入队入队
                int v=f[r];
                while(v!=0 && next[v][c]==0)
                    v=f[v];//一直在失配边上跑,直到找到一个以'c'代表的字符为结尾的一个Trie的前缀
                f[nodeNow]=next[v][c];//当前结点的失配边就连同到它身上
                last[nodeNow]=val[f[nodeNow]]?f[nodeNow]:last[f[nodeNow]];
                //如果失配边连着的位置恰好是一个模式串的结尾,那么他的last就是他的f
                //否则他的last就是“他的f的f”
            }
        }
    }
    void search(char* T,int* num_of_occ)//在T中查找所有模式串，计算其出现次数
    {
        int j=0,n=strlen(T);
        for(int i=0;i<n;i++)
        {
            int c=idx(T[i]);
            while(j!=0 && next[j][c]==0)
                j=f[j];
            j=next[j][c];
            if(val[j])
                print(j);
            else if(last[j])
                print(last[j]);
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
    for(int i=0;i<num_of_P;i++)
    {
        char* P=new char[n+1];//模式串
        scanf("%s",P);
        ac.insert(P,i+1);
        delete [] P;
    }
    ac.buildFail();
    int num_of_occ[num_of_P];
    memset(num_of_occ,0,sizeof(num_of_occ));
    ac.search(T,num_of_occ);
    for(int i=0;i<num_of_P;i++)
    {
        printf("%d\n",num_of_occ[i]);
    }
    delete [] T;
    return 0;
}