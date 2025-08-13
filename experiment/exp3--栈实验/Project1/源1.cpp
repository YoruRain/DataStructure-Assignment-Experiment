//#include<iostream>
//using namespace std;
//
//
//template<typename T>
//struct linkedNode
//{
//	T data;
//	linkedNode<T>* next;
//};
//
//template<typename T>
//class linkedStack
//{
//private:
//	linkedNode<T>* top;
//
//public:
//	linkedStack()
//	{
//		top = NULL;
//	}
//
//	~linkedStack()
//	{
//		linkedNode<T>* u;
//		while (top)
//		{
//			u = top;
//			top = top->next;
//			delete u;
//		}
//	}
//
//	//判断栈是否为空
//	bool stackEmpty()
//	{
//		if (this->top == NULL)
//		{
//			return true;
//		}
//		else return false;
//	}
//
//	//取栈顶元素
//	bool getTop(T& x)
//	{
//		if (this->top == NULL)
//		{
//			return false;
//		}
//		else
//		{
//			x = this->top->data;
//			return true;
//		}
//	}
//
//	//入栈
//	void push(T x)
//	{
//		linkedNode<T>* S = new linkedNode<T>;
//		S->data = x;
//		S->next = this->top;
//		this->top = S;
//	}
//
//	//出栈
//	bool pop(T& x)
//	{
//		if (this->top == NULL)
//		{
//			return false;
//		}
//		else
//		{
//			linkedNode<T>* u = this->top;
//			x = this->top->data;
//			u = this->top;
//			this->top = this->top->next;
//			delete u;
//			return true;
//		}
//	}
//
//	void printStack()
//	{
//		if (stackEmpty())
//		{
//			cout << "栈为空栈" << endl;
//		}
//		else
//		{
//			linkedNode<T>* t = this->top->next;
//			while (t)
//			{
//				cout << t->data << " ";
//				t = t->next;
//			}
//			cout << endl;
//		}
//	}
//
//};
//
////struct lsNode
////{
////	elementType data;
////	struct lsNode* next;
////};
////typedef lsNode node;
//////初始化栈
////void initialStack(node*& top)
////{
////	top = NULL;
////}
////
//////判断栈是否为空
////bool stackEmpty(node* top)
////{
////	if (top == NULL)
////	{
////		return true;
////	}
////	else return false;
////}
////
//////取栈顶元素
////bool getTop(node* top, elementType& x)
////{
////	if (top == NULL)
////	{
////		return false;
////	}
////	else
////	{
////		x = top->data;
////		return true;
////	}
////}
////
//////入栈
////void push(node*& top, elementType x)
////{
////	node* S = new node;
////	S->data = x;
////	S->next = top;
////	top = S;
////}
////
//////出栈
////bool pop(node*& top, elementType& x)
////{
////	node* u;
////	if (top == NULL)
////	{
////		return false;
////	}
////	else
////	{
////		x = top->data;
////		u = top;
////		top = top->next;
////		delete u;
////		return true;
////	}
////}
////
////void destroyStack(node*& top)
////{
////	node* p = top, * u;
////	while (p)
////	{
////		u = p;
////		p = p->next;
////		delete u;
////	}
////	top = NULL;
////}
//
////利用链栈实现将10进制数转换为x进制数
//bool linkedDec2Base(int n, int x)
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
//	linkedStack<char> L;  //创建链栈
//	int mod;
//	while (n != 0)
//	{
//		mod = n % x;        //将n除以x取余数到mod
//		L.push(num[mod]);  //将余数转换为字符并入栈
//		n /= x;             //除以x取商，存入n
//	}
//	char m;
//	cout << "十进制数" << n0 << "在" << x << "进制下表示为：";
//	while (!L.stackEmpty())
//	{
//		L.pop(m);  //依次取栈顶元素存入m，出栈
//		cout << m;  //打印余数
//	}
//	cout << endl;
//	return true;
//}
//
//bool linkedBracketMatch(const char* str)
//{
//	linkedStack<char> L; //创建顺序栈，用于存储字符串中的左括号
//	while (*str != '\0') //依次扫描字符串中的字符
//	{
//		char t;
//		L.getTop(t);  //取栈顶元素，存于变量 t 中
//		if (*str == '{' || *str == '[' || *str == '(')
//		{
//			L.push(*str);  //若字符为左括号，则入栈
//			cout << "左括号 " << *str << " 已入栈！" << endl;
//		}
//		if ((*str == '}' && t == '{') || (*str == ']' && t == '[') || (*str == ')' && t == '('))
//		{
//			L.pop(t);  //若字符为右括号，且栈顶元素为与之匹配的左括号，则将左括号出栈
//			cout << "一对括号：" << t << " 与 " << *str << "已出栈！" << endl;
//		}
//		str++;  //字符后移
//	}
//
//	return L.stackEmpty();  //若栈空，说明字符串中的括号相互匹配，结果为true；反之则不匹配，结果为false
//}
//
//
//int main2()
//{
//	cout << linkedBracketMatch("{[(})]");
//	return 0;
//}