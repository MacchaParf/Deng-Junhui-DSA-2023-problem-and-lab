#include <cstdio>
#define IsRoot(x) ( ! ( (x).parent ) )
#define IsLChild(x) ( ! IsRoot(x) && ( & (x) == (x).parent->lc ) )
#define IsRChild(x) ( ! IsRoot(x) && ( & (x) == (x).parent->rc ) )
#define HasParent(x) ( ! IsRoot(x) )
#define HasLChild(x) ( (x).lc )
#define HasRChild(x) ( (x).rc )
#define HasChild(x) ( HasLChild(x) || HasRChild(x) ) //至少拥有一个孩子
#define HasBothChild(x) ( HasLChild(x) && HasRChild(x) ) //同时拥有两个孩子
#define IsLeaf(x) ( ! HasChild(x) )
#define sibling( p ) ( IsLChild( * (p) ) ? (p)->parent->rc : (p)->parent->lc ) //兄弟
#define uncle( x ) ( sibling( (x)->parent ) ) //叔叔

#define stature(p) ((int)((p) ? (p)->height : -1))
#define tallerChild(x) (stature((x)->lc)>stature((x)->rc) ? (x)->lc : (stature((x)->lc) < stature((x)->rc) ? (x)->rc : (IsLChild(*(x)) ? (x)->lc : (x)->rc)))

using Rank = unsigned int;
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
template <typename T> struct BinNode
{
    BinNodePosi<T> parent,lc,rc;
    T data;
    //int num;
    int height;//高度
    //int size;//子树规模
    BinNode(T e, BinNodePosi<T> p = NULL,BinNodePosi<T> l = NULL,BinNodePosi<T> r = NULL){
        data=e;parent=p;lc=l;rc=r;height=0;
        //num=1;size=1;
    };
    /*
    int renewsize()//更新子树规模
    {
        size = 1;
        if(lc) size += lc->size;
        if(rc) size += rc->size;
        return size;
    };
    */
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
            while(HasLChild(*s)) s = s->lc;
        }
        else
        {
            while(IsRChild(*s)) s = s->parent;
            s = s->parent;
        }
        return s;
    }
    BinNodePosi<T> pred()//取当前节点的直接前驱
    {
        BinNodePosi<T> s = this;
        if(lc)
        {
            s = lc;
            while(HasRChild(*s)) s = s->rc;
        }
        else
        {
            while(IsLChild(*s)) s = s->parent;
            s = s->parent;
        }
        return s;
    }
};


template <typename T> class BinTree
{
    public:
    int _size;//规模
    BinNodePosi<T> _root;//根节点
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

BinTree<T>* secede(BinNodePosi<T> x)//分离子树
{
    FromParentTo(x) = NULL;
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

