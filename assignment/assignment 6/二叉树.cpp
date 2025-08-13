#include<iostream>
#include<queue>
#include<stack>
#include<fstream>
#include<string>
using namespace std;

//带头结点单链表头文件
//函数结果状态代码
#define OK 1 
#define ERROR 0 
#define OVERFLOW -2 
#define MAXSIZE 100  //定义线性表的最大容量
#define NODENUM  100       //定义最大结点数

typedef  int  Status;	//Status是函数返回值类型，其值是函数结果状态代码。 
typedef char ElemType;	//定义数据元素的数据类型 

typedef struct node
{
	ElemType data;
	struct node* lChild, * rChild;
}btNode;

//递归先序遍历
void preOrder(btNode* T)
{
	if (T)
	{
		cout << T->data << " ";      //访问根结点。打印当前结点元素值，替代visit(T)函数
		preOrder(T->lChild);     //先序遍历左子树
		preOrder(T->rChild);     //先序遍历右子树
	}
}

//中序遍历--递归
void inOrder(btNode* T)
{
	if (T)
	{
		inOrder(T->lChild);      //中序遍历左子树
		cout << T->data << " ";      //访问根结点。打印当前结点元素值，替代visit(T)函数
		inOrder(T->rChild);      //中序遍历右子树
	}
}

//后序遍历--递归
void postOrder(btNode* T)
{
	if (T)
	{
		postOrder(T->lChild);      //后序遍历左子树		
		postOrder(T->rChild);      //后序遍历右子树
		cout << T->data << " ";        //访问根结点。打印当前结点元素值，替代visit(T)函数
	}
}

void destroyBt(btNode*& T)
{
	if (T)
	{
		destroyBt(T->lChild);
		destroyBt(T->rChild);
		delete T;
	}
	T = NULL;
}

//层次遍历--使用C++STL的queue实现 
void hieOrder(btNode* T)
{
	btNode* p;
	queue<btNode*> Q;
	Q.push(T);
	while (!Q.empty())
	{
		p = Q.front();	//取队头 
		cout << p->data << " ";         //访问根结点。打印当前结点元素值，替代visit(T)函数
		if (p->lChild)
			Q.push(p->lChild);	//左孩子入队 
		if (p->rChild)
			Q.push(p->rChild);	//右孩子入队 
		Q.pop();	//队头出队	
	}
}

//非递归先序遍历
void preOrderNR(btNode* T)
{
	stack<btNode*> S;
	while (!S.empty() || T)
	{
		if (T) {	//访问根结点，先序遍历左子树
			cout << T->data << " ";
			S.push(T);		//根结点入栈 
			T = T->lChild; 	//遍历左子树			
		}
		else {	//遍历右子树
			T = S.top();	//取栈顶，即子树根结点指针，准备遍历右子树
			S.pop();
			T = T->rChild;	//遍历右子树			
		}
	}
}

//非递归中序遍历
void inOrderNR(btNode* T)
{
	stack<btNode*> S;
	while (T || !S.empty())
	{
		if (T)	//遍历左子树
		{
			S.push(T);	//根结点入栈
			T = T->lChild;
		}
		else {
			T = S.top();	//取栈顶，子树根结点，准备遍历右子树
			cout << T->data << " ";	//访问根结点
			S.pop();	//根结点出栈
			T = T->rChild;	//进入右子树 
		}
	}
}



//非递归后序遍历
void postOrderNR(btNode* T)
{
	short tag[NODENUM];	//标记处理左右子树
	int i = 0;
	stack<btNode*> S;
	while (T || !S.empty()) {
		if (T)	//处理左子树
		{
			S.push(T);	//根结点入栈
			tag[S.size() - 1] = 0;	//标记已遍历左子树
			T = T->lChild;
		}
		else {	//遍历右子树、访问根结点
			T = S.top();
			if (tag[S.size() - 1] == 0) {
				tag[S.size() - 1] = 1;
				T = T->rChild;	//遍历右子树 
			}
			else {	//访问根结点，退栈
				T = S.top();
				cout << T->data << " ";
				S.pop();
				T = NULL;		//强制返回父结点，在栈顶			
			}
		}
	}
}

//先序、中序序列交互创建二叉树
void createBiTree(btNode*& T, string& preStr, string& inStr, int i, int j, int len)
{		//i子树先序起始下标；j子树中序起始下标，len当前子树序列的长度(子树结点数) 
	int m = inStr.find(preStr[i]);	//查找子树根结点在中序中位置 
	if (m == -1) 	return;	//创建失败	
	if (len > 0)
	{
		T = new btNode;		//创建新结点 
		T->data = preStr[i];
		T->lChild = NULL;
		T->rChild = NULL;
		createBiTree(T->lChild, preStr, inStr, i + 1, j, m - j);		//创建左子树
		createBiTree(T->rChild, preStr, inStr, i + (m - j) + 1, m + 1, len - 1 - (m - j));	//创建右子树
		//m-j左子树结点数（左子树序列长度）。
		//len-1-(m-j)右子树结点数（右子树序列长度），创建右子树中的+1、-1是计入根结点的位置 		
	}
}

//先序、中序序列文件读入创建
bool readFile(string fName, string& preStr, string& inStr)
{
	ifstream ifs;	//输入输出文件流
	ifs.open(fName, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件打开失败" << endl;
		return false;
	}
	getline(ifs, preStr);	//读入先序序列
	getline(ifs, inStr);		//读入中序序列 

	ifs.close();
	return true;
}

//后序、中序序列交互创建二叉树
void creBTpos(btNode*& T, string& posStr, string& inStr, int i, int j, int len)
{		//i子树后序最后下标；j子树中序起始下标，len当前子树序列的长度(子树结点数) 
	int m = inStr.find(posStr[i]);	//查找子树根结点在中序中位置 
	if (m == -1) 	return;	//创建失败	
	if (len > 0)
	{
		T = new btNode;		//创建新结点 
		T->data = posStr[i];
		T->lChild = NULL;
		T->rChild = NULL;
		creBTpos(T->lChild, posStr, inStr, i - (len - (m - j) - 1) - 1, j, m - j);	//创建左子树
		creBTpos(T->rChild, posStr, inStr, i - 1, m + 1, len - (m - j) - 1);		//创建右子树
		//m-j左子树结点数（左子树序列长度）。
		//len-(m-j)-1右子树结点数（右子树序列长度），创建右子树中的+1、-1是计入根结点的位置 		
	}
}

//方式一：一行读入信息到数组。先序、孩子信息交互创建二叉树--一行输入 
void crePreChi(btNode*& T, string preStr, int& i, int len)
{
	if (i >= len)	return;
	if (preStr[i] == '/') {
		i++;	//控制读取下一个结点 
		return;    //空树，退出
	}
	T = new btNode;
	T->data = preStr[i];
	T->lChild = NULL;
	T->rChild = NULL;
	i++;	//控制读取下一个结点
	crePreChi(T->lChild, preStr, i, len);
	crePreChi(T->rChild, preStr, i, len);
}
//方式二:分次读入信息。先序、孩子信息交互创建二叉树
void crePreChi1(btNode*& T)
{
	ElemType x;
	cin >> x;
	if (x == '/')
		return;    //空树，退出
	T = new btNode;
	T->data = x;
	T->lChild = NULL;
	T->rChild = NULL;
	crePreChi1(T->lChild);
	crePreChi1(T->rChild);
}


//补全为完全二叉树然后创建 
void creBtCom(btNode*& T, string& comStr, int i, int n)
{
	//T--为根结点指针
	//comStr--为按完全二叉树存储的树的结点数组
	//i--当前结点序号
	//n--二叉树结点总数
	if (i >= n)
		return;
	if (comStr[i] != '/')       //有效数据创建结点
	{
		T = new btNode;       //创建根结点
		T->data = comStr[i];   //结点赋值
		T->lChild = NULL;
		T->rChild = NULL;
	}
	creBtCom(T->lChild, comStr, 2 * i + 1, n);  //递归创建T的左子树
	creBtCom(T->rChild, comStr, 2 * i + 2, n); 	//递归创建T的右子树
}


btNode* arrCreBiTree(ElemType A[], int n, int i)
{
	//参数：A[]为顺序存储的数组，n为数组长度，i为当前结点的数组下标

	if (i >= n || A[i] == '#')
	{
		return NULL;  //数组以外即数组内元素为'#'对应的结点为空
	}
	else
	{
		btNode* root = new btNode;  //创建新根节点
		root->data = A[i];          //存入数据
		root->lChild = NULL;
		root->rChild = NULL;        //将左右孩子置空

		root->lChild = arrCreBiTree(A, n, 2 * i);
		root->rChild = arrCreBiTree(A, n, 2 * i + 1);  //利用递归创建左右孩子结点 

		return root;  //返回根节点
	}
}

//搜寻值为target的结点到根节点间的路径，并输出路径上所有结点的值
void findPath(btNode* root, stack<btNode*>& path, ElemType target)
{
	if (!root)
	{
		return;  //结点为空，直接返回
	}

	path.push(root);  //将该节点入栈
	if (root->data == target)  //找到目标结点
	{
		while (!path.empty())  //将当前栈内所有元素依次输出
		{
			cout << path.top()->data << " ";
			path.pop();
		}
		cout << endl;
		return;  //输出完路径后返回
	}
	findPath(root->lChild, path, target);  //递归搜寻左孩子中的结点
	findPath(root->rChild, path, target);  //递归搜寻右孩子中的结点
	
	//以上两步执行完后，说明该节点的左右孩子中均无目标结点，则将该结点弹出
	if (!path.empty())
	{
		path.pop();
	}
}

//输出每个结点到根结点之间的路径上的所有结点的值：参考递归遍历算法进行实现
void printAllPath(btNode*& root, btNode *cur)
{
	if (cur)
	{
		stack<btNode*> path;
		findPath(root, path, cur->data);
		printAllPath(root, cur->lChild);
		printAllPath(root, cur->rChild);
	}
}

//非递归先序遍历二叉树
void myPreOrderNR(btNode* root)
{
	stack<btNode*> S;
	while (root || !S.empty())  //结点非空或栈非空，说明树未遍历完
	{
		if (root)  //结点非空时
		{
			cout << root->data << " ";   //先序遍历：访问根节点
			S.push(root);                //根节点入栈
			root = root->lChild;         //访问左子树
		}
		else                             //结点为空时
		{
			root = S.top();              //回到其父节点，即取栈顶
			S.pop();                     //父节点出栈
			root = root->rChild;         //访问右子树
		}
	}
	cout << endl;
}

//非递归中序遍历二叉树
void myInOrderNR(btNode* root)
{
	stack<btNode*> S;
	while (root || !S.empty())
	{
		if (root)                         //结点非空时
		{
			S.push(root);                 //将结点入栈
			root = root->lChild;          //中序遍历：访问左子树
		}
		else                              //结点为空时
		{
			root = S.top();               //回到父节点，即取栈顶
			cout << root->data << " ";    //访问根节点
			S.pop();                      //父节点出栈
			root = root->rChild;          //访问右子树
		}
	}
}

//非递归后序遍历二叉树
void myPostOrderNR(btNode* root)
{
	short tag[NODENUM];  //访问标志：0表示已访问该结点的左子树，1表示已访问该节点的左、右子树
	stack<btNode*> S;
	while (root || !S.empty())
	{
		if (root)                          //结点非空时        
		{
			S.push(root);                  //结点入栈
			root = root->lChild;           //后序遍历：访问左子树
			tag[S.size() - 1] = 0;         //将标志置为0
		}
		else                               //结点为空时：考察其父节点的标志
		{
			root = S.top();                //取栈顶回到父节点
			if (tag[S.size() - 1] == 0)    //若标志为0，说明已访问左子树
			{
				root = root->rChild;       //后序遍历：访问右子树
				tag[S.size() - 1] = 1;     //将标志置为1

			}
			else                           //否则，若标志为1，说明已访问完左右子树
			{
				root = S.top();            //取栈顶回到父节点
				cout << root->data << " "; //访问根节点
				S.pop();                   //将根节点出栈
				root = NULL;               //强制回到父节点
			}
		}
	}
}

int main()
{
	ElemType A[] = {NULL, 'A', 'B', 'C', 'D', 'E', '#', 'G', '#', '#', 'J', 'K', '#', '#', 'N', 'O'};
	int len = sizeof(A) / sizeof(A[0]);
	btNode *T =  arrCreBiTree(A, len, 1);

	stack<btNode*> path;
	//findPath(T, path, 'O');
	printAllPath(T, T);
	
	

	
	return 0;
}

//int main()
//{
//	// 构造二叉树
//	btNode* node1 = new btNode{ 'A', nullptr, nullptr };
//	btNode* node2 = new btNode{ 'B', nullptr, nullptr };
//	btNode* node3 = new btNode{ 'C', nullptr, nullptr };
//	btNode* node4 = new btNode{ 'D', nullptr, nullptr };
//	btNode* node5 = new btNode{ 'E', nullptr, nullptr };
//	btNode* node6 = new btNode{ 'F', nullptr, nullptr };
//	btNode* node7 = new btNode{ 'G', nullptr, nullptr };
//	btNode* node8 = new btNode{ 'H', nullptr, nullptr };
//
//	node1->lChild = node2;
//	node1->rChild = node3;
//	node2->lChild = node4;
//	node2->rChild = node5;
//	node3->lChild = node6;
//	node3->rChild = node7;
//	node5->rChild = node8;
//
//	// 输出每个结点到根结点之间的路径上的所有结点的值
//	ElemType target = 'H';
//	stack<btNode*> path;
//	findPath(node1, path, target);
//
//	// 释放内存
//	delete node1;
//	delete node2;
//	delete node3;
//	delete node4;
//	delete node5;
//	delete node6;
//	delete node7;
//	delete node8;
//
//	return 0;
//}