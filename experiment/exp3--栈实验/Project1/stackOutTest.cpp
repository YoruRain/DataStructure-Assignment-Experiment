//#include <iostream>
//#include <stack>
//#include <vector>
//using namespace std;
//#define MAXLEN 100
//template <typename T>
//class seqStack
//{
//private:
//	T* data;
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
//int number = 0;
////kind用于记录出栈序列的种类，0表示入栈，1表示出栈
////count数组为待入栈序列，存放的元素表示对栈的剩余操作次数
////n表示入栈序列的长度
////A表示输入的入栈序列
//void allOutputOrder(vector<int>kind, int count[], int n, int A[])
//{
//    if (count[1] >= 1)                      
//    {
//        kind.push_back(0);                  
//        count[1]--;
//		allOutputOrder(kind, count, n, A);  
//        count[1]++;
//        kind.pop_back();
//    }
//    if ((count[0] >= 1) && (count[0] > count[1]))
//    {
//        kind.push_back(1);
//        count[0]--;
//		allOutputOrder(kind, count, n, A);
//        count[0]++;
//        kind.pop_back();
//    }
//    if (kind.size() == 2 * n)
//    {
//        vector<int>::iterator iter;
//        seqStack<int>stk;
//        int j = 0;
//        for (iter = kind.begin();iter != kind.end();iter++)
//        {
//            //cout<<(*iter)<<" ";
//            if (0 == (*iter))
//            {
//                stk.push(A[j]);
//                j++;
//            }
//            else
//            {
//				int x;
//				stk.getTop(x);
//                cout << x << " ";
//                stk.pop(x);
//            }
//        }
//        number++;
//        cout << endl;
//    }
//}
//
//void allOutputOrder7(vector<int>kind, int count[], int n, int A[])
//{
//	if (count[0] >= 1)
//	{
//		kind.push_back(1);
//		count[0]--;
//		allOutputOrder(kind, count, n, A);
//		count[0]++;
//		kind.pop_back();
//	}
//	if ((count[1] >= 1) && (count[1] > count[0]))
//	{
//		kind.push_back(0);
//		count[1]--;
//		allOutputOrder(kind, count, n, A);
//		count[1]++;
//		kind.pop_back();
//	}
//	if (kind.size() == 2 * n)
//	{
//		vector<int>::iterator iter;
//		seqStack<int>stk;
//		int j = 0;
//		for (iter = kind.begin();iter != kind.end();iter++)
//		{
//			//cout<<(*iter)<<" ";
//			if (1 == (*iter))
//			{
//				stk.push(A[j]);
//				j++;
//			}
//			else
//			{
//				int x;
//				stk.getTop(x);
//				cout << x << " ";
//				stk.pop(x);
//			}
//		}
//		number++;
//		cout << endl;
//	}
//}
//
//
//int main()
//{
//    //int n, i;
//    //cout << "please input the number:" << endl;
//    //cin >> n;
//    int A[5] = {1, 2, 3, 4, 5};
//    //cout << "please input the push sequence:" << endl;
//    //for (int i = 0;i < 5;i++)
//    //{
//    //    cin >> A[i];
//    //}
//    int count[2] = { 4,5 };
//    vector<int>kind;
//    kind.push_back(1);
//
//    cout << "the result is:" << endl;
//	allOutputOrder(kind, count, 5, A);
//    cout << "total:" << number << endl;
//    return 0;
//}
