//输入一个多叉树，输出其层次遍历
#include <cstdio>
#include "queue.h"
struct treeNode;
using treeNodePosi = treeNode*;
struct treeNode
{
    int id;//编号从1开始
    treeNodePosi parent;
    treeNodePosi fistChild;//第一个孩子
    treeNodePosi nextSibling;//右兄弟
    //构造器
    treeNode(int id1, treeNodePosi parent1 = NULL, treeNodePosi fistChild1 = NULL, treeNodePosi nextSibling1 = NULL){
        id = id1;
        parent = parent1;
        fistChild = fistChild1;
        nextSibling = nextSibling1;
    }
    treeNodePosi insertAsChild(int t, treeNodePosi &insertNode)//将insertNode节点作为this的第t个子节点插入(t从0开始)
    {
        if(this->fistChild == NULL)//如果没有孩子，作为第一个孩子插入
        {
            this->fistChild = insertNode;
            insertNode->parent = this;
        }
        else//有孩子找到对应位置的孩子位置插入
        {
            treeNodePosi cur = this->fistChild;
            for(int i=1; i<t; i++)
            {cur = cur->nextSibling;}
            cur->nextSibling = insertNode;
            insertNode->parent = this;
        }
        return insertNode;//返回插入的位置
    }   
    treeNodePosi insertAsNextChild(treeNodePosi &insertNode)//将insertNode节点作为this的下一个兄弟节点插入
    {
        insertNode->nextSibling=this->nextSibling;
        this->nextSibling = insertNode;
        insertNode->parent =this->parent;
        return insertNode;//返回插入的位置
    }

    void travLevel()//层次遍历
    {
        Queue<treeNodePosi> Q;
        Q.enqueue(this);//根节点入队
        while(!Q.empty())
        {
            treeNodePosi cur = Q.dequeue();//cur为当前节点
            printf("%d\n", cur->id);//访问当前节点
            cur = cur->fistChild;//cur指向当前节点的第一个孩子
            while(cur != NULL)
            {
                Q.enqueue(cur);//当前节点的孩子入队
                cur = cur->nextSibling;//cur指向当前节点的下一个孩子
            }  
        }
    };
};

class tree
{
    public:
    treeNodePosi root;
    tree(treeNodePosi node1) 
    {
        root = node1;
    }
    ~tree() 
    {
        delete root;
    }
};

int main()
{
    int initsize;
    scanf("%d", &initsize);
    treeNodePosi *nodes = new treeNodePosi[initsize];
    for (int i = 0; i < initsize; i++)
    {
        nodes[i] = new treeNode(i + 1);//一次性初始化所有节点及编号，用循秩访问的方式访问节点
    }
    tree T(nodes[0]);
    for (int i = 0; i < initsize; i++)
    {
        int numofChild; 
        int childid;
        scanf("%d", &numofChild);
        treeNodePosi cur = nodes[i];
        for(int j=0;j<numofChild;j++)
        {
            scanf("%d", &childid);
            if(j==0) cur=nodes[i]->insertAsChild(j, nodes[childid - 1]);
            else cur=cur->insertAsNextChild(nodes[childid - 1]);
        }
    }
    T.root->travLevel();//层次遍历
    delete[] nodes;
    return 0;
}
