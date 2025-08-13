#pragma once
#include<iostream>
using namespace std;

typedef int elementType;

//定义单链表
typedef struct LNode
{
	elementType data;
	struct LNode* next;
} node, * linkedList;

//单链表初始化
void initialList(node*& L)
{
	L = new node;
	L->next = NULL;
}

//求链表长度
int listLength(node* L)
{
	int len = 0;
	node* p = L->next;
	while (L != NULL)
	{
		p = p->next;
		len++;
	}
	return len;
}

//销毁链表
void destroyList(node*& L)
{
	node* p = L, * t;
	while (p)
	{
		t = p->next;
		delete p;
		p = t;
	}
	L = NULL;
}

void printList(node* L)
{
	node* p = L->next;
	while (p)
	{
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

//随机数头插法创建单链表
void rndCList(node*& L, int n, int m)
{
	L = new node;  //产生头节点，申请内存，存放头结点
	L->next = NULL;  //头结点的指针域为空

	srand((unsigned)time(NULL));	//产生随机数种子
	for (int i = 0;i < n;i++)
	{
		node* p = new node;
		p->data = rand() % m;     //随机数写入结点
		p->next = L->next;      //头插接入新结点
		L->next = p;
	}
	cout << endl;
}

//利用尾插法从数组中导入数据至链表中
void listInput(node* L, int a[], int n)
{
	node* R = L;  //设置尾指针
	for (int i = 0; i < n; i++)
	{
		node* S = new node;
		S->data = a[i];
		R->next = S;
		R = S;
	}
	R->next = NULL;
}

//在第i个结点位置插入值为x的结点
bool listInsert(node* L, int i, elementType x)
{
	node* p = L;  //p指向头结点
	node* S;
	int k = 0;    //计数器
	while (k != i - 1 && p != NULL)  //搜索第(i - 1)个结点
	{
		p = p->next;
		k++;
	}

	if (p == NULL)  //若p为空指针，说明插入位置有误
	{
		cout << "插入位置有误，插入失败！" << endl;
		return false;
	}
	else
	{
		//跳出循环后，p为指向第(i - 1)个结点的指针
		S = new node;      //动态分配内存，申请结点
		S->data = x;
		S->next = p->next;
		p->next = S;       //将新结点连接到链表上
	}
	return true;  //插入成功
}

bool listDelete(node* L, int i)
{
	node* u;
	node* p = L;  //指向头结点
	int k = 0;
	while (k != i - 1 && p != NULL)  //搜索第(i - 1)个结点
	{
		p = p->next;
		k++;
	}
	if (p == NULL || p->next == NULL)
	{
		cout << "删除位置有误，删除失败！" << endl;
		return false;
	}
	else
	{
		//此时，p指向第(i - 1)个结点
		u = p->next;        //u指向待删除结点
		p->next = u->next;  //绕过待删除结点
		delete u;           //释放内存
		return true;        //删除成功
	}
}

//在一个递增有序的单链表L中插入一个值为x的元素，并保持其递增有序特性
void insertIncrsList(node* L, elementType x)
{
	node* p = L;        //p指向头结点
	node* S = new node; //申请新结点
	S->data = x;        //将数据存入结点中
	if (x <= p->next->data)  //若x小于等于链表的首元素
	{
		S->next = p->next;
		p->next = S;      //则将S插入至链表首元素位置处
		return;
	}
	p = p->next;  //若x大于首元素，则将p指向链表首元素
	while (p->next != NULL && x >= p->next->data)
	{
		p = p->next;  //当x大于p的next指针指向的元素时，p后移
	}
	//跳出循环后，p指向最后一个数据小于x的结点

	if (p->next != NULL)  //当p的下一个结点不为空，即p指向链表中间位置时
	{
		S->next = p->next;
		p->next = S;
	}
	else  //否则p指向链表尾结点
	{
		p->next = S;
		S->next = NULL;  //将S的next指针置空
	}
}

//将单链表Ｌ中的奇数项和偶数项结点分解开
void divideList(node* L, node* oL, node* eL)
{
	if (L->next == NULL)
	{
		return;  //若L为空链表，直接返回
	}
	node* p = L->next;  //指向首元素
	int k = 1;    //记录p指向元素的项

	node* R1 = oL, * R2 = eL;  //分别设置用于存放奇偶数项链表的尾指针
	node* S;
	while (p)  //当p不指向空，即指向链表中的结点时
	{
		S = new node;        //申请新结点，分配空间
		S->data = p->data;  //存入当前p指针的数据
		if (k % 2)  //当k为奇数时
		{
			R1->next = S;      //使尾结点的next指针指向新结点
			R1 = S;            //更新尾指针
		}
		else  //否则，当k为偶数时，进行类似操作
		{
			R2->next = S;
			R2 = S;
		}
		k++;
		p = p->next;  //每次存入新结点后，计数器+1，p指针后移
	}
	R1->next = NULL;
	R2->next = NULL;

	cout << "原表元素为：";
	printList(L);
	cout << endl;
	cout << "奇数项表元素为：";
	printList(oL);
	cout << "偶数项表元素为：";
	printList(eL);
}

//求两个递增有序单链表L1和L2中的公共元素
bool intersectList(node* L1, node* L2, node* L3)
{
	if (L1->next == NULL || L2->next == NULL)
	{
		cout << "两链表中存在空表，无公共元素！" << endl;
		return 0;
	}
	node* p1 = L1->next;
	node* p2 = L2->next;
	node* S;
	node* R = L3;  //设置L3的尾指针
	while (p1 != NULL && p2 != NULL)  //遍历两链表
	{
		if (p1->data == p2->data)  //两指针指向元素相等
		{
			S = new node;       //申请新结点
			S->data = p1->data; //存入p1或p2的数据
			R->next = S;        //使尾指针的next指针指向新结点
			R = S;              //修改尾指针
			p1 = p1->next;
			p2 = p2->next;
		}
		else if (p1->data > p2->data)  //若p1指向元素较大时
		{
			p2 = p2->next;  //p2指针后移
		}
		else if (p1->data < p2->data)  //若p2指向元素较大时
		{
			p1 = p1->next;  //p1指针后移
		}
	}  //当有一表遍历完时，两表内的公共元素已搜索完毕
	R->next = NULL;
	if (L3->next == NULL)
	{
		cout << "两表中无公共元素！" << endl;
		return 0;
	}

	return 1;  //两表中存在公共元素
}

//删除递增有序单链表中的重复元素
void delRepeatedElem(node* L)
{
	node* p = L->next;
	while (p->next != NULL)  //遍历至链表倒数第二个元素
	{
		if (p->data == p->next->data)
		{
			node* u = p->next;
			p->next = u->next;
			delete u;
		}
		else
		{
			p = p->next;
		}
	}
}

//就地合并递增有序单链表L1、L2
void unionList(node* L1, node* L2)
{
	if (L1->next == NULL)
	{
		L1->next = L2->next;  //若L1为空表，则直接将L2所有元素连接至L1即可
		delete L2;            //删除L2头结点
	}
	else
	{
		node* p1 = L1->next;
		node* p2 = L2->next;
		node* pre = L1;  //指向p1的前一个结点，便于后续插入操作
		while (p1 != NULL && p2 != NULL)
		{
			if (p1->data == p2->data)
			{
				pre->next = p1;  //pre指针后移
				pre = p1;
				p1 = p1->next;   //p1指针后移
				node* u = p2;
				p2 = p2->next;
				delete u;        //删除多余结点
			}
			else if (p1->data < p2->data)
			{
				pre = p1;
				p1 = p1->next;
			}
			else
			{
				int t = p2->data;
				p2->data = p1->data;
				p1->data = t;
				pre->next = p2;
				pre = p2;
				p2 = p2->next;
			}
		}
		if (p2 != NULL)
		{
			pre->next = p2;
		}
		delete L2;
	}
}

//就地合并递增有序单链表L1、L2
void mergeList(node* L1, node* L2)
{
	node* p1 = L1->next, * p2 = L2->next, * pre = L1;
	while (p1 != NULL && p2 != NULL)  //遍历两链表，直至其中一表遍历完
	{
		if (p1->data < p2->data)  //若p1指向数据小于p2指向数据
		{
			pre = p1;      //pre指向p1
			p1 = p1->next; //p1后移
		}
		else if (p1->data == p2->data)  //若p1与p2指向元素相等
		{
			pre = p1;      //pre指向p1
			p1 = p1->next; //p1后移
			node* u = p2;
			p2 = p2->next; //p2后移
			delete u;      //删除p2的重复结点

		}
		else  //p1指向数据大于p2指向数据
		{
			pre->next = p2;  //pre的next指针指向p2
			p2 = p2->next;   //p2后移
			pre = pre->next; //pre指向原p2结点
			pre->next = p1;  //pre的next指针修改为p1
		}
	}
	if (p2 != NULL)
	{
		pre->next = p2;  //若L1先遍历完，则将L2内剩余元素直接加入L1表中
	}
	delete L2;  //删除L2头结点
	//return L1;
}

