#include "BST.h"
/*Splay部分定义内容参考讲义代码*/
template <typename NodePosi> inline //在节点*p与*lc（可能为空）之间建立父（左）子关系
 void attachAsLC( NodePosi lc, NodePosi p ) { p->lc = lc; if ( lc ) lc->parent = p; }
 
template <typename NodePosi> inline //在节点*p与*rc（可能为空）之间建立父（右）子关系
 void attachAsRC( NodePosi p, NodePosi rc ) { p->rc = rc; if ( rc ) rc->parent = p; }
 
template <typename T> class Splay : public BST<T> { //由BST派生的Splay树模板类
protected:
BinNodePosi<T> splay( BinNodePosi<T> v ) //将节点v伸展至根
{
  // v为因最近访问而需伸展的节点位置
    if ( !v ) return NULL; BinNodePosi<T> p; BinNodePosi<T> g; //*v的父亲与祖父
    while ( ( p = v->parent ) && ( g = p->parent ) ) 
    { //自下而上，反复对*v做双层伸展
       BinNodePosi<T> gg = g->parent; //每轮之后*v都以原曾祖父（great-grand parent）为父
    if ( IsLChild( *v ) )
        {
        if ( IsLChild( *p ) ) 
        { // zig-zig
            attachAsLC( p->rc, g ); attachAsLC( v->rc, p );
            attachAsRC( p, g ); attachAsRC( v, p );
        } 
        else 
        { //zig-zag
            attachAsLC( v->rc, p ); attachAsRC( g, v->lc );
            attachAsLC( g, v ); attachAsRC( v, p );
        }
        }
    else
        {
            if ( IsRChild ( *p ) ) 
            { //zag-zag
            attachAsRC( g, p->lc ); attachAsRC( p, v->lc );
            attachAsLC( g, p ); attachAsLC( p, v );
            } 
            else 
            { //zag-zig
            attachAsRC( p, v->lc ); attachAsLC( v->rc, g );
            attachAsRC( v, g ); attachAsLC( p, v );
            }
        }
    if ( !gg ) v->parent = NULL; //若*v原先的曾祖父*gg不存在，则*v现在应为树根
    else //否则，*gg此后应该以*v作为左或右孩子
        ( g == gg->lc ) ? attachAsLC( v, gg ) : attachAsRC( gg, v );
    this->updateHeight( g ); this->updateHeight( p ); this->updateHeight( v );
    }
    if ( p = v->parent ) { //若p非空，则额外再做一次单旋
      if ( IsLChild( *v ) ) { attachAsLC( v->rc, p ); attachAsRC( v, p ); }
    else                  { attachAsRC ( p, v->lc ); attachAsLC ( p, v ); }
    this->updateHeight( p ); this->updateHeight( v );
    }
    v->parent = NULL; return v;
}
public:
BinNodePosi<T>& search( const T& e ) //查找
{
    BinNodePosi<T> p = BST<T>::search( e );
    this->_root=splay(p ? p : this->_hot ); //将最后一个被访问的节点伸展至根
    return this->_root;
}
BinNodePosi<T> insert( const T& e ) //插入
{
    if ( !this->_root ) { this->_size = 1; return this->_root = new BinNode<T>( e ); } //原树为空
    BinNodePosi<T> t = search( e );
    if ( e == t->data ) return t; //目标节点t若存在，伸展至根
    if ( t->data < e ) 
    { //在右侧嫁接
       t->parent = this->_root = new BinNode<T>( e, NULL, t, t->rc ); 
       if ( t->rc ) { t->rc->parent = this->_root; t->rc = NULL; } // rc或为空
    } 
    else 
    { //在左侧嫁接
        t->parent = this->_root = new BinNode<T>( e, NULL, t->lc, t );
      if ( t->lc ) { t->lc->parent = this->_root; t->lc = NULL; } // lc或为空
    }
  this->_size++; this->updateHeightAbove( t ); return this->_root; //更新规模及高度，报告插入成功
}
bool remove( const T& e ) //删除（重写）
{
  if ( !this->_root || ( e != this->search( e )->data ) ) return false; //若目标存在，则伸展至根
    BinNodePosi<T> L = this->_root->lc, R = this->_root->rc; delete this->_root;
    if ( !R ) 
    { //若R空，则
      if ( L ) L->parent = NULL; this->_root = L; //L即是余树
    } 
    else 
    {  //否则
    this->_root = R; 
    R->parent = NULL; 
    this->search( e ); //在R中再次查找e：注定失败，但其中的最小节点必
    if (L) L->parent = this->_root; this->_root->lc = L; //伸展至根（且无左孩子），故可令其以L作为左子树
    }
    if ( --this->_size ) this->updateHeight( this->_root ); 
    return true; //更新规模及树高，报告删除成功
}
    BinNodePosi<T> searchm(const T& e)//找到一个满足key<=e的key最大的（非空）结点
    {
        BinNodePosi<T> &x = BST<T>::search(e);
        BinNodePosi<T> p;
        if(x) 
            p = x;//有key=e的结点，返回该结点
        //没有key=e的结点，返回小于e的最大的结点
        else if(!this->_root)
            p = this->_root;//空树，返回NULL
        else if(this->_hot->data < e) 
            p = this->_hot;
        //_hot>e，返回_hot的前驱
        else
        {
            p = this->_hot->pred();
        }
        this->_root=splay(p ? p : this->_hot );
        if (!p) return p;
        else return this->_root;
    }
};

int main()
{
    int num_of_operation;
    scanf("%d", &num_of_operation);
    Splay<int> splay;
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
                splay.insert(x);
                break;
            case 'B':
                splay.remove(x);
                break;
            case 'C':
                BinNodePosi<int> p = splay.searchm(x);
                if(p) printf("%d\n", p->data);
                else printf("-1\n");
                break;
        }
    }
    return 0;
}