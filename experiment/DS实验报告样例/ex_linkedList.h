#include<iostream>
using namespace std;
struct slNode
{
    int data;
    struct slNode *next;
};
typedef struct slNode node, *linkList;

//输出单链表
void show(node *L)
{
    node *p = L->next;
    if(p == NULL)
    {
        cout << "空链表";
    }
    else
    {
        while(p != NULL)
        {
            cout << p->data << " ";
            p = p->next;
        }
    }
    cout << endl;
}

//初始化
void initialList(node * &L)
{
    L = new node;     //产生头结点
    L->next = NULL;   //设置后继指针为空
}
//尾插法建表
void creatList(node * &L)
{
    int x, n;
    node *u, *R;
    L = new node;
    R = L;
    cout << "输入单链表长度：";
    cin >> n;
    if(n > 0)
    {
        cout << "输入单链表数据：";
        while(n > 0)
        {
            cin >> x;
            u = new node;
            u->data = x;
            u->next = NULL;
            R->next = u;
            R = u;
            n--;
        }
    }
    else
    {
        initialList(L);
        cout << "该单链表为空表" << endl;
    }
}

//遍历循环
void Traverse(node * &p, int i)             // node * &p
{
    int k = 0;
    while(k != i-1 && p != NULL)
    {
        p = p->next;
        k++;
    }
    //cout << p->data << endl;
}

//在第i个结点位置插入值为x的结点
void listInsert(node *L, int i, int x)
{
    node *p = L;
    node *S;
    Traverse(p, i);
    /*int k = 0;
    while(k != i-1 && p != NULL)
    {
        p = p->next;
        k++;
    }*/
    if(p == NULL)
        cout << "插入位置错误！";
    else
    {
        S = new node;
        S->data = x;
        S->next = p->next;
        p->next = S;
        show(L);
    }
}
//删除单链表中第i个元素结点
void listDelete(node *L, int i)
{
    node *u, *p;
    p = L;
    Traverse(p, i);
    /*int j = 0;
    while(j != i-1 && p != NULL)
    {
        p = p->next;
        j++;
    }*/
    if(p == NULL || p->next == NULL)
        cout << "删除位置错误！";
    else
    {
        u = p->next;
        p->next = u->next;
        delete u;
        show(L);
    }

}
//在一个递增有序的单链表L中插入一个值为x的元素，并保持其递增有序特性
void incListInsert(linkList &L, int x)
{
    node *u;
    node *p = L;   //p指向头结点（头指针）
    while(p->next != NULL && p->next->data < x)
    {
        p = p->next;
    }
    u = new node;
    u->data = x;
    u->next = p->next;
    p->next = u;
    show(L);
}
//将单链表Ｌ中的奇数项和偶数项（元素值）结点分别放入新的单链表中
void listSeparate(linkList &L)
{
    linkList L1, L2;
    initialList(L1);
    initialList(L2);
    node *u, *p1, *p2;
    node *p = L->next;
    p1 = L1;
    p2 = L2;
    while(p != NULL)
    {
        if(p->data % 2 != 0)
        {
            u = new node;
            u->data = p->data;
            u->next = NULL;
            p1->next = u;
            p1 = u;
        }
        else
        {
            u = new node;
            u->data = p->data;
            u->next = NULL;
            p2->next = u;
            p2 = u;
        }
        p = p->next;
    }
    cout << "L :";
    show(L);
    cout << "L1:";
    show(L1);
    delete L1;
    cout << "L2:";
    show(L2);
    delete L2;
}
//求两个递增有序单链表L1和L2中的公共元素，放入新的单链表L3中
void listCommon(linkList &L1, linkList &L2)
{
    linkList L3;
    initialList(L3);
    node *u, *p1, *p2, *p3;
    p1 = L1->next;
    p2 = L2->next;
    p3 = L3;
    while(p1 != NULL && p2 != NULL)
    {
        if(p1->data == p2->data)
        {
            u = new node;
            u->data = p1->data;
            u->next = NULL;
            p3->next = u;
            p3 = u;

            p1 = p1->next;
            p2 = p2->next;
        }
        else if(p1->data > p2->data)
            p2 = p2->next;
        else
            p1 = p1->next;

    }
    cout << "L3:";
    show(L3);
    delete L3;
}
//删除递增有序单链表中的重复元素
void incListDelete(linkList &L)
{
    node *p, *q;
    p = L->next;
    q = L->next->next;
    while(q != NULL)
    {
        if(p->data == q->data)
        {
            q = q->next;
            p->next = q;

        }
        else
        {
            p = p->next;
            q = q->next;
        }
    }
    cout << "L:";
    show(L);
    delete L;
}
//合并递增有序单链表L1、L2
void listUnite(linkList &L1, linkList &L2)
{
    node *p, *q;
    p = L1;
    q = L2;
    while(p->next != NULL)
    {
        p = p->next;
    }
    p->next = q->next;
    delete L2;
    cout << endl;
    cout << "合并后的L1：";
    show(L1);
    delete L1;
}


/*     傻了⊙▃⊙ 写了个bug制造器
void show(node *L)
{
    int len;
    node *p = L->next;
    len = listLength(L);
    while(len > 0)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}
*/






