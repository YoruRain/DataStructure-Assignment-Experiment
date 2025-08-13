#include<iostream>
using namespace std;

#define MAXLEN 100
typedef int elementType;


typedef struct sQueue
{
	elementType data[MAXLEN];
	int front;
	int rear;
}seqQueue;

void initialQueue(seqQueue& Q)
{
	Q.front = 0;
	Q.rear = 0;
}
                                           
bool queueFull(seqQueue& Q)
{
	if (((Q.rear + 1) % MAXLEN) == Q.front)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool queueEmpty(seqQueue& Q)
{
	if (Q.front == Q.rear)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void enQueue(seqQueue* Q, elementType x)
{
	if (queueFull(*Q))
	{
		cout << "队列已满！" << endl;
	}
	else
	{
		Q->rear = ((Q->rear) + 1) % MAXLEN;
		Q->data[Q->rear] = x;
	}
}
void outQueue(seqQueue* Q)
{
	if (queueEmpty(*Q))
	{
		cout << "空队列！" << endl;
	}
	else
	{
		Q->front = (Q->front + 1) % MAXLEN;
	}
}

int queueCount(seqQueue* Q)
{
	if (queueEmpty(*Q))
	{
		return 0;  //若队列空，返回个数0
	}
	if (queueFull(*Q))
	{
		return MAXLEN - 1;  //若队列满，返回 MAXLEN - 1
	}
	int count = 0;
	int t = Q->front + 1;  //t 指向队列首元素
	while (t % MAXLEN != Q->rear + 1)  //当 t 指向有数组存储的单元时
	{
		count++;  //个数+1
		t++;      //t后移
	}
	return count; //返回个数
}

//int main()
//{
//	seqQueue Q;
//	initialQueue(Q);
//	elementType x[] = { 1, 3, 5, 2, 8, 7, 24, 5 };
//	for (int i = 0; i < 8; i++)
//	{
//		enQueue(&Q, x[i]);
//	}
//	for (int i = Q.front + 1; i % MAXLEN <= Q.rear; i++)
//	{
//		cout << Q.data[i] << " ";
//	}
//	cout << "--Q.front === " << Q.front << " Q.rear === " << Q.rear << endl;
//	cout << queueEmpty(Q) << endl;
//	int n;
//	n = queueCount(&Q);
//	cout << n << endl;
//
//
//	return 0;
//}