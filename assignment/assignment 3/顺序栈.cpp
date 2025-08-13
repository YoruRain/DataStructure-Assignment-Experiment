//seqStack.h
//--顺序栈的定义和运算实现

#include <iostream>
using namespace std;

//-----------------------------------------------------------------------
//定义符号
#define MAXLEN 100
typedef int elementType;
//-----------------------------------------------------------------------
//顺序栈存储定义
typedef struct sStack
{
	elementType data[MAXLEN];
	int top;
}seqStack;
//-----------------------------------------------------------------------
//1. 栈初始化
void initialStack(seqStack& S)
{
	S.top = -1;
}
//-----------------------------------------------------------------------
//2. 判断栈空
bool stackEmpty(seqStack& S) //传值、指针、引用
{
	if (S.top == -1)
		return true;
	else
		return false;
}
//-----------------------------------------------------------------------
//3. 取栈顶元素
bool getTop(seqStack& S, elementType& x)
{
	if (stackEmpty(S))
		return false; //空栈，返回false
	else
	{
		x = S.data[S.top];
		return true;  //取得栈顶，返回true；取得的值有 x 传递。
	}
}
//-----------------------------------------------------------------------
//4. 判断栈满
bool stackFull(seqStack& S)
{
	if (S.top == MAXLEN - 1)
		return true; //栈满，返回true
	else
		return false; //栈未满，返回false
}

//-----------------------------------------------------------------------
//5. 入栈
bool push(seqStack& S, elementType x)
{
	if (stackFull(S))
		return false; //栈满，不能入栈，返回false
	else
	{
		S.top++; //增加栈顶
		S.data[S.top] = x; //数据入栈
		return true;
	}
}
//-----------------------------------------------------------------------
//6. 出栈
bool pop(seqStack& S, elementType& r) //r带回弹出的元素
{
	if (stackEmpty(S)) //空栈，没元素出栈，返回false
		return false;
	else
	{
		r = S.data[S.top];
		S.top--;
		return true;
	}
}

//打印栈元素
void printStack(seqStack& S)
{
	int i;
	if (S.top == -1)
		cout << "空栈。";
	else
	{
		cout << "栈内元素数：" << S.top + 1 << "。" << endl;
		cout << "栈元素：";
		for (i = 0;i <= S.top;i++)
		{
			cout << S.data[i] << "\t";
		}
	}
	cout << endl << endl;
}

//交互循环压入元素
void createSeqStack(seqStack& S)
{
	elementType x;

	cout << "请输入数据元素(整数，-9999退出):" << endl;
	cout << "x=";
	cin >> x;

	while (x != -9999 && S.top != MAXLEN - 1)   //非结束符，且栈未满，循环入栈
	{
		S.top++;         //增加栈顶
		S.data[S.top] = x; //数据入栈

		cout << "x=";
		cin >> x;
	}
	if (S.top == MAXLEN - 1)
		cout << "栈满，不能再压入元素。" << endl;
}

//随机数循环压入元素开始------------------------------------------------------------------
//随机数创建顺序栈
void rndCStack(seqStack& S)
{
	int i;
	int n, m;
	S.top = -1;  //置为空栈
	cout << "请输入要产生的随机数个数，n=";
	cin >> n;

	if (n > MAXLEN)
	{
		cout << "您要求产生的随机数个数超出了顺序栈长度" << MAXLEN << "，创建顺序栈失败。" << endl;
		return;
	}
	cout << "请输入控制随机数大小参数，比如100以内数，请输入100，m=";
	cin >> m;

	srand((unsigned)time(NULL));	//产生随机数种子
	//srand((unsigned)GetTickCount());	//产生随机数种子
	for (i = 0;i < n;i++)                //随机数写入排序表A[]
	{
		S.top++;
		S.data[i] = rand() % m;
	}
	cout << endl;
}
//随机数循环压入元素结束------------------------------------------------------------------

//bool bracketMatch(const char* str)
//{
//	seqStack S;          //创建顺序栈，用于存储字符串中的左括号
//	initialStack(S);     //初始化栈
//	while (*str != '\0') //依次扫描字符串中的字符
//	{
//		char t;
//		getTop(S, t);  //取栈顶元素，存于变量 t 中
//		if (*str == '{' || *str == '[' || *str == '(')
//		{
//			push(S, *str);  //若字符为左括号，则入栈
//			cout << "左括号 " << *str << " 已入栈！" << endl;
//		}
//		if ((*str == '}' && t == '{') || (*str == ']' && t == '[') || (*str == ')' && t == '('))
//		{
//			pop(S, t);  //若字符为右括号，且栈顶元素为与之匹配的左括号，则将左括号出栈
//			cout << "一对括号：" << t << " 与 " << *str << "已出栈！" << endl;
//		}
//		str++;  //字符后移
//	}
//	return stackEmpty(S);  //若栈空，说明字符串中的括号相互匹配，返回 true；反之则不匹配，返回false
//}

bool legalOutputSequence(int n, elementType A[])
{
	seqStack S;
	initialStack(S);
	int i = 1, j = 0;
	elementType t;
	while (i <= n + 1 && j < n)
	{
		getTop(S, t);
		if (A[j] == t)
		{
			pop(S, t);
			j++;
			cout << t << "已出栈" << endl;
		}
		else
		{
			push(S, i);
			cout << i << "已入栈" << endl;
			i++;
		}
	}
	if (stackEmpty(S))
	{
		cout << "输出序列合法！" << endl;
		return 1;
	}
	else
	{
		cout << "输出序列非法！" << endl;
		return 0;
	}
}

int main()
{
	//const char* str = "({[(im a person)]})";
	//cout << bracketMatch(str);
	elementType A[] = {3, 2, 1, 7, 5, 6, 4};
	legalOutputSequence(7, A);

	return 0;
}