#include <cstdio>
#include "BinTree.h"

template <typename T> class BST : public BinTree<T>//二叉搜索树
{
    public:
    BinNodePosi<T> _hot;//命中节点的父亲

    virtual BinNodePosi<T> & search(const T& e)
    {
        if(!this->_root || e == this->_root->data) 
        {   _hot = NULL; return this->_root;}
        for(_hot=this->_root;;)
        {
            BinNodePosi<T> &c = (e < _hot->data) ? _hot->lc : _hot->rc;
            if(!c || e == c->data) return c;
            _hot = c;
        }
    }
    virtual BinNodePosi<T> insert(const T& e)//插入
    {
        BinNodePosi<T> &x = search(e);
        if(!x){
            x = new BinNode<T>(e, _hot);
        }
        this->_size++;
        return x;
    }
    virtual bool remove(const T& e)
    {
        BinNodePosi<T> &x = search(e);
        if(!x) return false;
        removeAt(x, _hot);
        this->_size--;
        return true;
    }
    virtual BinNodePosi<T> removeAt(BinNodePosi<T> &x, BinNodePosi<T> &hot)//删除x，返回实际被删除节点的接替者
    {
        BinNodePosi<T> w = x;//实际被删除节点
        BinNodePosi<T> succ = NULL;//实际被删除节点的接替者
        if(!HasLChild(*x))//左子树为空
        {
            succ = x = x->rc;
        }
        else if(!HasRChild(*x))//右子树为空
        {
            succ = x = x->lc;
        }
        else//左右子树均不为空
        {
            w = w->succ();//找到x的直接后继
            swap(x->data, w->data);//交换x和w的数据
            BinNodePosi<T> u = w->parent;
            ((u==x) ? u->rc : u->lc) = succ = w->rc;//删除w
        }
        hot = w->parent;
        if(succ) succ->parent = hot;
        delete w;
        return succ;
    }
    
};