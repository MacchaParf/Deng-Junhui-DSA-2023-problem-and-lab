#include "binarytree.h"
#include <cstdio>
#include "stack.h"

template <typename T> class BST : public BinTree<T>//允许有重复数值的二叉搜索树，左大右小，节点中有计数器
{
protected:
    BinNodePosi<T> _hot;//命中节点的父亲
public:
    virtual BinNodePosi<T> & search(const T& e)
    {
        if(!this->_root || e == this->_root->data) 
        {   _hot = NULL; return this->_root;}
        for(_hot=this->_root;;)
        {
            BinNodePosi<T> &c = (e > _hot->data) ? _hot->lc : _hot->rc;
            if(!c || e == c->data) return c;
            _hot = c;
        }
    }
    virtual BinNodePosi<T> insert(const T& e)//插入，允许重复
    {
        BinNodePosi<T> &x = search(e);
        if(!x){
            x = new BinNode<T>(e, _hot);
        }
        else//重复,计数器加一
        {
            x->num++;
            x->size++;
        }
        //更新所有祖先的size
        BinNodePosi<T> p = x->parent;
        while(p)
        {
            p->size++;
            p = p->parent;
        }
        this->_size++;
        return x;
    }
    virtual bool remove(const T& e)
    {
        BinNodePosi<T> &x = search(e);
        BinNodePosi<T> p;
        if(!x) return false;
        else if(x->num > 1)//重复，计数器减一
        {
            x->num--;
            x->size--;
            this->_size--;
            p=x->parent;
        }
        else//不重复，删除节点
        {
            p=removeAt(x, _hot);
            this->_size--;
        }
        //更新所有祖先的size，从实际被删除节点的父亲开始
        while (p)
        {
            p->size--;
            p = p->parent;
        }
        return true;
    }
    virtual BinNodePosi<T> removeAt(BinNodePosi<T> &x, BinNodePosi<T> &hot)//删除节点
    {
        BinNodePosi<T> w = x;//实际被删除节点
        BinNodePosi<T> succ = NULL;//实际被删除节点的接替者
        if(!x->hasLchild()) succ = x = x->rc;//左子树为空，直接用右子树代替
        else if(!x->hasRchild()) succ = x = x->lc;//右子树为空，直接用左子树代替
        else//左右子树都不为空
        {
            w = w->succ();
            swap(x->data, w->data);
            BinNodePosi<T> u = w->parent;
            ((u == x) ? u->rc : u->lc) = succ = w->rc;
        }
        hot = w->parent;
        if(succ) succ->parent = hot;
        delete w;
        return hot;//返回实际被删除节点的父亲
    }
    T query_by_size(int k)//使用size查询第k个数，包含重复
    {
        
        BinNodePosi<T> p = this->_root;
        while(p)
        {
            if(p->lc) //左子树存在
            {
                if(k <= p->lc->size) p = p->lc;//左子树的size大于k，说明第k个数在左子树中
                else if(k <= p->lc->size + p->num) return p->data;//左子树的size加上自己的num等于k，说明自己就是第k个数
                else
                {
                    k -= p->lc->size + p->num;
                    p = p->rc;//否则第k个数在右子树中
                }
            }
            else//左子树不存在
            {
                if(k <= p->num) return p->data;
                else
                {
                    k -= p->num;
                    p = p->rc;//第k个数在右子树中
                }
            }
        }
        return -1;
    }
    T query_Intravel(int k)//使用中序遍历查询从大到小第k个数，包含重复
    {
        stack<BinNodePosi<T>> s;
        BinNodePosi<T> p = this->_root;
        while(p || !s.empty())
        {
            while(p)
            {
                s.push(p);
                p = p->lc;
            }
            p = s.pop();
            k -= p->num;
            if(k <= 0) return p->data;
            p = p->rc;
        }
        return -1;
    }
    virtual ~BST(){}
};

int main()
{
    int num_of_operation;
    scanf("%d", &num_of_operation);
    int opertype,operand;
    BST<int> bst;
    for(int i=0; i<num_of_operation; i++)
    {
        scanf("%d %d", &opertype, &operand);
        switch (opertype)
        {
        case 1://插入
            bst.insert(operand);
            break;
        case 2://删除
            bst.remove(operand);
            break;
        case 3://查询第operand个数
            printf("%d\n", bst.query_by_size(operand));
            break;
        default:
            break;
        }
    }
    return 0;
}