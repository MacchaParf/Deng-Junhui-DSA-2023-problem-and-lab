#include <cstdio>

struct Node
{
    int data;//data存储编号
    Node *pred;
    Node *succ;
    Node() {}
    Node(int e, Node *p = NULL, Node *s = NULL)
        : data(e), pred(p), succ(s) {}
};

class Queue 
{
    private:
    void init() { 
        header = new Node;
        trailer = new Node;
        header->pred = NULL;
        header->succ = trailer;
        trailer->pred = header;
        trailer->succ = NULL;
        _size = 0; 
        }
    int _size;
    Node *header, *trailer;
    public:
    Queue() { init(); }
    int size() { return _size; }
    void enqueue(int id)//id编号入队
    {
        Node *cur = new Node(id, trailer->pred, trailer);
        trailer->pred->succ = cur;
        trailer->pred = cur;
        _size++;
    }

    int dequeue()//出队
    {
        Node *p = header->succ;
        int temp = p->data;
        header->succ = p->succ;
        p->succ->pred = header;
        _size--;
        return temp;//返回出队id
    }
    int & front() { return header->succ->data; }//队首元素
};

class Batteries
{
    Queue *cm,*ml,*cl;//有typec,micro,lightning中的两个接口的充电器，有三种，分别放在三个队列中
    public:
    Batteries() {
        cm = new Queue;
        ml = new Queue;
        cl = new Queue;
    }
    ~Batteries() {
        delete cm;
        delete ml;
        delete cl;
    }
    void return_battery(int inter1,int inter2,int id)//归还充电宝
    {
        find_que(inter1,inter2)->enqueue(id);
    }
    int borrow_battery(int inter)//借充电宝
    {
        int id;
        if(inter==0)
        {   if(cm->size()==0&&cl->size()==0)//没有充电宝
            id=-1;
            else if(cm->size()==0)
            id=cl->dequeue();
            else if(cl->size()==0)
            id=cm->dequeue();
            else if(cm->front() < cl->front())//取出编号小的一个
            id=cm->dequeue();
            else
            id=cl->dequeue();
        }
        else if(inter==1)
        {
            if(ml->size()==0&&cm->size()==0)
            id=-1;
            else if(ml->size()==0)
            id=cm->dequeue();
            else if(cm->size()==0)
            id=ml->dequeue();
            else if(ml->front() < cm->front())
            id=ml->dequeue();
            else
            id=cm->dequeue();
        }
        else if(inter==2)
        {
            if(ml->size()==0&&cl->size()==0)
            id=-1;
            else if(ml->size()==0)
            id=cl->dequeue();
            else if(cl->size()==0)
            id=ml->dequeue();
            else if(ml->front() < cl->front())
            id=ml->dequeue();
            else
            id=cl->dequeue();
        }
        return id;
    }
    Queue *find_que(int inter1, int inter2)//根据接口类型返回对应队列
    {
        if((inter1==0&&inter2==1)||(inter1==1&&inter2==0))
            return cm;
        else if((inter1==1&&inter2==2)||(inter1==2&&inter2==1))
            return ml;
        else
            return cl;
    }
};


int main() {
    Batteries batteries;//创建batteries,内有3个队列
    int init_num;
    int id;
    int inter1,inter2;
    int maxid;//出现过的最大编号
    scanf("%d",&init_num);
    for(int i=0;i<init_num;i++)
    {
        scanf("%d %d",&inter1,&inter2);
        batteries.return_battery(inter1,inter2,i+1);
    }
    maxid=init_num;

    int op_num;
    int op_type;
    scanf("%d",&op_num);
    for(int i=0;i<op_num;i++)
    {
        
        scanf("%d",&op_type);
        if(op_type==0)//归还充电宝
        {
            scanf("%d %d",&inter1,&inter2);
            maxid++;
            batteries.return_battery(inter1,inter2,maxid);
        }
        else if(op_type==1)//借充电宝
        {
            int inter;
            scanf("%d",&inter);
            int id=batteries.borrow_battery(inter);
            printf("%d\n",id);
        }
    }
    return 0;
}