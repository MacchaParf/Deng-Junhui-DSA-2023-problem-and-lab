#include <cstdio>
const int M = 750;

struct Node{
    Node *pred, *succ;
    int data[M];
    unsigned int _node_size;
    Node(){}
    Node(Node *p, Node *s){//默认构造器
        pred = p;
        succ = s;
        _node_size = 0;
    }

    void split(){//将节点分裂成两个节点
        Node *splitNode = new Node();
        for(int i=M/2;i<M;i++)
            {
                splitNode->data[i-M/2]=data[i];//splitNoded放在Node后面
            }
        splitNode->_node_size=M/2;
        _node_size=M/2;
        splitNode->pred=this;
        splitNode->succ=succ;
        succ=splitNode;
        splitNode->succ->pred=splitNode;
    }
    void insert(int position, int value){//在节点内插入元素
        if(_node_size==0)//如果节点为空，直接插入
            {data[0]=value;
            _node_size++;
            return;
            }
        for(int i=_node_size;i>position;i--)
            {data[i]=data[i-1];
            }
            data[position]=value;
            _node_size++;
        if(_node_size==M)//如果节点满了，分裂这个节点
            split();
    }
    void remove(int position){//在节点内删除元素
        if(_node_size==1)//如果节点只有一个元素，直接删除
            {_node_size--;
            return;
            }
        for(int i=position;i<_node_size-1;i++)
            {
                data[i]=data[i+1];
            }
        _node_size--;
    };
};

struct UnrolledList{
    unsigned int _list_size;//总的元素个数
    Node *header, *trailer; 

    UnrolledList(){
        header = new Node();
        trailer = new Node();
        Node *firstNode = new Node(header,trailer);//创建链表时有一个初始节点，其他节点依靠split产生
        header->succ = firstNode;
        trailer->pred = firstNode;
        _list_size = 0;
    }

    int count(int position,Node **pp){//找到元素的位置，p=*pp变为节点指针，返回在节点内的位置
        if (position >= _list_size || position < 0 ) 
        {   
            *pp=trailer->pred;
            return (*pp)->_node_size;//如果position大于链表长度，返回最后一个节点的最后一个位置
        }
        *pp = header->succ;
        while(position >= (*pp)->_node_size){
            position -= (*pp)->_node_size;
            *pp = (*pp)->succ;
        }
        return position;
    }
    void insert(int position, int value){//在position插入元素
        Node *p = header->succ;
        position= count(position,&p);
        p->insert(position,value);
        _list_size++;
    }
    void remove(int position){//删除position元素
        if(position >= _list_size || position < 0 ) return;
        Node *p = header->succ;
        position= count(position,&p);
        p->remove(position);
        _list_size--;
    }
    int query(int position){//查询position元素
        if(position >= _list_size || position < 0 ) return -1;
        Node *p = header->succ;
        position= count(position,&p);
        return p->data[position];
    }   

};
enum OperationType{
    NOT_USED,
    INSERT,
    DELETE,
    QUERY
};
int main(){
    int num_of_operation;
    scanf("%d",&num_of_operation);
    int type_of_operation, argument1, argument2;
    UnrolledList a_list;
    for(int operation_id = 0; operation_id < num_of_operation; operation_id ++){
        

        scanf("%d%d%d",&type_of_operation, &argument1, &argument2);
        if(type_of_operation == INSERT){
            a_list.insert(argument1,argument2);
        }else if(type_of_operation == DELETE){
            // argument2 is 0 and should be ignored
            a_list.remove(argument1);
        }else if(type_of_operation == QUERY){
            // argument2 is 0 and should be ignored
            printf("%d\n",a_list.query(argument1));
        }else{
            printf("Invalid Operation");
            return -1;
        }
    }
    return 0;
}