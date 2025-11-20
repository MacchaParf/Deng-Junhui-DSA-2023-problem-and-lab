#include <cstdio>
template <typename T> struct ListNode;
template <typename T> using NodePosi = ListNode<T>*;
template <typename T> struct listNode{
T data;//数值
NodePosi pred;//前驱
NodePosi succ;//后继
ListNode(){}//针对header和trailer的构造
ListNode(T e, NodePosi(T) p = NULL, NodePosi(T) s = NULL)
: data(e),pred(p), succ(s){}//默认构造函数
};

template <typename T> class List{
private:
int _size;
NodePosi header, trailer;

void init(){//初始化空列表
header=new ListNode<T>;
trailer=new ListNode<T>;
header->pred=NULL;
header->succ=trailer;
trailer->pred=header;
trailer->succ=NULL;
_size=0; 
}
public:
List(){init();}//默认构造函数
void insert(NodePosi cur)//在指定位置后插入元素
{
     
}
void delete(NodePosi cur)//删除指定位置元素
{

}
};

template <typename T> class Editor{//编辑器类
private:
List<T> Edlist;//被编辑的链表
NodePosi cursor1, cursor2;//两个光标（在所指节点的左边）
public:
Editor(List<T> L){//构造函数
cusor1=L.header.succ;
cusor2=L.trailor;
}
void show()//打印光标间的内容
{}
void reverse()//反转光标间的内容
{}
void delete()//删除光标间的内容
{}
void insert(T const e, int i)//在光标处插入元素
{}
void move()//光标移动1个元素
{}

};

int main(){
char initdata;
int num_of_operation;
scanf("%c",&initdata);
scanf("%d",&num_of_operation);
List<char> mylist;
Editor<char> myeditor(mylist);
myeditor.insert(initdata,2);
for(int i=0;i<num_of_operation;++i){

}

return 0;
}