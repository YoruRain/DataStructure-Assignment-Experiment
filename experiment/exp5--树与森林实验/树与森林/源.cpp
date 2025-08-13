//#include<iostream>
//#include<string>
//#include<queue>
//#include<stack>
//using namespace std;
//
//#define MAXLEN 100
//
//typedef char elementType;
////树的结点结构
//typedef struct pNode
//{
//	elementType data;   //结点数据域
//	int parent;         //父结点指针（下标）
//
//}PTNode;
//
////双亲表示的树（森林）结构
//typedef struct pTree
//{
//	PTNode node[MAXLEN];   //结点数组
//	int n;              //结点总数
//}pTree;
//
////初始化树
//void initialTree(pTree& T)
//{
//	T.n = 0;   //结点数初始化为0
//}
//
////求祖先结点
//bool getAncestor(pTree& T, elementType x)
//{
//	int w = 0;
//	elementType y;
//	y = x;
//
//	for (w = 0;w < T.n;w++)
//	{
//		if (T.node[w].data == y)
//		{
//			w = T.node[w].parent;     //取得x的父结点
//			y = T.node[w].data;
//			cout << y << "\t";
//			break;
//		}
//	}
//	if (w >= T.n)    //x不在树上，返回false
//		return false;
//
//	//搜索x父结点之外的其它祖先结点
//	while (w != -1)
//	{
//		if (T.node[w].data == y)
//		{
//			w = T.node[w].parent;     //取得w的双亲结点下标
//			y = T.node[w].data;
//			cout << y << "\t";
//		}
//		else
//			w = (w + 1) % T.n;
//	}
//	return true;
//}
//
////求孩子结点
//void getChildren(pTree& T, elementType x)
//{
//	int i, w;
//	for (w = 0;w < T.n;w++)     //获取x在结点数组中的下标
//	{
//		if (T.node[w].data == x)
//			break;
//	}
//	if (w >= T.n)  //x不在表中
//		return;
//	for (i = 0;i < T.n;i++)
//	{
//		if (T.node[i].parent == w)   //找到子结点，打印
//			cout << T.node[i].data << "\t";
//	}
//	cout << endl;
//}
//
////搜索下标为v的结点的第一个孩子结点下标
//int firstChild(pTree& T, int v)    
//{
//	int w;
//	if (v == -1)
//		return -1;
//
//	for (w = 0;w < T.n;w++)
//	{
//		if (T.node[w].parent == v)
//			return w;
//	}
//	return -1;
//}
//
////搜索v的下标位于w之后的下一个孩子结点下标
//int nextSibling(pTree& T, int v, int w)  
//{
//	int i;
//	for (i = w + 1;i < T.n;i++)
//		if (T.node[i].parent == v)
//			return i;
//	return -1;
//}
//
//
////树（森林）的孩子兄弟链表表示
//typedef char elementType;
//
//typedef struct csNode
//{
//	elementType data;
//	struct csNode* firstChild, * nextSibling;
//}csNode, * csTree;
//
////删除字符串、字符数组左边空格
//void strLTrim(char* str)
//{
//	int i, j;
//	int n = 0;
//	n = strlen(str) + 1;
//	for (i = 0;i < n;i++)
//	{
//		if (str[i] != ' ')  //找到左起第一个非空格位置
//			break;
//	}
//	//以第一个非空格字符为手字符移动字符串
//	for (j = 0;j < n;j++)
//	{
//		str[j] = str[i];
//		i++;
//	}
//}
//
////文件创建双亲表示的树（森林）
//bool CreatePTreeFromFile(const char fileName[], pTree& T)
//{
//	FILE* pFile;     //定义顺序表的文件指针
//	char str[1000];  //存放读出一行文本的字符串
//	char strTemp[10]; //判断是否注释行
//
//	int i = 0, j = 0;
//
//
//	if (fopen_s(&pFile, fileName, "r") != 0)
//	{
//		printf("错误：文件%s打开失败。\n", fileName);
//		return false;
//	}
//
//
//	while (fgets(str, 1000, pFile) != NULL)  //跳过空行和注释行
//	{
//		//删除字符串左边空格
//		strLTrim(str);
//		if (str[0] == '\n')  //空行，继续读取下一行
//			continue;
//
//		strncpy_s(strTemp, str, 2);
//		if (strstr(strTemp, "//") != NULL)  //跳过注释行
//			continue;
//		else  //非注释行、非空行，跳出循环
//			break;
//	}
//
//	//循环结束，str中应该已经是文件标识，判断文件格式
//	if (strstr(str, "Tree or Forest") == NULL)
//	{
//		printf("错误：打开的文件格式错误！\n");
//		fclose(pFile); //关闭文件
//		return false;
//	}
//
//
//	//读取结点数据，到str。跳过空行
//	while (fgets(str, 1000, pFile) != NULL)
//	{
//		//删除字符串左边空格
//		strLTrim(str);
//		if (str[0] == '\n')  //空行，继续读取下一行
//			continue;
//
//		strncpy_s(strTemp, sizeof(strTemp), str, 2);
//		if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
//			continue;
//		else  //非空行，也非注释行，即图的顶点元素行
//			break;
//	}
//
//	//结点数据存入树的结点数组		
//	char* token;
//	char* nextToken;
//	token = strtok_s(str, " ", &nextToken);
//	int nNum = 0;
//	while (token != NULL)
//	{
//		T.node[nNum].data = *token;
//		T.node[nNum].parent = -1;       //父结点指针初始化为-1
//
//		token = strtok_s(NULL, " ", &nextToken);
//
//		nNum++;
//	}
//
//	//循环读取边（父子队）数据
//	int nP;  //父结点数组下标
//	int nC;  //子结点数组下标
//
//	elementType Nf, Ns; //父子结点对的两个结点
//	while (fgets(str, 1000, pFile) != NULL)
//	{
//		//删除字符串左边空格
//		strLTrim(str);
//		if (str[0] == '\n')  //空行，继续读取下一行
//			continue;
//
//		strncpy_s(strTemp, sizeof(strTemp), str, 2);
//		if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
//			continue;
//
//		char* token = strtok_s(str, " ", &nextToken);  //以空格为分隔符，分割一行数据，写入邻接矩阵
//		if (token == NULL)  //分割为空串，失败退出
//		{
//			printf("错误：读取树的边数据失败！\n");
//			fclose(pFile); //关闭文件
//			return false;
//		}
//		Nf = *token;  //获取父结点
//
//		token = strtok_s(NULL, " ", &nextToken);  //读取下一个子串，即子结点
//		if (token == NULL)  //分割为空串，失败退出
//		{
//			printf("错误：读取树的边数据失败！\n");
//			fclose(pFile); //关闭文件
//			return false;
//		}
//
//		Ns = *token;  //获取边的第二个结点（子结点）
//		//取得父结点下标		
//		for (nP = 0;nP < nNum;nP++)
//		{
//			if (T.node[nP].data == Nf)  //从顶点列表找到第一个顶点的编号
//				break;
//		}
//		//获取子结点的数组下标		
//		for (nC = 0;nC < nNum;nC++)
//		{
//			if (T.node[nC].data == Ns)  //从顶点列表找到第二个顶点的编号
//				break;
//		}
//
//		T.node[nC].parent = nP;        //nC的父结点的下标为nP
//	}
//
//	T.n = nNum;  //树的结点数，即顶点数组的实际大小
//
//	fclose(pFile); //关闭文件
//	return true;
//}
//
////搜索双亲表示中，下标w的下一个兄弟结点，返回兄弟结点的下标
//int next(pTree T, int w)
//{
//	int i;
//	for (i = w + 1;i < T.n;i++)
//	{
//		if (T.node[w].parent == T.node[i].parent)
//			return i;
//	}
//	return -1;
//}
//
////递归创建一棵孩子兄弟链表表示的树
//void create(csNode*& T, pTree& T1, int v)
//{
//	int w;
//	T = new csNode;
//	T->data = T1.node[v].data;
//	T->firstChild = NULL;
//	T->nextSibling = NULL;
//	w = firstChild(T1, v);  //搜索v的第一个孩子结点
//	if (w != -1)
//	{
//		create(T->firstChild, T1, w);
//	}
//
//	w = next(T1, v);       //搜索v的下一个兄弟结点
//	if (w != -1)
//	{
//		create(T->nextSibling, T1, w);
//	}
//}
//
////从双亲表示的树（森林）创建孩子兄弟链表表示的树（森林）
//void createCsTree(csNode*& T, pTree T1)
//{
//	int i;
//	//搜索T1的第一个根结点
//	for (i = 0;i < T1.n;i++)
//	{
//		if (T1.node[i].parent == -1)   //找到第一个根结点
//			break;
//	}
//	if (i < T1.n)
//		create(T, T1, i);
//}
//
////从文件中创建孩子兄弟链表表示的树（森林）
//bool createCsTreeFromFile(string fileName, csNode*& T)
//{
//	const char* fileNameChar = fileName.c_str();
//	pTree pT;
//	if (!CreatePTreeFromFile(fileNameChar, pT))
//	{
//		return false;
//	}
//	createCsTree(T, pT);
//	return true;
//}
//
////销毁森林
//void destroy(csNode* T)
//{
//	if (T)
//	{
//		destroy(T->firstChild);
//		destroy(T->nextSibling);
//		delete T;
//		T = NULL;
//	}
//}
//
////先序遍历森林
//void preOrder(csNode* T)
//{
//	if (T)
//	{
//		cout << T->data << " ";   //访问根结点
//		preOrder(T->firstChild);  //递归先序遍历结点的子树森林
//		preOrder(T->nextSibling); //递归先序遍历兄弟结点森林
//	}
//}
//
////后序遍历森林
//void postOrder(csNode* T)
//{
//	if (T)
//	{
//		postOrder(T->firstChild);  //递归后序遍历结点的子树森林
//		cout << T->data << " ";    //访问根节点
//		postOrder(T->nextSibling); //递归后序遍历兄弟结点森林
//	}
//}
//
////层次遍历森林
//void levelOrder(csNode *T)
//{
//	if (!T)
//	{
//		return;  //空树直接返回
//	}
//	queue<csNode*> Q;
//	Q.push(T);  //根节点入队
//	while (!Q.empty())  //当队非空时
//	{
//		csNode* p = Q.front();  //取队头结点
//		cout << p->data << " "; //访问结点
//		if (p->firstChild)
//		{
//			Q.push(p->firstChild);  //若结点有第一个孩子结点，则将其入队
//		}
//		while (p->nextSibling)  //持续遍历当前结点的所有兄弟结点
//		{
//			p = p->nextSibling;
//			cout << p->data << " ";
//			if(p->firstChild)
//			{
//				Q.push(p->firstChild);  //若其中的结点有孩子结点，则入队
//			}
//		}
//		Q.pop();  //将当前结点的所有兄弟结点遍历完毕后，将队头出队
//	}
//}
//
////求森林高度
//int height(csNode* T)
//{
//	if (!T)
//	{
//		return 0;            //空树（森林），返回0
//	}
//	int h = 0, hs = 0;       //h表示以该节点为根节点的树的高度（也用于表示森林的最大高度）
//	                         //hs表示该节点的兄弟的高度
//	csNode* p = T;
//	while (p)
//	{
//		hs = height(p->firstChild);  //计算当前节点的高度
//		if (hs > h)
//		{
//			h = hs;  //更新森林的高度
//		}
//		p = p->nextSibling;  //遍历当前结点的下一个兄弟节点
//	}
//	return h + 1;            //返回森林的高度，加上自身节点的高度
//}
//
////求叶子节点数
//int leaf(csNode* T)
//{
//	if (!T)
//	{
//		return 0;  //空树（森林）结点，返回0
//	}
//	else if (T->firstChild == NULL)  //若T为叶子结点
//	{
//		return 1 + leaf(T->nextSibling);  //返回1（自身为叶子结点）加上兄弟森林中的叶子结点数
//	}
//	else  //否则，T为有孩子结点的结点
//	{
//		return leaf(T->firstChild) + leaf(T->nextSibling);  //返回其孩子森林和兄弟森林的叶子结点数之和
//	}
//}
//
////求森林的度
//void width(csNode* T, int& w)
//{
//	int w1 = 0;  //默认度为0
//	if (T)
//	{
//		w1 = 1;  //若结点不为空，则度至少为1
//		csNode* u = T->nextSibling;
//		while (u)  //若T有兄弟节点
//		{
//			w1++;
//			u = u->nextSibling;  //遍历每个兄弟结点，每遍历一次，w1+1
//		}
//		if (w < w1)
//			w = w1;  //如果w1大于w，则w1为森林的度数，更新度数
//		width(T->firstChild, w);  //求T的孩子森林的度数
//		width(T->nextSibling, w); //求T的兄弟森林的度数
//	}
//}
//
////先序输出结点值及其层次号
//void printNodesAndLevel(csNode* T)
//{
//	int L = 1;                 //层次数计数器，初始化为1
//	stack<csNode*> S;          //利用栈进行非递归先序遍历
//	while (T || !S.empty())    //先序遍历森林
//	{
//		if (T)
//		{
//			cout << "(" << T->data << ", " << L << ") ";  //输出结点的值及层次数
//			S.push(T);                                     //将结点入栈
//			T = T->firstChild;                             //访问孩子结点
//			L++;                                           //层次数+1
//		}
//		else
//		{
//			T = S.top();          //取栈顶
//			S.pop();              //弹栈
//			T = T->nextSibling;   //访问兄弟结点
//			L--;                  //层次数-1
//		}
//	}
//}
//
////输出广义表表示的树
//void genList(csNode* T)
//{
//	if (T)
//	{
//		cout << T->data;   //访问T结点
//		if (T->firstChild) //若T有孩子森林
//		{
//			cout << "(";   //输出左括号
//			genList(T->firstChild);  //按广义表输出T的孩子森林
//		}
//		if (T->nextSibling)  //若T有兄弟森林
//		{
//			cout << ",";     //输出逗号
//			genList(T->nextSibling);  //按广义表输出T的兄弟森林
//		}
//		else  //否则，T为叶子结点
//		{
//			cout << ")";  //输出右括号
//		}
//	}
//}
//
//int main()
//{
//	csNode* T;
//	cout << "使用" << "tree11.tre" << "作为测试数据，输出广义表表示的树：" << endl;
//	createCsTreeFromFile("tData\\tree11.tre", T);
//	genList(T);
//	//preOrder(T);
//
//	destroy(T);
//
//	//测试用： tree11  F20
//	return 0;
//}