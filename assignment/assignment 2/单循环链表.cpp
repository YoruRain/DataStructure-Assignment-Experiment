//单循环链表定义及常用算法
#include<iostream>
using namespace std;

typedef int elementType;

typedef struct scNode
{
	elementType    data;
	struct scNode* next;
}node;

//初始化单循环链表
void initialList(node*& L)
{
	L = new node;
	L->next = L;
}

//求表长度
int listLength(node* L)
{
	node* p;
	int i;
	i = 0;
	p = L->next;
	while (p != L)
	{
		i++;
		p = p->next;
	}
	return i;
}

//按序号取元素
void getElement(node* L, int i, node*& p)
{
	int j;
	//node *p;
	p = L->next;
	j = 1;
	while (j != i && p != L)
	{
		j++;
		p = p->next;
	}
	if (p == L)
	{
		p = NULL;
	}
}

//按元素值查找元素
void listLocate(node* L, elementType x, node*& p, int& m)
{
	m = 0;
	p = L->next;
	while (p != L)
	{
		m++;
		if (p->data == x)
			break;
		else
			p = p->next;
	}
	if (p == L)
	{
		m = 0;
		p = NULL;
	}
}

//插入元素
bool listInsert(node* L, int i, elementType x)
{
	int j = 0;
	node* p, * s;
	p = L;
	while (j != i - 1 && p->next != L)
	{
		j++;
		p = p->next;
	}
	if (p->next == L && j != i - 1)   //p->next==L，j==i-1时，插入位置仍合法，结点查到最后
		return false;
	else
	{
		s = new node;
		s->data = x;

		s->next = p->next;
		p->next = s;

		return true;
	}
}

//删除元素
bool listDelete(node* L, int i)
{
	int j = 0;
	node* p, * u;
	p = L;
	while (j != i - 1 && p->next != L)
	{
		j++;
		p = p->next;
	}
	if (p->next == L)
		return false;    //删除位置 i 超出范围，删除失败，返回false
	else
	{    //此时，j==i-1，p指向ai-1结点，p->next指要删除的目标结点ai
		u = p->next;
		p->next = u->next;  //跨过目标结点，或p->next=p->next->next;
		delete u;
		return true;
	}
}

//头插法交互创建单循环链表
void createSCLLH(node*& L)
{
	node* p;
	elementType x;

	L = new node;
	L->next = L;     //形成循环

	cout << "请输入元素数据（整数，-9999退出）:" << endl;
	cout << "x=";
	cin >> x;
	while (x != -9999)
	{
		p = new node;  //动态申请内存，产生新节点
		p->data = x;  //写入元素数据

		p->next = L->next;     //头插接入结点
		L->next = p;

		cout << "x=";
		cin >> x;
	}
}

//随机数头插法创建链表开始------------------------------------------------------------------
//5随机数头插法创建
void rndCList(node*& L)
{
	int i;
	int n, m;
	node* p;

	L = new node;  //产生头节点，动态的在heap上申请内存，存放一个节点（头结点）
	L->next = L;   //形成循环

	cout << "请输入要产生的随机数个数，n=";
	cin >> n;

	cout << "请输入控制随机数大小参数，比如100以内数，请输入100，m=";
	cin >> m;

	srand((unsigned)time(NULL));	//产生随机数种子
	//srand((unsigned)GetTickCount());	//产生随机数种子
	for (i = 0;i < n;i++)
	{
		p = new node;
		p->data = rand() % m;     //随机数写入结点

		p->next = L->next;      //头插接入新结点
		L->next = p;
	}
	cout << endl;
}
//随机数头插法创建链表结束------------------------------------------------------------------


//尾插法交互创建单循环链表
void createSCLLR(node*& L)
{
	node* p, * R;
	elementType x;

	L = new node;
	L->next = L;     //形成循环
	R = L;           //置尾指针

	cout << "请输入元素数据（整数，-9999退出）:" << endl;
	cout << "x=";
	cin >> x;
	while (x != -9999)
	{
		p = new node;  //动态申请内存，产生新节点
		p->data = x;  //写入元素数据

		R->next = p;     //尾插接入结点
		R = p;

		cout << "x=";
		cin >> x;
	}
	R->next = L;     //形成循环
}


//销毁单循环链表
void destroyList(node*& L)
{
	node* p, * u;
	p = L->next;
	while (p != L)
	{
		u = p;
		p = p->next;
		delete u;
	}
	delete L;
	L = NULL;
}


//打印单循环链表
void printList(node*& L)
{
	node* p;
	//cout<<"当前表长度为："<<listLength(L)<<endl;
	cout << "当前表中元素：" << endl;
	p = L->next;
	while (p != L)
	{
		cout << p->data << "  ";
		p = p->next;
	}
	cout << endl;
}

void unionIncreasingSet(node* A, node* B)
{
	if (B->next == B)
	{
		return;  //若 B 为空表，则二者并集为 A，直接返回
	}
	if (A->next == A)
	{
		A = B;
		return;  //若 A 为空表，则二者并集为 B，直接将 A 赋值 B 后返回
	}
	node* pa = A;  //pa 指向 A 表头结点
	node* pb = B->next;  //pb 指向 B 表首元素
	node* s;
	while (pa->next != A && pb != B)  //pa 未指向尾结点且 B 表未遍历结束时
	{
		//遍历 B 表，找到首个比 A 表的第 i 个元素大、又比第 (i + 1) 个元素小的元素结点
		if (pa->next->data > pb->data)  
		{
			s = new node;
			s->data = pb->data;
			s->next = pa->next;  
			pa->next = s;   //申请新结点，存入 pb 结点的数据，插入 A 表中
			pb = pb->next;  //pb 后移
		}
		if (pa->next->data == pb->data)
		{
			pb = pb->next;  //若 A、B 中有重复元素，由集合的互异性，pb 直接后移
		}
		pa = pa->next;      //每次循环，pa 后移
	}
	//退出循环情况1：B 表遍历结束，此时 A 表即为两集合并集
	//退出循环情况2：A 表遍历至尾结点，此时将 B 表内剩余元素直接尾插至 A 表内即可
	if (pa->next == A)
	{
		while (pb != B)  //B 表未遍历结束时
		{
			if (pb->next == B)  //若 pb 指向 B 表尾结点
			{
				s = new node;
				s->data = pb->data;
				pa->next = s;
				s->next = A;
				return;  //创建新结点，存入 B 表尾结点数据，尾插至 A 表后建立链表循环，然后返回
			}
			else  //pb 尚未指向尾结点
			{
				s = new node;
				s->data = pb->data;
				s->next = A;
				pa->next = s;
				pa = s;         //创建新结点，存入 pb 结点的数据，尾插至 A 表
				pb = pb->next;  //pb 后移
			}
		}

	}
}
//时间复杂度分析：算法只需遍历完 B 表即可，故时间复杂度为O(|B|)

//int main()
//{
//	
//		node* A;
//	node* B;
//	initialList(A);
//	initialList(B);
//	node* Ra = A;
//	node* pa;
//	elementType ele[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 20};
//	for (int i = 0; i < 10; i++)
//	{
//		pa = new node;
//		pa->data = ele[i];
//		Ra->next = pa;
//		Ra = pa;
//	}
//	Ra->next = A;
//
//	node* Rb = B;
//	node* pb;
//	elementType ele2[] = { 0, 3, 5, 8, 12, 15, 16, 18 };
//	for (int i = 0; i < 8; i++)
//	{
//		pb = new node;
//		pb->data = ele2[i];
//		Rb->next = pb;
//		Rb = pb;
//	}
//	Rb->next = B;
//
//	printList(A);
//	printList(B);
//
//	unionIncreasingSet(A, B);
//	printList(A);
//	printList(B);
//	return 0;
//
//}