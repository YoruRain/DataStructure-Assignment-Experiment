#include<iostream>
using namespace std;

typedef int elementType;

typedef struct lnode
{
	elementType data;
	struct lnode* next;
}node;

typedef struct
{
	node* rear;  //队尾指针
}linkedQueue;

void initQueue(linkedQueue& Q)
{
	Q.rear = new node;     //创建头结点
	Q.rear->next = Q.rear; //头结点的 next 指针指向自身
}

bool queueEmpty(linkedQueue& Q)
{
	return (Q.rear->next == Q.rear);  //若头指针的 next 指针指向自身，则队列为空
}

void enQueue(linkedQueue& Q, elementType x)
{

	node* p = new node;     //创建新结点 p
	p->data = x;            //并赋值
	p->next = Q.rear->next; //p 的 next 指针指向首元素结点
	Q.rear->next = p;       //将队尾指针与 p 相连
	Q.rear = p;             //更新队尾指针
}

void outQueue(linkedQueue& Q, elementType& x)
{
	if (queueEmpty(Q))
	{
		cout << "队列为空，无法进行出队操作！" << endl;
		return;
	}
	else
	{
		x = Q.rear->next->data;  //取出队头元素值至变量 x
		node* u = Q.rear->next;  //u 指向首元素结点
		Q.rear->next = u->next;  //更新队尾指针
		delete u;                //删除原首元素结点，释放内存
	}
}

void queueFront(linkedQueue& Q, elementType& x)
{
	if (queueEmpty(Q))
	{
		cout << "队列为空，无法进行取队头操作！" << endl;
		return;
	}
	else
	{
		x = Q.rear->next->data;  //取出队头元素至变量 x
	}
}

//int main()
//{
//	linkedQueue Q;
//	initQueue(Q);
//	elementType t[] = { 1, 3, 2, 5, 7 };
//	for (int i = 0; i < 5; i++)
//	{
//		enQueue(Q, t[i]);
//	}
//	int n;
//	outQueue(Q, n);
//	node* u = Q.rear->next->next;
//	while (u != Q.rear->next)
//	{
//		cout << u->data << " " ;
//		u = u->next;
//	}
//	return 0;
//}