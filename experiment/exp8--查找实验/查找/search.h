#pragma once
#include<iostream>
using namespace std;

#define MAXLEN 100

typedef int elementType;
typedef int keyType;

typedef struct ElementType
{
	keyType key;
}ElementType;

typedef struct blNode
{
	elementType data;
	struct blNode* lChild, * rChild;
}btNode;  //二叉树结构

//二分查找
int bin_search(ElementType A[], int n, keyType x)
{
	int low = 0;
	int high = n - 1;
	while (low <= high)
	{
		int mid = (low + high) / 2;
		if (x == A[mid].key)
		{
			cout << "查找元素" << x << "成功！表内下标为：" << mid + 1 << endl;
			return mid;  //查找成功，返回下标
		}
		else if (x < A[mid].key)
		{
			cout << "比较元素：" << x << " < " << A[mid].key << "（表内第" << mid + 1 << "号元素），继续在左子表中查找" << endl;
			high = mid - 1;  //目标元素可能在左子表中，则low不变，high变为mid-1
		}
		else
		{
			cout << "比较元素：" << x << " > " << A[mid].key << "（表内第" << mid + 1 << "号元素），继续在右子表中查找" << endl;
			low = mid + 1;   //目标元素可能在右子表中，则high不变，low变为mid+1
		}
	}
	cout << "表内无元素" << x << "，查找失败！" << endl;
	return -1;  //循环结束，说明表内无目标元素，查找失败，返回-1
}

//插入结点
void insert(btNode*& T, btNode* p)
{
	if (!T)
	{
		T = p;  //若T为空树，p即为根节点
	}
	else if (p->data < T->data)
	{
		insert(T->lChild, p);  //若p的值小于根节点值，则将p插入至左子树中
	}
	else
	{
		insert(T->rChild, p);  //若p的值大于等于根节点值，则将p插入右子树中
	}
}

//从数组构建二叉排序树
void arrCreateBtTree(btNode*& T, elementType A[], int n)
{
	for (int i = 0; i < n; i++)
	{
		btNode* p = new btNode;  //申请新结点
		p->data = A[i];          //存入元素值
		p->lChild = NULL;
		p->rChild = NULL;
		insert(T, p);           //将结点插入树中
	}
}

//中序遍历二叉树
void inOrder(btNode* T)
{
	if (T)
	{
		inOrder(T->lChild);
		cout << T->data << " ";
		inOrder(T->rChild);
	}
}

//在二叉排序树中查找指定元素
btNode* Search(btNode* T, elementType x)
{
	if (!T)
	{
		cout << "树中无指定元素，查找失败！" << endl;
		return NULL;  //若树为空树或查找到空结点，则查找失败，返回空指针
	}
	else
	{
		cout << "当前查找到元素" << T->data;
		if (x == T->data)
		{
			cout << "，查找成功！" << endl;
			return T;  //查找成功，返回节点指针
		}
		else if (x < T->data)  //若查找元素小于当前根节点值
		{
			cout << " > " << x << "，递归查找左子树" << endl;
			return Search(T->lChild, x);  //则递归查找其左子树
		}
		else  //否则，查找元素大于根节点值
		{
			cout << " < " << x << "，递归查找右子树" << endl;
			return Search(T->rChild, x);  //递归查找其右子树
		}
	}
}

//删除二叉树指定元素结点
bool delNode(btNode*& T, elementType x)
{
	btNode* p;   //p指向删除结点
	btNode* pf;  //pf指向p的父节点

	if (!T)
	{
		return false;  //若为空树，则删除失败
	}
	p = T;
	pf = T;  //将p与pf都设置为指向树的根节点
	while (p)  //在树中搜索目标元素结点
	{
		if (p->data == x)
		{
			break;  //找到结点，跳出循环
		}
		else if (p->data > x)  //若当前结点值大于目标元素值
		{
			pf = p;
			p = p->lChild;  //则继续在左子树中搜索
		}
		else  //否则，当前结点小于目标元素值
		{
			pf = p;
			p = p->rChild;  //继续在右子树中搜索
		}
	}

	if (!p)  //若p指向空结点
	{
		return false;  //说明目标元素不在树中，删除失败
	}
	if (!p->lChild)  //若p无左子树或叶子结点，则用其右子树的根节点替代p
	{
		if (pf == p)  //p与pf均指向同一结点，即删除的是根结点
		{
			T = p->rChild;  //修改根结点为其右子树根结点
		}
		else
		{
			if (pf->lChild == p)  //若删除的结点是其父结点的左孩子
			{
				pf->lChild = p->rChild;  //则用其右孩子替代自身
			}
			else  //否则，删除结点是右孩子
			{
				pf->rChild = p->rChild;  //用其右孩子代替自身
			}
		}
		delete p;  //释放结点空间
	}
	else if (!p->rChild)  //若p无右子树，删除步骤与上述情况类似
	{
		if (pf == p)
		{
			T = p->lChild;
		}
		else
		{
			if (pf->lChild == p)
			{
				pf->lChild = p->lChild;
			}
			else
			{
				pf->rChild = p->lChild;
			}
		}
		delete p;
	}
	else  //否则，p的左右子树均存在，此时使用p的中序直接前驱替代，即p的左子树中的最大值结点替代
	{
		pf = p;
		btNode* s = p->lChild;  //s指向p的左子树根节点
		while (s->rChild)
		{
			pf = s;
			s = s->rChild;  //不断搜寻左子树的右孩子，即找到左子树中的最大值结点
		}
		p->data = s->data;  //找到后，将该最大值覆盖p值，相当于完成结点的删除
		if (pf == p)  //pf与p指向同一结点，即p的左孩子s无右子树
		{
			pf->lChild = s->lChild;  //则直接用s的左子树替代p的左子树
		}
		else  //否则，p的左子树s的右子树存在
		{
			pf->rChild = s->lChild;  //用最大值结点s的左子树替代原s的位置，即此时pf的右孩子
		}
		delete s;  //释放s结点空间
	}
	return true;  //删除成功
}

//求排序二叉树的总查找长度
int TSL(btNode* T, int level)
{
	if (T)  //若结点不为空
	{
		//返回其查找长度（即层次数），再递归调用函数，加上其左右子树的查找长度
		return level + TSL(T->lChild, level + 1) + TSL(T->rChild, level + 1);
	}
	else return 0;  //若结点为空，则返回0
}

//判断二叉树是否为排序二叉树
bool isSortBiTree(btNode* T)
{
	if (!T || (!T->lChild && !T->rChild))
	{
		return true;  //若为空树或空结点或叶子结点，则满足条件，返回false
	}

	if (T->lChild)  //若结点左子树存在
	{
		if (T->data < T->lChild->data)  //若结点值小于左孩子结点值
		{
			return false;  //则不满足排序树条件，返回false
		}
	}
	if (T->rChild)  //若结点右子树存在
	{
		if (T->data > T->rChild->data)  //若结点值大于右孩子结点值
		{
			return false;  //则不满足排序树条件，返回false
		}
	}
	//递归调用函数，判断结点的左右z子树是否都为排序树
	//若均是，返回true；否则返回false
	return isSortBiTree(T->lChild) && isSortBiTree(T->rChild);
}

void display(btNode* T)
{
	if (isSortBiTree(T))
	{
		cout << "该二叉树是排序二叉树" << endl;
	}
	else
	{
		cout << "该二叉树不是排序二叉树" << endl;
	}
}

void destroy(btNode*& T)
{
	if (T)
	{
		destroy(T->lChild);
		destroy(T->rChild);
		delete T;
		T = NULL;
	}
}
