#include <cstdio>
/*以下define参考了示例代码*/
#define  Parent(i)         ( ( ( i ) - 1 ) >> 1 ) //PQ[i]的父节点（floor((i-1)/2)，i无论正负）
#define  LChild(i)         ( 1 + ( ( i ) << 1 ) ) //PQ[i]的左孩子
#define  RChild(i)         ( ( 1 + ( i ) ) << 1 ) //PQ[i]的右孩子
#define  InHeap(n, i)      ( ( ( -1 ) != ( i ) ) && ( ( i ) < ( n ) ) ) //判断PQ[i]是否合法
#define  LChildValid(n, i) InHeap( n, LChild( i ) ) //判断PQ[i]是否有一个（左）孩子
#define  RChildValid(n, i) InHeap( n, RChild( i ) ) //判断PQ[i]是否有两个孩子
#define  Bigger(PQ, i, j)  ( lt( PQ[i], PQ[j] ) ? j : i ) //取大者（等时前者优先）
#define  ProperParent(PQ, n, i) /*父子（至多）三者中的大者*/ \
(RChildValid(n, i) ? Bigger( PQ,Bigger(PQ,i,LChild(i)),RChild(i)):( LChildValid(n, i) ? Bigger( PQ, i, LChild(i) ) : i)) 

template <typename T> void swap(T& a, T& b)
{
    T c = a;
    a = b;
    b = c;
}

struct Process
{
    int id;//进程号
    int priority;//优先级
    int createtime;//创建时间
    int lefttime;//剩余执行时间
};

bool lt(Process a, Process b)//b是否比a优先
{
    if(a.priority < b.priority) return true;//优先级高的优先
    else if(a.priority == b.priority && a.createtime > b.createtime) return true;//优先级相同，创建时间小的优先
    else if(a.priority == b.priority && a.createtime == b.createtime && a.id > b.id) return true;//优先级和创建时间都相同，进程号小的优先
    else return false;
}

int percolateDown( Process* A, int n, int i ) 
    {
    int j; 
    while ( i != ( j = ProperParent( A, n, i ) ) ) //只要i非j，则
        swap( A[i], A[j] ), i = j; //二者换位，并继续考查下降后的i
    return i; //返回下滤抵达的位置（亦i亦j） 
    }

int percolateUp( Process* A, int i ) { //对词条A[i]做上滤，0 <= i < _size
    while ( 0 < i ) {
        int j = Parent( i );
        if ( lt( A[i], A[j] ) ) break; //一旦父子顺序，上滤旋即完成；否则
        swap( A[i], A[j] ); i = j; //父子换位，并继续考查上一层
    }
    return i; //返回上滤最终抵达的位置
    }
struct Complheap//完全二叉堆，堆顶为优先级最高的进程
{
    int size;
    Process* _elem;
    Complheap(int n){
        _elem = new Process[n];
        size = 0;
    }
    void insert(Process e)
    {
        _elem[size] = e;
        size++;
        percolateUp(_elem, size-1);
    }
    Process getMax() { return _elem[0]; } //取优先级最高的进程
    Process delMax() { //删除优先级最高的进程
        swap( _elem[0], _elem[--size] ); //堆顶、堆尾互换
        percolateDown( _elem, size, 0 ); //新堆顶下滤
        return _elem[size]; //返回原堆顶
    }
};

class timer//计时器
{
    public:
    int currenttime;//当前时间
    Complheap* heap;//未完成的进程堆
    timer(int n)
    {
        currenttime = 0;
        heap = new Complheap(n);
    }
    void finish()//完成一个进程
    {
        currenttime += heap->getMax().lefttime;
        printf("%d %d\n", heap->getMax().id, currenttime);
        heap->delMax();
    }
    void add(Process e)//添加一个进程
    {
        while(heap->size!=0 && e.createtime>=currenttime+heap->getMax().lefttime)//插入前完成所有可以完成的进程
        {
            finish();
        }
        heap->_elem[0].lefttime -= e.createtime - currenttime;
        currenttime = e.createtime;
        heap->insert(e);
    }
    void finishall()//完成所有进程
    {
        while(heap->size!=0)
        {
            finish();
        }
    }
};

int main()
{
    int num;//进程数
    scanf("%d", &num);
    Process *process = new Process[num];//进程数组
    for (int i = 0; i < num; i++)
    {
        scanf("%d %d %d %d", &process[i].id, &process[i].priority, &process[i].createtime, &process[i].lefttime);
    }
    timer t(num);
    for(int i=0; i<num; i++)//按顺序添加进程
    {
        t.add(process[i]);
    }
    t.finishall();//完成所有进程
    delete[] process;
    return 0;
}