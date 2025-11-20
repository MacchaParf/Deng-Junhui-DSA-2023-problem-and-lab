#include "BST.h"
/*AVL部分定义内容参考讲义代码*/
#define Balanced( x ) ( stature( ( x ).lc ) == stature( ( x ).rc ) ) //理想平衡条件
#define BalFac( x ) ( stature( ( x ).lc ) - stature( ( x ).rc ) ) //平衡因子
#define AvlBalanced( x ) ( ( -2 < BalFac( x ) ) && ( BalFac( x ) < 2 ) ) // AVL平衡条件

template <typename T> class AVL : public BST<T> //由BST派生AVL树模板类
{
    public:
    BinNodePosi<T> insert( const T& e ) 
    {
    BinNodePosi<T>& x = this->search( e ); if ( x ) return x; //确认目标节点不存在
    x = new BinNode<T>( e, this->_hot ); 
    BinNodePosi<T> xx = x; this->_size++; //创建新节点x
    for ( BinNodePosi<T> g = this->_hot; g; g = g->parent ) //从x之父出发向上，逐层检查各代祖先g
       if ( !AvlBalanced( *g ) ) 
        { //发现g失衡
        if(IsRoot(*g)) 
            this->_root = rotateAt( tallerChild( tallerChild( g ) ) ); //若g为根，则调整后新树根为tallerChild( tallerChild( g ) )
        else if(IsLChild(*g)) 
            g->parent->lc = rotateAt( tallerChild( tallerChild( g ) ) ); //否则，若g为左子，则调整后新树根为tallerChild( tallerChild( g ) )
        else 
            g->parent->rc = rotateAt( tallerChild( tallerChild( g ) ) ); //否则，若g为右子，则调整后新树根为tallerChild( tallerChild( g )
        break; //局部子树复衡后，高度必然复原；其祖先亦必如此，故调整结束
        }
       else //否则（g仍平衡）
          this->updateHeight( g ); //只需更新其高度
    return xx; //返回新节点位置
    }

    bool remove( const T& e ) 
    {
    BinNodePosi<T>& x = this->search( e ); if ( !x ) return false; 
    this->removeAt( x, this->_hot ); this->_size--; 
    for ( BinNodePosi<T> g = this->_hot; g; g = g->parent ) 
    { //从_hot出发向上，逐层检查各代祖先g
        if ( !AvlBalanced( *g ) ) //发现g失衡
        {
        if(IsRoot(*g)) 
            g=this->_root = rotateAt( tallerChild( tallerChild( g ) ) ); //若g为根，则调整后新树根为tallerChild( tallerChild( g ) )
        else if(IsLChild(*g)) 
            g=g->parent->lc = rotateAt( tallerChild( tallerChild( g ) ) ); //否则，若g为左子，则调整后新树根为tallerChild( tallerChild( g ) )
        else 
            g=g->parent->rc = rotateAt( tallerChild( tallerChild( g ) ) ); //否则，若g为右子，则调整后新树根为tallerChild( tallerChild( g )
        }
        this->updateHeight( g ); 
    }
    return true; //删除成功
    }

    BinNodePosi<T> connect34 (BinNodePosi<T> a, BinNodePosi<T> b, BinNodePosi<T> c,BinNodePosi<T> T0, BinNodePosi<T> T1, BinNodePosi<T> T2, BinNodePosi<T> T3) 
    {
    a->lc = T0; if ( T0 ) T0->parent = a;
    a->rc = T1; if ( T1 ) T1->parent = a; this->updateHeight ( a );
    c->lc = T2; if ( T2 ) T2->parent = c;
    c->rc = T3; if ( T3 ) T3->parent = c; this->updateHeight ( c );
    b->lc = a; a->parent = b;
    b->rc = c; c->parent = b; this->updateHeight ( b );
    return b; //该子树新的根节点
    }

    BinNodePosi<T> rotateAt ( BinNodePosi<T> v ) 
    { //v为非空孙辈节点
    BinNodePosi<T> p = v->parent; BinNodePosi<T> g = p->parent; //视v、p和g相对位置分四种情况
    if ( IsLChild ( *p ) ) /* zig */
        if ( IsLChild ( *v ) ) { /* zig-zig */
          p->parent = g->parent; //向上联接
        return connect34 ( v, p, g, v->lc, v->rc, p->rc, g->rc );
        } 
        else { /* zig-zag */
          v->parent = g->parent; //向上联接
        return connect34 ( p, v, g, p->lc, v->lc, v->rc, g->rc );
        }
    else /* zag */
        if ( IsRChild ( *v ) ) { /* zag-zag */
          p->parent = g->parent; //向上联接
        return connect34 ( g, p, v, g->lc, p->lc, v->lc, v->rc );
        } 
        else { /* zag-zig */
          v->parent = g->parent; //向上联接
        return connect34 ( g, v, p, g->lc, v->lc, v->rc, p->rc );
        }
    }

    BinNodePosi<T> searchm(const T& e)//找到一个满足key<=e的key最大的（非空）结点
    {
        BinNodePosi<T> &x = this->search(e);
        if(x) 
            return x;//有key=e的结点，返回该结点
        //没有key=e的结点，返回小于e的最大的结点
        if(!this->_root) 
            return this->_root;//空树，返回NULL
        if(this->_hot->data < e) 
            return this->_hot;
        //_hot>e，返回_hot的前驱
        else
        {
            BinNodePosi<T> p = this->_hot->pred();
            return p;
        }
    } 
};

int main()
{
    int num_of_operation;
    scanf("%d", &num_of_operation);
    AVL<int> avl;
    /*
    A x  插入一个 key 为 x 的结点
　　 B x  删除一个 key 为 x 的结点
　　 C x  找到一个满足 key <= x 的 key 最大的结点
    */
    for(int i=0;i<num_of_operation;i++)
    {
        char operation;
        int x;
        scanf(" %c %d", &operation, &x);
        switch(operation)
        {
            case 'A':
                avl.insert(x);
                break;
            case 'B':
                avl.remove(x);
                break;
            case 'C':
                BinNodePosi<int> p = avl.searchm(x);
                if(p) printf("%d\n", p->data);
                else printf("-1\n");
                break;
        }
    }
    return 0;
}