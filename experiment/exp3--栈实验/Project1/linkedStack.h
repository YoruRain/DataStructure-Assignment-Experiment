#pragma once
#include<iostream>
#include<vector>
using namespace std;

//定义结点结构
template<typename T>
struct linkedNode
{
	T data;
	linkedNode<T>* next;
};

//利用模板类定义链栈结构
template<typename T>
class linkedStack
{
private:
	linkedNode<T>* top;

public:
	//构造函数
	linkedStack()
	{
		top = NULL;
	}

	//析构函数
	~linkedStack()
	{
		linkedNode<T>* u;
		while (top)
		{
			u = top;
			top = top->next;
			delete u;
		}
	}

	//判断栈是否为空
	bool stackEmpty()
	{
		if (this->top == NULL)
		{
			return true;
		}
		else return false;
	}

	//取栈顶元素
	bool getTop(T& x)
	{
		if (this->top == NULL)
		{
			return false;
		}
		else
		{
			x = this->top->data;
			return true;
		}
	}

	//入栈
	void push(T x)
	{
		linkedNode<T>* S = new linkedNode<T>;
		S->data = x;
		S->next = this->top;
		this->top = S;
	}

	//出栈
	bool pop(T& x)
	{
		if (this->top == NULL)
		{
			return false;
		}
		else
		{
			linkedNode<T>* u = this->top;
			x = this->top->data;
			u = this->top;
			this->top = this->top->next;
			delete u;
			return true;
		}
	}

	void printStack()
	{
		if (stackEmpty())
		{
			cout << "栈为空栈" << endl;
		}
		else
		{
			linkedNode<T>* t = this->top->next;
			while (t)
			{
				cout << t->data << " ";
				t = t->next;
			}
			cout << endl;
		}
	}

};

//利用链栈实现将10进制数转换为x进制数
bool linkedDec2Base(int n, int x)
{
	int n0 = n;
	if (x < 2 || x > 36)
	{
		cout << "进制输入错误！" << endl;
		return false;
	}

	//定义字符数组，便于转换为进制数高于10的进制
	const char* num = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	linkedStack<char> L;  //创建链栈
	int mod;
	while (n != 0)
	{
		mod = n % x;        //将n除以x取余数到mod
		L.push(num[mod]);  //将余数转换为字符并入栈
		n /= x;             //除以x取商，存入n
	}
	char m;
	cout << "十进制数" << n0 << "在" << x << "进制下表示为：";
	while (!L.stackEmpty())
	{
		L.pop(m);  //依次取栈顶元素存入m，出栈
		cout << m;  //打印余数
	}
	cout << endl;
	return true;
}

////对以字符串形式读入的表达式S，判断其中的各括号是否匹配
bool linkedBracketMatch(const char* str)
{
	linkedStack<char> L;       //创建顺序栈，用于存储字符串中的左括号
	int rBracketNum = 0;       //记录尚未匹配的右括号的数量
	while (*str != '\0') //依次扫描字符串中的字符
	{
		char t = '\0';
		L.getTop(t);  //取栈顶元素，存于变量 t 中
		if (*str == '{' || *str == '[' || *str == '(')
		{
			L.push(*str);  //若字符为左括号，则入栈
			//cout << "左括号 " << *str << " 已入栈！" << endl;
		}
		if (*str == '}' || *str == ']' || *str == ')')
		{
			rBracketNum++;  //当扫描到右括号时，计数器+1
		}
		if ((*str == '}' && t == '{') || (*str == ']' && t == '[') || (*str == ')' && t == '('))
		{
			L.pop(t);  //若字符为右括号，且栈顶元素为与之匹配的左括号，则将左括号出栈
			rBracketNum--;  //左右括号匹配，计数器-1
			//cout << "一对括号：" << t << " 与 " << *str << "已出栈！" << endl;
		}
		str++;  //字符后移
	}
	return (L.stackEmpty() && rBracketNum == 0);  //若栈空且无未匹配的右括号，说明字符串中的括号相互匹配；否则不匹配
}

void linkedAllOutputOrder(vector<int>kind, int count[], int n, int A[])
{
	if (count[0] >= 1)
	{
		kind.push_back(1);
		count[0]--;
		linkedAllOutputOrder(kind, count, n, A);
		count[0]++;
		kind.pop_back();
	}
	if ((count[1] >= 1) && (count[1] > count[0]))
	{
		kind.push_back(0);
		count[1]--;
		linkedAllOutputOrder(kind, count, n, A);
		count[1]++;
		kind.pop_back();
	}
	if (kind.size() == 2 * n)
	{
		vector<int>::iterator iter;
		linkedStack<int>stk;
		int j = 0;
		for (iter = kind.begin();iter != kind.end();iter++)
		{
			//cout<<(*iter)<<" ";
			if (1 == (*iter))
			{
				stk.push(A[j]);
				j++;
			}
			else
			{
				int x;
				stk.pop(x);
				cout << x << " ";
			}
		}
		cout << endl;
	}
}
