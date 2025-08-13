#include "seqStack.h"
#include "linkedStack.h"

int main()
{
	char n = '7';
	while (n)
	{


		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           顺序栈实现以下功能                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.实现将10进制数转换为x进制数，2<=x<=36                                    |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.对以字符串形式读入的表达式S，判断其中的各括号是否匹配                    |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.假设栈的输入序列为1、2、3、...、n，输出其所有可能的出栈序列              |" << endl;
		cout << "             |___________________________________________________________________________| " << endl;
		cout << "             |                             链栈实现以下功能                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.实现将10进制数转换为x进制数，2<=x<=36                                    |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.对以字符串形式读入的表达式S，判断其中的各括号是否匹配                    |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.假设栈的输入序列为1、2、3、...、n，输出其所有可能的出栈序列              |" << endl;
		cout << "             |___________________________________________________________________________| " << endl;
		cout << "             |                                 拓展实验                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |A.假设栈的输入序列为1、2、3、...、n，判定给定序列是否是此栈合法的输出序列  |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~6，A）（输入 Q 退出系统）：";


		cin >> n;
		switch (n)
		{
		case '1':
		{
			int n, x;
			cout << "请输入一个十进制数：";
			cin >> n;
			cout << "请输入转换的进制数：";
			cin >> x;
			seqDec2Base(n, x);
			system("pause");
			system("cls");
			break;
		}
		case '2':
		{
			char str[100];
			cout << "请输入表达式：";
			cin >> str;
			if(seqBracketMatch(str))
			{
				cout << "该表达式中，各括号相互匹配" << endl;
			}
			else
			{
				cout << "该表达式中，存在不匹配的括号" << endl;
			}
			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			int n;
			cout << "请输入数n：";
			cin >> n;
			int* A = new int[n];
			for (int i = 0; i < n; i++)
			{
				A[i] = i + 1;
			}
			int count[2] = { n - 1, n };
			vector<int>kind;
			kind.push_back(1);

			cout << "所有合法输出序列如下：" << endl;
			seqAllOutputOrder(kind, count, n, A);
			delete[]A;
			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			int n, x;
			cout << "请输入一个十进制数：";
			cin >> n;
			cout << "请输入转换的进制数：";
			cin >> x;
			linkedDec2Base(n, x);
			system("pause");
			system("cls");
			break;
		}
		case '5':
		{
			char str[100];
			cout << "请输入表达式：";
			cin >> str;
			if (linkedBracketMatch(str))
			{
				cout << "该表达式中，各括号相互匹配" << endl;
			}
			else
			{
				cout << "该表达式中，存在不匹配的括号" << endl;
			}
			system("pause");
			system("cls");
			break;
		}
		case '6':
		{
			int n;
			cout << "请输入数n：";
			cin >> n;
			int* A = new int[n];
			for (int i = 0; i < n; i++)
			{
				A[i] = i + 1;
			}
			int count[2] = { n - 1, n };
			vector<int>kind;
			kind.push_back(1);

			cout << "所有合法输出序列如下：" << endl;
			linkedAllOutputOrder(kind, count, n, A);
			delete[]A;
			system("pause");
			system("cls");
			break;
		}
		case 'A':
		case 'a':
		{
			int n;
			cout << "请输入数n：";
			cin >> n;
			int* A = new int[n];
			cout << "请输入一个序列：";
			for (int i = 0; i < n; i++)
			{
				cin >> A[i];
			}
			if (legalOutputSequence(n, A))

			{
				cout << "该序列为合法序列" << endl;
			}
			else
			{
				cout << "该序列不是合法序列" << endl;
			}
			delete[]A;
			system("pause");
			system("cls");
			break;
		}
		case 'Q':
		case 'q':
			cout << "已退出系统！" << endl;
			exit(0);
		default:
			cout << "输入有误！请重新输入" << endl;
			break;

		}
	}
}