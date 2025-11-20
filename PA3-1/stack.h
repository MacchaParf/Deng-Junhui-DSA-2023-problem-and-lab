#include <cstdio>

template <typename T> struct stackNode
{
    T data;
    stackNode<T> *next;
    stackNode() {}
    stackNode(T e, stackNode<T> *n = NULL)
        : data(e), next(n) {}
};

template <typename T> class stack
{
private:
    void init() { 
        header = new stackNode<T>;
        trailer = new stackNode<T>;
        header->next = trailer;
        trailer->next = NULL;
        _size = 0;    
        }
    int _size;
    stackNode<T> *header, *trailer;
public:
    stack() { init(); }
    int size() { return _size; }
    void push(T newdata)//入栈
    {
        stackNode<T> *cur = new stackNode<T>(newdata, trailer->next);
        trailer->next = cur;
        _size++;
    }

    T pop()//出栈
    {
        stackNode<T> *p = trailer->next;
        T temp = p->data;
        trailer->next = p->next;
        _size--;
        delete p;
        return temp;//返回出栈data
    }
    T & top() { return trailer->next->data; }//栈顶元素
    bool empty() { return _size == 0; }
};