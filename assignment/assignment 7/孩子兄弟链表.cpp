//树（森林）的孩子兄弟链表表示
#include<iostream>
#include<stack>
using namespace std;

typedef char elementType;

typedef struct csNode
{
	elementType data;
	struct csNode* firstChild, * nextSibling;
}csNode, * csTree;

//先序遍历
void preOrder(csNode* T)
{
	if (T)
	{
		cout << T->data << "\t";   //访问根结点
		preOrder(T->firstChild);
		preOrder(T->nextSibling);
	}
}

//后序遍历
void postOrder(csNode* T)
{
	if (T)
	{
		postOrder(T->firstChild);
		cout << T->data << "\t";
		postOrder(T->nextSibling);
	}
}



//销毁孩子兄弟链表表示的树（森林）
void destroyTree(csNode*& T)
{
	if (T)
	{
		destroyTree(T->firstChild);
		destroyTree(T->nextSibling);
		delete T;
	}
	T = NULL;
}

//求叶子结点数
int leafNum(csNode* T)
{
	if (T == NULL)
		return 0;
	else if (T->firstChild == NULL)  //T为叶子结点
		return 1 + leafNum(T->nextSibling);
	else
		return leafNum(T->firstChild) + leafNum(T->nextSibling);
}

//求结点总数
int nodeNum(csNode* T)
{
	if (T == NULL)
		return 0;
	else
		return 1 + nodeNum(T->firstChild) + nodeNum(T->nextSibling);
}

//求树（森林）高度（深度）
int height(csNode* T)
{
	int h, h1;
	csNode* p;
	if (T == NULL)
		return 0;
	else
	{
		p = T->firstChild;
		h = height(p);
		if (p)
			p = p->nextSibling;
		while (p)
		{
			h1 = height(p);
			if (h < h1)
				h = h1;
			p = p->nextSibling;
		}
		return 1 + h;
	}
}

//求树的度
void width(csNode*& T, int& w)
{
	int w1 = 0;
	csNode* u = NULL;
	if (T)
	{
		w1 = 1;
		u = T->nextSibling;
		while (u)
		{
			w1++;
			u = u->nextSibling;
		}
		if (w < w1)
			w = w1;
		width(T->firstChild, w);
		width(T->nextSibling, w);
	}
}

////二叉链表结构转为双亲表示结构--习题5.24
//void linkedToParent(csNode*& T, pTree& T1, int& f)
//{
//	//f为顺钢琴双亲结点的下标
//	int f1;
//	if (T)
//	{
//		T1.node[T1.n].data = T->data;
//		T1.node[T1.n].parent = f;
//		f1 = T1.n;        //更新第一个孩子结点的双亲
//		T1.n++;
//
//		linkedToParent(T->firstChild, T1, f1);    //T的第一个孩子的双亲为f1
//		linkedToParent(T->nextSibling, T1, f);	//T的下一个兄弟的双亲仍为f
//	}
//}

//输出叶子结点的值--习题5.30
void outLeaf(csNode* T)
{
	if (T)
	{
		if (T->firstChild == NULL)      //叶子结点，输出
			cout << T->data << "\t";
		outLeaf(T->firstChild);      //递归搜索第一个孩子子树的叶子
		outLeaf(T->nextSibling);     //递归搜索下一个兄弟树的叶子
	}
}

//先序输出结点及层次号
void outPreOrder(csNode* T, int level)
{
	if (T)
	{
		cout << "(" << T->data << "," << level << ") ";   //访问根结点
		outPreOrder(T->firstChild, level + 1);     //T的孩子层次为T的层次加1
		outPreOrder(T->nextSibling, level);	    //T的兄弟层次与T相同
	}
}

//广义表形式输出--习题32
void outGList(csNode* T)
{
	if (T)
	{
		cout << T->data;   //访问根结点
		if (T->firstChild)
		{
			cout << "(";
			outGList(T->firstChild);
		}
		if (T->nextSibling)
		{
			cout << ",";
			outGList(T->nextSibling);
		}
		else
			cout << ")";
	}
}

//先序次序输出森林中每个结点的值及其对应的层次数
void printNodesAndLevel(csNode *T)
{
	int L = 1;                 //层次数计数器，初始化为1
	stack<csNode*> S;          //利用栈进行非递归先序遍历
	while (T || !S.empty())    //先序遍历森林
	{
		if (T)
		{
			cout << "Data: " << T->data  << "\tLevel: " << L << endl;  //输出结点的值及层次数
			S.push(T);                                                 //将结点入栈
			T = T->firstChild;                                         //访问孩子结点
			L++;                                                       //层次数+1
		}
		else
		{
			T = S.top();          //取栈顶
			S.pop();              //弹栈
			T = T->nextSibling;   //访问兄弟结点
			L--;                  //层次数-1
		}
	}
}

//求解森林的高度
int height(csNode* T)
{
	int h = 0, hs = 0;       //h表示以该节点为根节点的树的高度（也用于表示森林的最大高度）
	                         //hs表示该节点的兄弟的高度
	csNode* p;
	if (!T)
	{
		return 0;            //空树（森林），返回0
	}
	p = T->firstChild;
	h = height(p);           //树非空时，求该树的高度

	p = p->nextSibling;      //求该结点的兄弟（即森林中其他树）的高度
	while (p)
	{
		hs = height(p);      //求第一个兄弟的高度
		if (hs > h)
		{
			h = hs;          //若其兄弟的高度大于其高度，则更新森林的高度
		}
		p = p->nextSibling;  //继续求下一个兄弟的高度
	}
	return 1 + h;            //孩子的高度加上自身高度（1）即为森林高度
}

int main()
{
	csNode* A = new csNode();
	csNode* B = new csNode();
	csNode* C = new csNode();
	csNode* D = new csNode();
	csNode* E = new csNode();
	csNode* F = new csNode();
	csNode* G = new csNode();
	csNode* H = new csNode();
	csNode* I = new csNode();
	csNode* J = new csNode();

	A->data = 'A';
	B->data = 'B';
	C->data = 'C';
	D->data = 'D';
	E->data = 'E';
	F->data = 'F';
	G->data = 'G';
	H->data = 'H';
	I->data = 'I';
	J->data = 'J';

	A->nextSibling = NULL;
	A->firstChild = B;
	B->nextSibling = D;
	B->firstChild = C;
	C->firstChild = E;
	C->nextSibling = F;
	D->nextSibling = NULL;
	D->firstChild = I;
	E->nextSibling = NULL;
	E->firstChild = G;
	F->firstChild = NULL;
	F->nextSibling = H;
	G->firstChild = NULL;
	G->nextSibling = NULL;
	H->firstChild = NULL;
	H->nextSibling = NULL;
	I->firstChild = NULL;
	I->nextSibling = J;
	J->firstChild = NULL;
	J->nextSibling = NULL;

	printNodesAndLevel(A);
	int level = 1;
	outPreOrder(A, 1);
	cout << endl;
	cout << height2(A) << endl;
	return 0;
}