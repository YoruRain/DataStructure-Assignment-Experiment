#pragma once
#include<iostream>
using namespace std;

#define MAXLEN 100  //定义顺序表的最大容量
typedef int elementType;  //定义数据元素的数据类型

//定义顺序表结构
typedef struct sList
{
	elementType data[MAXLEN];
	int listLen;  //顺序表长度
}seqList;

//初始化表
void initialList(seqList& L)
{
	L.listLen = 0;
}


//求表长度
int listLength(seqList L)
{
	return L.listLen;
}

//打印表内数据
void printList(seqList& L)
{
	for (int i = 0;i < L.listLen; i++)
		cout << L.data[i] << "  ";
	cout << endl;
}

//在表内在第 i 个结点位置插入值为 x 的结点
bool insertList(seqList& L, int i, elementType x)
{
	if (L.listLen == MAXLEN)
	{
		cout << "当前顺序表已满，插入失败！" << endl;
		return 0;
	}
	else if (i > L.listLen + 1 || i <= 0)
	{
		cout << "插入位置有误，插入失败！" << endl;
		return 0;
	}
	else
	{
		for (int j = L.listLen - 1; j >= i - 1; j--)
		{
			L.data[j + 1] = L.data[j];  //元素后移
		}
		L.data[i - 1] = x;  //插入新结点
		L.listLen++;  //表长+1
		return 1;
		//cout << "成功将数据 " << x << " 插入至表内第 " << i << " 个结点位置中。" << endl;
	}
}

//删除顺序表中第 i 个元素结点（并用参数 x 记录所删除的元素）
bool listDelete(seqList& L, int i, elementType& x)
{
	if (L.listLen == 0)
	{
		cout << "表空，删除失败！" << endl;
		return 0;
	}
	else if (i < 1 || i > L.listLen)
	{
		cout << "删除序号非法，删除失败！" << endl;
		return 0;
	}
	else
	{
		x = L.data[i - 1];  //参数 x 记录删除元素数据
		for (int j = i; j < L.listLen; j++)
		{
			L.data[j - 1] = L.data[j];  //循环前移表元素
		}
		L.listLen--;

		return 1;
	}
}

//在一个递增有序的顺序表L中插入一个值为x的元素，并保持其递增有序特性
bool increasingListInsert(seqList& L, elementType x)
{
	if (L.listLen == MAXLEN)
	{
		cout << "当前顺序表已满，插入失败！" << endl;
		return 0;
	}
	int i = L.listLen - 1;  //i为表中最后一个元素下标
	while (x <= L.data[i])  //当 x 小于等于下标 i 指向的元素时
	{
		L.data[i + 1] = L.data[i];  //将元素后移
		i--;  //i - 1，进行前一个元素与 x 的大小判断
	}
	L.data[i + 1] = x;  //若 x 大于下标 i 所指向元素，将 x 存入 i 的后一个空结点中
	L.listLen++;  //表长+1
	return 1;
	//cout << "插入成功！" << endl;
}

//将顺序表Ｌ中的奇数项和偶数项结点分解开,并打印新、旧表元素
void divideList(seqList& L, seqList& oL, seqList& eL)
{
	for (int i = 0; i < L.listLen; i++)
	{
		if ((i + 1) % 2)  //当项数为奇数时
		{
			insertList(oL, oL.listLen + 1, L.data[i]);  //将该项元素尾插至奇数项顺序表中
		}
		else
		{
			insertList(eL, eL.listLen + 1, L.data[i]);  //否则尾插至偶数项顺序表中
		}
	}

	cout << "原表元素为：";
	printList(L);
	cout << endl;
	cout << "奇数项表元素为：";
	printList(oL);
	cout << "偶数项表元素为：";
	printList(eL);
}

//求两个递增有序顺序表L1和L2中的公共元素，放入新的顺序表L3中
bool intersectList(seqList& L1, seqList& L2, seqList& L3)
{
	if (L1.listLen == 0 || L2.listLen == 0)
	{
		cout << "两表中存在空表，无公共元素！" << endl;
		return 0;
	}
	else
	{
		int i1 = 0, i2 = 0;  //设置两指针分别指向两表的首元素
		while (i1 < L1.listLen && i2 < L2.listLen)  //当两表均为遍历完时进行循环
		{
			if (L1.data[i1] == L2.data[i2])
			{
				insertList(L3, L3.listLen + 1, L1.data[i1]);  //当两指针指向结点的元素相等时，将该元素尾插至 L3 表中
				i1++;
				i2++;  //并将两指针后移
			}
			else if (L1.data[i1] > L2.data[i2])
			{
				i2++;  //若 i1 指向的元素大于 i2 元素，说明在 i2 之后仍可能存在与 i1 指向元素相同的元素，故将 i2 指针后移
			}
			else if (L1.data[i1] < L2.data[i2])
			{
				i1++;  //当 i2 指向的元素大于 i1 元素时，做类似操作
			}
		}
	}  //当有一表遍历完时，说明两表内所有公共元素已搜索完毕

	if (L3.listLen == 0)
	{
		cout << "两表中无公共元素！" << endl;
		return 0;
	}
	return 1;
}

//删除递增有序顺序表中的重复元素，并统计移动元素次数
void DelRepeatedElem(seqList& L, int& count)
{
	if (L.listLen < 2)
	{
		count = 0;
		return;  //当表长小于2时，无需删除，直接返回，次数为0
	}
	int i = 0;
	while (i < L.listLen - 1)  //只需遍历至第 (listLen - 1) 个数据，即最后一次为第 (listLen - 1) 与第 listLen 个数据进行比较
	{

		if (L.data[i] == L.data[i + 1])  //数组下标为 i 与 (i + 1) 的数据进行比较
		{
			elementType x;
			listDelete(L, i + 1, x);  //二者相同时，删除表内序号 i + 1，即数组下标 i 的数据
			count++;  //每删除一次，次数+1
		}
		else
		{
			i++;
		}
	}
}

//求 A、B 两表的并集，并存入 C 表中
void unionList(seqList& L1, seqList& L2, seqList& L3)
{
	//当有其中一表为空时，两表的并集即为另外一表
	if (L1.listLen == 0)
	{
		L3 = L2;
		return;
	}
	else if (L2.listLen == 0)
	{
		L3 = L1;
		return;
	}
	else  //当两表均不为空时
	{
		int i1 = 0, i2 = 0;
		while (i1 < L1.listLen && i2 < L2.listLen)  //当两表均未遍历完时
		{
			if (L1.data[i1] < L2.data[i2])  //若 i1 指向的元素小于 i2 指向的元素
			{
				insertList(L3, L3.listLen + 1, L1.data[i1]);   //将 i1 指向的元素尾插至 L3 表中
				i1++;  //并使 i1 指针后移
			}
			else if (L1.data[i1] > L2.data[i2])  //当 i2 指向的元素小于 i1 指向的元素时，进行类似操作
			{
				insertList(L3, L3.listLen + 1, L2.data[i2]);
				i2++;
			}
			else if (L1.data[i1] == L2.data[i2])  //当两指针指向的元素相等时
			{
				insertList(L3, L3.listLen + 1, L1.data[i1]);  //将其一指针指向的元素尾插至 L3 表中
				i1++;
				i2++;  //并同时后移两指针
			}
		}
		while (i1 < L1.listLen)  //当 L2 遍历完毕而 L1 未遍历完毕时，将 L1 表内剩余元素全部插入至 L3 中
		{
			insertList(L3, L3.listLen + 1, L1.data[i1]);
			i1++;
		}

		while (i2 < L2.listLen)  //当 L1 遍历完毕而 L2 未遍历完毕时，同理
		{
			insertList(L3, L3.listLen + 1, L2.data[i2]);
			i2++;
		}
	}
}

//求两表补集
void supList(seqList& A, seqList& B)
{
	int ia = 0, ib = 0;  //ia, ib 分别指示A, B 表中元素的数组下标
	while (ia < A.listLen && ib < B.listLen)
	{
		if (A.data[ia] < B.data[ib])
		{
			ia++;  //ia 下标元素小于 ib 下标元素时，说明ia 下标元素小于 ib 下标元素之后的所有元素，故ia++
		}
		if (A.data[ia] > B.data[ib])
		{
			ib++;  //ia 下标元素大于 ib 下标元素时，在 ib 下标元素之后可能存在元素使得数据与 ia 的相等，故ib++
		}
		else
		{
			elementType x;
			listDelete(A, ia + 1, x);  //若两表内有相同元素，删除 A 表内下标为 ia 的元素
		}
	}
}

//（递增有序）判断前表是否为后表的子集
bool isSubset(seqList& L1, seqList& L2)
{
	if (L1.listLen > L2.listLen)
	{
		return false;  //当 L1 表长大于 L2 表长时，L1 必不是 L2 的子集，故直接返回 false
	}
	int i1 = 0, i2 = 0;  //设置两指针分别指向两表的首元素

	//{ 5,7,11,15,19,20 }
	//{1,2,3,4,5,6,7,8,9,10}
	while (i1 < L1.listLen && i2 < L2.listLen)  //遍历 L1 表内元素
	{
		if (L1.data[i1] < L2.data[i2])
		{
			return false;  //当 i1 指向的元素小于 i2 指向的元素时，说明 i1 元素也将小于 i2 之后的所有元素
			//又在 i2 之前不存在与之相等的元素，故当前 i1 指向的元素在 L2 中不存在，即 L1 不是 L2 子集
		}
		else if (L1.data[i1] > L2.data[i2])
		{
			i2++;  //当 i1 指向的元素大于 i2 指向元素，说明在 i2 后仍可能存在与之相等的元素，故将 i2 后移
		}
		else if (L1.data[i1] == L2.data[i2])
		{
			i1++;
			i2++;  //当两指针指向元素相等时，同时将两指针后移
		}
	}

	if (i1 < L1.listLen)
	{
		return false;  //跳出循环后，若 L1 未遍历完，说明 i1 指向的元素不在 L2 中，即 L1 不是 L2 的子集
	}
	else return true;  //否则 L1 遍历完，L1 是 L2 子集
}

//求两升序序列的中位数
elementType median(seqList& L1, seqList& L2)
{
	int n = L1.listLen;
	int m = 0;  //用于记录所数元素当前位置
	int i1 = 0, i2 = 0;  //设置两指针，指向两序列的首元素
	while (true)
	{
		if (L1.data[i1] < L2.data[i2])  //当 i1 指向元素小于 i2 指向元素时
		{
			i1++;  //i1 指针后移
			m++;  //计数器+1
			if (m == n)  //若计数器数值等于中位数所在位置
			{
				return L1.data[i1 - 1];  //返回 i1 后移前指向的元素
			}
		}
		else if (L1.data[i1] > L2.data[i2])  //当 i2 指向元素大于 i1 指向元素时，进行类似操作
		{
			i2++;
			m++;
			if (m == n)
			{
				return L2.data[i2 - 1];
			}
		}
		else if (L1.data[i1] == L2.data[i2])  //当两指针指向元素相等时
		{
			i1++;
			i2++;  //同时后移两指针
			m++;
			if (m == n)
			{
				return L1.data[i1 - 1];
			}
		}
	}
}

//随机数创建顺序表
void rndCList(seqList& L, int n, elementType m)
{

	L.listLen = 0; //初始化顺序表

	if (n > MAXLEN)
	{
		cout << "您要求产生的随机数个数超出了查找表长度" << MAXLEN - 1 << "，创建顺序表失败。" << endl;
		return;

	}

	srand((unsigned)time(NULL));	//产生随机数种子
	for (int i = 0;i < n; i++)
	{
		L.data[i] = rand() % m;  ////随机数写入排序表A[]
	}
	L.listLen = n;  //表长度为n
}

void listInput(seqList& L, elementType a[], int n)
{
	for (int i = 0; i < n; i++)
	{
		L.data[i] = a[i];
		L.listLen++;
	}
}