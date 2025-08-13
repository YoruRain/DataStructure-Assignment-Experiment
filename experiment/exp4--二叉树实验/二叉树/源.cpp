//#include<iostream>
//#include<fstream>
//#include<string>
//#include<stack>
//#include<queue>
//using namespace std;
//
//#define OK 1 
//#define ERROR 0 
//#define OVERFLOW -2 
//#define MAXSIZE 100  //定义线性表的最大容量
//#define NODENUM  100       //定义最大结点数
//
//typedef  int  Status;	//Status是函数返回值类型，其值是函数结果状态代码。 
//typedef char elementType;	//定义数据元素的数据类型 
//
//typedef struct node
//{
//	elementType data;
//	struct node* lChild, * rChild;
//}btNode;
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
////从文本文件数据读入到数组中，同时返回实际结点数量
////fileName--存放文件名
////strLine--存放结点的二维数组，数组的3列对应数据文件的3列
////nArrLen--返回二叉树结点的个数
//bool ReadFileToArray(const char fileName[], char strLine[NODENUM][3], int& nArrLen)
//{
//    FILE* pFile;
//    char str[1000];
//    char strTemp[10];
//
//    if (fopen_s(&pFile, fileName, "r") != 0)
//    {
//        cout << "错误：文件" << fileName << "打开失败。" << endl;
//        return false;
//    }
//
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, sizeof(strTemp), str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//        else
//            break;
//    }
//
//    if (strstr(str, "BinaryTree") == NULL)
//    {
//        printf("错误：打开的文件格式错误！\n");
//        fclose(pFile);
//        return false;
//    }
//
//    nArrLen = 0;
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, sizeof(strTemp), str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//
//        char* token;
//        char* nextToken;
//        token = strtok_s(str, " ", &nextToken);
//        if (token == NULL)
//        {
//            printf("错误：读取二叉树结点数据失败！\n");
//            fclose(pFile);
//            return false;
//        }
//
//        strLine[nArrLen][0] = *token;
//        token = strtok_s(NULL, " ", &nextToken);
//        if (token == NULL)
//        {
//            printf("错误：读取二叉树结点数据失败！\n");
//            fclose(pFile);
//            return false;
//        }
//        strLine[nArrLen][1] = *token;
//        token = strtok_s(NULL, " ", &nextToken);
//        if (token == NULL)
//        {
//            printf("错误：读取二叉树结点数据失败！\n");
//            fclose(pFile);
//            return false;
//        }
//        strLine[nArrLen][2] = *token;
//
//        nArrLen++;
//    }
//
//    fclose(pFile);
//    return true;
//}
//
////从数组创建二叉树--数组中保存的是二叉树的先序序列，及每个结点的子树信息
////strLine[NODENUM][3]--保存节点数据的二维数组
////nLen--数组长度，即：节点个数
////nRow--数组当前行号
//bool CreateBiTreeFromArray(btNode*& pBT, char strLine[NODENUM][3], int nLen, int& nRow)
//{
//	if ((nRow >= nLen) || (nLen == 0))
//		return false;  //数据已经处理完毕，或者没有数据，退出
//
//	//根据数组数据递归创建子树
//	pBT = new btNode;
//	pBT->data = strLine[nRow][0];
//	pBT->lChild = NULL;
//	pBT->rChild = NULL;
//
//	int nRowNext = nRow;  //保留本次递归的行号	
//
//	if (strLine[nRowNext][1] == '1')  //当前结点有左子树，递归创建左子树，读下一行数据
//	{
//		nRow++;
//		CreateBiTreeFromArray(pBT->lChild, strLine, nLen, nRow);
//	}
//
//	if (strLine[nRowNext][2] == '1')  //当前结点有右子树，递归创建右子树，读下一行数组
//	{
//		nRow++;
//		CreateBiTreeFromArray(pBT->rChild, strLine, nLen, nRow);
//	}
//
//	return true;
//}
//
////从文件中创建二叉树
//bool createBiTree(string fileName, btNode*& pBT)
//{
//    pBT = NULL;
//	const char* fileNameChar = fileName.c_str();
//	char strLine[NODENUM][3];
//	int nArrLen;
//	if (!ReadFileToArray(fileNameChar, strLine, nArrLen))
//	{
//		return false;
//	}
//	int nRow = 0;
//	if (!CreateBiTreeFromArray(pBT, strLine, nArrLen, nRow))
//	{
//		return false;
//	}
//	return true;
//}
//
////销毁二叉树
//void destroyBiTree(btNode* pBT)
//{
//    if (pBT)
//    {
//        destroyBiTree(pBT->lChild);
//        destroyBiTree(pBT->rChild);
//    }
//}
//
////先序打印二叉树各节点
//void PreOrder(btNode* T)
//{
//    if (T)
//    {
//        cout << T->data << " ";
//        PreOrder(T->lChild);
//        PreOrder(T->rChild);
//    }
//}
//
////中序打印二叉树各节点
//void InOrder(btNode* T)
//{
//    if (T)
//    {
//        InOrder(T->lChild);
//        cout << T->data << " ";
//        InOrder(T->rChild);
//    }
//}
//
////按中序次序输出二叉树中各结点的值及其所对应的层次数
//void printInOrder(btNode *T, int level)
//{
//    if (T)
//    {
//        printInOrder(T->lChild, level + 1);  //递归调用中序遍历左子树
//        cout << "(" << T->data << ", " << level << ")" << endl;
//        printInOrder(T->rChild, level + 1);  //递归调用中序遍历右子树
//    }
//}
//
////求二叉树的叶子结点数和1度结点数
//void leafAnd1Degree(btNode* T, int &_leaf, int &_1degree)
//{
//    if (T)
//    {
//        if (!T->lChild && !T->rChild)
//        {
//            _leaf++;  //若左右孩子均为空，说明为叶子结点
//        }
//        else if ((T->lChild && !T->rChild) || (!T->lChild && T->rChild))
//        {
//            _1degree++;  //若左右孩子有一者为空，说明为1度结点
//        }
//
//        leafAnd1Degree(T->lChild, _leaf, _1degree);  //递归调用先序遍历左子树
//        leafAnd1Degree(T->rChild, _leaf, _1degree);  //递归调用先序遍历右子树
//    }
//}
//
////求给定元素x的父节点、兄弟节点和孩子结点
//void relatedNodes(btNode* T, elementType x)
//{
//    btNode* p;
//    btNode *par = NULL;
//    stack<btNode*> S;
//    p = T;
//    while (p || !S.empty())
//    {
//        if (p)
//        {
//            if (p->data == x)
//            {
//                if (p == T)
//                {
//                    cout << x << "为根节点，无父节点与兄弟节点" << endl;
//                }
//                else
//                {
//                    btNode* pa;
//                    if (S.top()->lChild != p)
//                    {
//                        pa = par;  //par为上次循环中被弹出的栈顶结点
//                                   //若p不是当前栈顶结点的左孩子，说明p是par的右孩子
//                    }
//                    else
//                    {
//                        pa = S.top();  //若p是当前栈顶结点的左孩子，则栈顶结点即为p的父节点
//                    }
//                    cout << x << "的父节点：" << pa->data << endl;
//                    if (pa->lChild == p)
//                    {
//                        if (pa->rChild)
//                        {
//                            cout << x << "的右兄弟结点：" << pa->rChild->data << endl;
//                        }
//                        else
//                        {
//                            cout << x << "无兄弟结点" << endl;
//                        }
//                    }
//                    else
//                    {
//                        if (pa->lChild)
//                        {
//                            cout << x << "的左兄弟结点：" << pa->lChild->data << endl;
//                        }
//                        else
//                        {
//                            cout << x << "无兄弟结点" << endl;
//                        }
//                    }
//                }
//                if (p->lChild)
//                {
//                    cout << x << "的左孩子：" << p->lChild->data;
//                }
//                else
//                {
//                    cout << x << "无左孩子";
//                }
//                cout << "   ";
//                if (p->rChild)
//                {
//                    cout << "右孩子：" << p->rChild->data;
//                }
//                else
//                {
//                    cout << "无右孩子" << endl;
//                }
//                return;
//            }
//            S.push(p);
//            p = p->lChild;
//        }
//        else
//        {
//            p = S.top()->rChild;
//            par = S.top();  //用par变量保存被弹出的栈顶
//            S.pop();
//        }
//    }
//    if (!p)  //若循环结束后仍未找到元素x，说明元素x不在二叉树中
//    {
//        cout << "树中无元素" << x << endl;
//    }
//}
//
////求给定元素x在二叉树中的层次
//bool Level(btNode* T, elementType x, int level)
//{
//    if (T)
//    {
//        if (T->data == x)
//        {
//            cout << x << "在树中的层次：" << level << endl;
//            return true;  //找到结点，输出层次，返回true
//        }
//        //递归在左子树中寻找目标结点，并将寻找结果记录于遍历found中
//        bool found = Level(T->lChild, x, level + 1);  
//        if (!found)  //如果未在左子树中找到结点，则递归在右孩子中寻找并记录结果于found中
//        {
//            found = Level(T->rChild, x, level + 1);
//        }
//        return found;  //返回寻找结果
//    }
//    return false;  //若T为空树，则直接返回false
//}
//
////将顺序存储于数组的二叉树转换为二叉链表存储形式
//btNode* arrCreBiTree(elementType A[], int n, int i)
//{
//    if (i >= n || A[i] == '#')
//    {
//        return NULL;  //数组以外及数组内元素为'#'对应的结点为空
//    }
//    else
//    {
//        btNode* T = new btNode;  //创建新根节点
//        T->data = A[i];          //存入数据
//        T->lChild = NULL;
//        T->rChild = NULL;        //将左右孩子置空
//
//        T->lChild = arrCreBiTree(A, n, 2 * i);
//        T->rChild = arrCreBiTree(A, n, 2 * i + 1);  //利用递归创建左右孩子结点 
//
//        return T;  //返回根节点
//    }
//}
//
////输出从每个叶子结点到根节点的路径
//void leaf2root(btNode* T, stack<btNode*> S)
//{
//    if (T)
//    {
//        S.push(T);
//        if (!T->lChild && !T->rChild)  //若左右孩子均为空，说明是叶子结点
//        {
//            while (!S.empty())  //输出栈中结点，即从叶子结点到根节点的路径
//            {
//                cout << S.top()->data;
//                S.pop();
//                if (!S.empty())
//                {
//                    cout << " -> ";
//                }
//            }
//            cout << endl;
//        }
//        else  //若不是叶子结点，递归调用函数寻找左右子树中的叶子结点
//        {
//            leaf2root(T->lChild, S);
//            leaf2root(T->rChild, S);
//        }
//    }
//}
//
////层次遍历二叉树
//void levelOrder(btNode* T)
//{
//    btNode* p;
//    queue<btNode*> Q;
//    Q.push(T);
//    while (!Q.empty())
//    {
//        p = Q.front();  //取队头
//        cout << p->data << " ";  //打印当前结点值
//        if (p->lChild)
//        {
//            Q.push(p->lChild);  //若有左孩子，则将左孩子入队
//        }
//        if (p->rChild)
//        {
//            Q.push(p->rChild);  //若有右孩子，则将右孩子入队
//        }
//        Q.pop();  //访问并将孩子结点入队后，将该结点出队
//    }
//}
//
////复制一棵二叉树T到T1
//btNode* copyTree(btNode* T)
//{
//    if (T)
//    {
//        btNode* p = new btNode;           //申请新结点
//        p->data = T->data;                //复制数据
//
//        p->lChild = copyTree(T->lChild);  //递归复制左子树
//        p->rChild = copyTree(T->rChild);  //递归复制右子树
//        return p;
//    }
//    else return NULL;  //注意：空节点要返回NULL
//}
//
////交换二叉树中国每个结点的左右孩子指针的值
//void swapChildren(btNode*& T)
//{
//    if (T)
//    {
//        btNode* temp = T->lChild;
//        T->lChild = T->rChild;
//        T->rChild = temp;
//
//        swapChildren(T->lChild);  //递归调用函数交换左子树的左右孩子结点
//        swapChildren(T->rChild);  //递归调用函数交换右孩子的左右孩子结点
//    }
//    else return;
//}
//
////求值为p和q的两个结点的最近公共祖先
//btNode* commonAncestor(btNode* T, elementType p, elementType q)
//{
//    if (!T || T->data == p || T->data == q)
//    {
//        return T;  //若当前节点为空，或者节点的值等于其中一个给定元素值，返回当前节点
//    }
//
//    //递归调用左子树和右子树查找给定元素值的最近公共祖先
//    btNode* lAncestor = commonAncestor(T->lChild, p, q);
//    btNode* rAncestor = commonAncestor(T->rChild, p, q);
//
//    //若左右子树的递归结果都不为空
//    if (lAncestor && rAncestor)
//    {
//        return T;  //说明给定元素值分别位于当前结点的左右子树中
//                   //则该节点即为最近公共祖先
//    }
//
//    //若右子树递归结果为空
//    if (!rAncestor)
//    {
//        return lAncestor;  //说明给定元素值都位于当前结点的左子树中
//                           //则其左子树为最近公共祖先
//    }
//
//    //若左子树递归结果为空
//    if (!lAncestor)
//    {
//        return rAncestor;  //说明给定元素值都位于当前结点的右子树中
//                           //则其右子树为最近公共祖先
//    }
//
//    return NULL;  //若左右子树递归结果均为空，说明二者无公共祖先，返回空
//}
//
//int main()
//{
//	btNode* T;
//	createBiTree("BTdata\\bt261.btr", T);
//    cout << "使用" << "bt261.btr" << "作为测试数据：" << endl;
//    cout << "树中结点 q 和结点 v 的最近公共祖先为：";
//    cout << commonAncestor(T, 'q', 'v')->data;
// 
//
//  
//
//
//    //printInOrder(T, 1);
//    //elementType seqBiTree[] = { '#', '1', '2', '8', '3', '6', '#', '#', '4', '5', '#', '7' };
    /*elementType seqBiTree[] = { '#', 'a',
                               'b', '#',
                               'c', 'i', '#', '#',
                               'd', 'f', 'j', '#', '#', '#', '#', '#', 
                               '#', 'e', 'g', '#', 'k', 'l', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 
                               '#', '#', '#', '#', '#', 'h', '#', '#', '#', '#', 'm', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 
                               '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'n'};
	return 0;*/
//}