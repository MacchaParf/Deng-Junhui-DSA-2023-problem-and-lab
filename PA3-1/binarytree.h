#include <cstdio>

template <typename T> T max(T a, T b)
{
    return a > b ? a : b;
}
template <typename T> void swap(T& a, T& b)
{
    T c = a;
    a = b;
    b = c;
}
template <typename T> struct BinNode;
template <typename T> using BinNodePosi = BinNode<T>*;
template<typename T> struct BinNode
{
    BinNodePosi<T> parent,lc,rc;
    T data;
    int num;//重复数值的个数
    int height,size;//高度，子树规模
    BinNode(T e, BinNodePosi<T> p = NULL){
        data=e;parent=p;lc=rc=NULL;height=0;
        num=1;size=1;
    };
    int renewsize()//更新子树规模
    {
        size = 1;
        if(lc) size += lc->size;
        if(rc) size += rc->size;
        return size;
    };
    BinNodePosi<T> insertAsLC(T const& e)//插入左孩子
    {
        return lc = new BinNode(e, this);
    }
    BinNodePosi<T> insertAsRC(T const& e)//插入右孩子
    {
        return rc = new BinNode(e, this);
    }
    BinNodePosi<T> succ()//取当前节点的直接后继
    {
        BinNodePosi<T> s = this;
        if(rc)
        {
            s = rc;
            while(s->hasLchild()) s = s->lc;
        }
        else
        {
            while(s->isRchild()) s = s->parent;
            s = s->parent;
        }
        return s;
    } 

    bool isRchild()//判断是否为右孩子
    {
        if(!parent) return false;
        return parent->rc == this;
    }
    bool isLchild()//判断是否为左孩子
    {
        if(!parent) return false;
        return parent->lc == this;
    }
    bool hasLchild()//判断是否有左孩子
    {
        return lc;
    }
    bool hasRchild()//判断是否有右孩子
    {
        return rc;
    }
};

#define stature(p) ((int)((p) ? (p)->height : -1))

template <typename T> class BinTree
{
public:
    int _size;
    BinNodePosi<T> _root;
    virtual int updateHeight(BinNodePosi<T> x)//更新x的高度
    {
        return x->height = 1 + max(stature(x->lc), stature(x->rc));
        return x->height;
    }
    void updateHeightAbove(BinNodePosi<T> x)//更新x及其祖先的高度
    {
        while(x)
        {
            updateHeight(x);
            x = x->parent;
        }
    }

BinTree(BinNodePosi<T> x = NULL):_size(0),_root(x){}
int size() const {return _size;}
bool empty() const {return !_root;}
BinNodePosi<T> root() const {return _root;}

BinNodePosi<T> insert(BinNodePosi<T> p, T const& e)//右孩子插入
{
    _size++;
    p->insertAsRC(e);
    updateHeightAbove(p);
    return p->rc;
}
BinNodePosi<T> insert(T const& e, BinNodePosi<T> p)//左孩子插入
{
    _size++;
    p->insertAsLC(e);
    updateHeightAbove(p);
    return p->lc;
}
BinNodePosi<T> attach( BinTree<T>* &S ,BinNodePosi<T> x)//左子树插入
{
    if(x->lc = S->_root) x->lc->parent = x;
    _size += S->_size;
    updateHeightAbove(x);
    S->_root = NULL;
    S->_size = 0;
    release(S);
    S = NULL;
    return x;
}
BinNodePosi<T> attach(BinNodePosi<T> x, BinTree<T>* &S )//右子树插入
{
    if(x->rc = S->_root) x->rc->parent = x;
    _size += S->_size;
    updateHeightAbove(x);
    S->_root = NULL;
    S->_size = 0;
    release(S);
    S = NULL;
    return x;
}
BinTree<T>* secede(BinNodePosi<T> x)//分离
{
    if(x->isLchild()) x->parent->lc = NULL;
    else x->parent->rc = NULL;
    updateHeightAbove(x->parent);
    BinTree<T>* S = new BinTree<T>;
    S->_root = x;
    x->parent = NULL;
    S->_size = x->size();
    _size -= S->_size;
    return S;
}
}
;