//#include<iostream>
//using namespace std;
//
//#define MAXLEN 100
//
////利用模板类定义顺序栈结构
//template <typename T>
//class seqStack
//{
//private:
//	T *data;
//	int top;
//
//public:
//	//构造函数
//	seqStack()
//	{
//		this->top = -1;
//		this->data = new T[MAXLEN];  //动态分配长度为MAXLEN的数组
//	}
//
//	//析构函数
//	~seqStack()
//	{
//		delete[]data;  //释放数组内存
//	}
//
//	//判断栈是否为空
//	bool stackEmpty()
//	{
//		if (this->top == -1)
//		{
//			return true;
//		}
//		else return false;
//	}
//
//	int getSize()
//	{
//		return this->top + 1;
//	}
//
//	//取栈顶元素
//	bool getTop(T& x)
//	{
//		if (this->stackEmpty())
//		{
//			//cout << "空栈，取栈顶失败！" << endl;
//			return false;
//		}
//		else
//		{
//			x = this->data[this->top];
//			return true;
//		}
//	}
//
//	//判断栈是否已满
//	bool stackFull()
//	{
//		if (this->top == MAXLEN - 1)
//		{
//			return true;
//		}
//		else return false;
//	}
//
//	//入栈
//	bool push(T x)
//	{
//		if (this->stackFull())
//		{
//			cout << "栈已满，入栈失败！" << endl;
//			return false;
//		}
//		else
//		{
//			this->top++;
//			this->data[this->top] = x;
//			return true;
//		}
//	}
//
//	bool pop(T& x)
//	{
//		if (this->stackEmpty())
//		{
//			return false;
//		}
//		else
//		{
//			x = this->data[this->top];
//			this->top--;
//			return true;
//		}
//	}
//
//	void printStack()
//	{
//		if (this->top == -1)
//		{
//			cout << "栈为空栈" << endl;
//		}
//		else
//		{
//			for (int i = 0; i <= this->top; i++)
//			{
//				cout << this->data[i] << " " << endl;
//			}
//			cout << endl;
//		}
//	}
//};
//
//////顺序栈存储定义
////typedef struct sStack
////{
////	elementType data[MAXLEN];
////	int top;
////}seqStack;
////
//////栈初始化
////void initialStack(seqStack& S)
////{
////	S.top = -1;
////}
////
//////判断栈是否为空
////bool stackEmpty(seqStack& S)
////{
////	if (S.top == -1)
////	{
////		return true;
////	}
////	else return false;
////}
////
//////取栈顶元素
////bool getTop(seqStack& S, elementType& x)
////{
////	if (stackEmpty(S))
////	{
////		//cout << "空栈，取栈顶失败！" << endl;
////		return false;
////	}
////	else
////	{
////		x = S.data[S.top];
////		return true;
////	}
////}
////
//////判断栈是否已满
////bool stackFull(seqStack& S)
////{
////	if (S.top == MAXLEN - 1)
////	{
////		return true;
////	}
////	else return false;
////}
////
//////入栈
////bool push(seqStack& S, elementType x)
////{
////	if (stackFull(S))
////	{
////		cout << "栈已满，入栈失败！" << endl;
////		return false;
////	}
////	else
////	{
////		S.top++;
////		S.data[S.top] = x;
////		return true;
////	}
////}
////
////bool pop(seqStack& S, elementType& x)
////{
////	if (stackEmpty(S))
////	{
////		return false;
////	}
////	else
////	{
////		x = S.data[S.top];
////		S.top--;
////		return true;
////	}
////}
////
////void printStack(seqStack& S)
////{
////	if (S.top == -1)
////	{
////		cout << "栈为空栈" << endl;
////	}
////	else
////	{
////		for (int i = 0; i <= S.top; i++)
////		{
////			cout << S.data[i] << " " << endl;
////		}
////		cout << endl;
////	}
////}
//
////利用顺序栈实现将10进制数转换为x进制数
//bool seqDec2Base(int n, int x)
//{
//	int n0 = n;
//	if (x < 2 || x > 36)
//	{
//		cout << "进制输入错误！" << endl;
//		return false;
//	}
//
//	//定义字符数组，便于转换为进制数高于10的进制
//	const char* num = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//	seqStack<char> S;
//	int mod;
//	while (n != 0)
//	{
//		mod = n % x;       //将n除以x取余数到mod
//		S.push(num[mod]); //将余数转换为字符并入栈
//		n /= x;            //除以x取商，存入n
//	}
//	char m;
//	cout << "十进制数" << n0 << "在" << x << "进制下表示为：";
//	while (!S.stackEmpty())
//	{
//		S.pop(m);  //依次取栈顶元素存入m，出栈
//		cout << m;  //打印余数
//	}
//	cout << endl;
//	return true;
//}
//
//bool seqBracketMatch(const char* str)
//{
//	seqStack<char> S;          //创建顺序栈，用于存储字符串中的左括号
//	while (*str != '\0') //依次扫描字符串中的字符
//	{
//		char t;
//		S.getTop(t);  //取栈顶元素，存于变量 t 中
//		if (*str == '{' || *str == '[' || *str == '(')
//		{
//			S.push(*str);  //若字符为左括号，则入栈
//			cout << "左括号 " << *str << " 已入栈！" << endl;
//		}
//		if ((*str == '}' && t == '{') || (*str == ']' && t == '[') || (*str == ')' && t == '('))
//		{
//			S.pop(t);  //若字符为右括号，且栈顶元素为与之匹配的左括号，则将左括号出栈
//			cout << "一对括号：" << t << " 与 " << *str << "已出栈！" << endl;
//		}
//		str++;  //字符后移
//	}
//	return S.stackEmpty();  //若栈空，说明字符串中的括号相互匹配，返回 true；反之则不匹配，返回false
//}
//
//
//bool legalOutputSequence(int n, int A[])
//{
//	seqStack<int> S;  //创建栈
//	int i = 1;        //用于表示输入序列
//	int j = 0;        //用于表示待检测序列数组下标
//	int t;            //用于存储栈顶元素
//	while (i <= n + 1 && j < n)  //当输入序列未输入完且数组未遍历完时
//	{
//		S.getTop(t);  //取栈顶
//		if (A[j] == t) //使其与 A[j] 比较
//		{
//			S.pop(t); //若相等，出栈
//			j++;       //数组下标后移
//		}
//		else
//		{
//			S.push(i); //若不相等，则将输入序列元素入栈
//			i++;        //并后移序列
//		}
//	}
//	if (S.stackEmpty())  //判断循环完毕后，栈是否为空
//	{
//		return true;  //若为空，则输出序列合法
//	}
//	else
//	{
//		return false;  //若不为空，则输出序列非法
//	}
//}
//
//void func(seqStack<char> kind, int count[], int n)
//{
//	char x;
//	if (count[1] >= 1)
//	{
//		kind.push('1');
//		count[1]--;
//		func(kind, count, n);
//		count[1]++;
//		
//		kind.pop(x);
//	}
//	if (count[0] >= 1 && count[0] > count[1])
//	{
//		kind.push('0');
//		count[0]--;
//		func(kind, count, n);
//		count[0]++;
//		kind.pop(x);
//	}
//	if (kind.getSize() == 2 * n)
//	{
//		kind.printStack();
//	}
//}
//
////int main()
////{
////	int count[2] = { 5, 4 };
////	seqStack<char>kind;
////	kind.push('1');
////	//func(kind, count, 5);
////	return 0;
////}