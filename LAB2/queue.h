#include <cstdio>
template<typename T> struct Node
{
    T data;
    Node<T> *pred;
    Node<T> *succ;
    Node() {}
    Node(T e, Node<T> *p = NULL, Node<T> *s = NULL)
        : data(e), pred(p), succ(s) {}
};
template<typename T> class Queue 
{
    private:
    void init() { 
        header = new Node<T>;
        trailer = new Node<T>;
        header->pred = NULL;
        header->succ = trailer;
        trailer->pred = header;
        trailer->succ = NULL;
        _size = 0;    
        }
    int _size;
    Node<T> *header, *trailer;
    public:
    Queue() { init(); }
    int size() { return _size; }
    void enqueue(T newdata)//入队
    {
        Node<T> *cur = new Node<T>(newdata, trailer->pred, trailer);
        trailer->pred->succ = cur;
        trailer->pred = cur;
        _size++;
    }

    T dequeue()//出队
    {
        Node<T> *p = header->succ;
        T temp = p->data;
        header->succ = p->succ;
        p->succ->pred = header;
        _size--;
        delete p;
        return temp;//返回出队data
    }
    T & front() { return header->succ->data; }//队首元素
    bool empty() { return _size == 0; }
};