#include<iostream>
using namespace std;

typedef int elementType;

typedef struct biNode
{
	elementType data;
	struct biNode* lChild, * rChild;
}btNode, *BiTree;

void inPrint(btNode* T)
{
	if (T)
	{
		inPrint(T->lChild);
		cout << T->data << " ";
		inPrint(T->rChild);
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

//void createTree(btNode*& T)
//{
//	int n = 0;
//	cout << "请输入范围n(n >= 1)：";
//	while (true)
//	{
//		cin >> n;
//		if (n >= 1)
//		{
//			break;
//		}
//		cout << "输入有误！请重新输入：";
//	}
//
//}

btNode* createTree(elementType low, elementType high)
{
	elementType mid = (low + high) / 2;  //计算中间下标值
	btNode* p = NULL;  //p默认为空结点
	if (low <= high)   //若low <= high，即low与high间（包括low和high）还存在整数
	{
		p = new btNode;  //申请新结点，存入mid到数据
		p->data = mid;
		p->lChild = createTree(low, mid - 1);  //递归调用函数创建左孩子
		p->rChild = createTree(mid + 1, high); //递归调用函数创建右孩子
	}
	return p;  //若有新结点产生，则返回该新结点；否则返回默认的NULL
}

double ASL(btNode* T, int level, int& len, int& count)
{
	if (T)
	{
		len += level;  //若结点存在，则该结点的查找长度为其层次数
		count++;       //结点数+1
		ASL(T->lChild, level + 1, len, count);  //递归计算左子树中的结点树及其查找长度
		ASL(T->rChild, level + 1, len, count);  //递归计算右子树中的结点树及其查找长度

		return (double)len / count;  //用总查找长度除以总结点树作为平均查找长度
	}
	else return 0;  //空树、空结点返回0
}

int findHash(elementType key[11], elementType x)
{
	int n = x % 11;  //根据散列函数获取地址
	while (n <= 10)
	{
		if (key[n] == x)
		{
			return n;  //若散列表地址对应元素与x相等，则返回下标
		}
		n += 1;  //否则可能发生冲突，继续搜索下一个位置
	}
	return -1;  //若遍历完散列表都未找到匹配元素，说明x不在表中，查找失败，返回-1
}

int main()
{
	btNode* T = createTree(0, 12);
	inPrint(T);

	int total = 0;
	int count = 0;
	double asl = ASL(T, 1, total, count);
	cout << "\ntotal:" << total << " count:" << count << " ASL:" << asl << endl;

	return 0;
}