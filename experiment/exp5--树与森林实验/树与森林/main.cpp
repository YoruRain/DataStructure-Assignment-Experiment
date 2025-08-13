#include "treeChildSibling.h"

int main()
{
	char n = '#';
	csNode* T;
	createCsTreeFromFile("tData\\tree11.tre", T);
	csNode* F;
	createCsTreeFromFile("tData\\F20.tre", F);
	while (n)
	{
		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           树与森林实现以下功能                            |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.按先序、后序、层次遍历森林                                               |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.求森林的高度                                                             |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.求森林叶子结点数                                                         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.求森林的度                                                               |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.先序输出结点值及其层次号                                                 |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.输出广义表表示的树                                                       |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~6）（输入 Q 退出系统）：";
		cin >> n;
		switch (n)
		{
		case '1':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			cout << "先序遍历：";
			preOrder(T);
			cout << "\n后序遍历：";
			postOrder(T);
			cout << "\n层次遍历：";
			levelOrder(T);
			cout << endl;

			system("pause");
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			cout << "先序遍历：";
			preOrder(F);
			cout << "\n后序遍历：";
			postOrder(F);
			cout << "\n层次遍历：";
			levelOrder(F);
			cout << endl;

			system("pause");
			system("cls");
			break;
		}
		case '2':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			cout << "树高度：" << height(T) << endl;

			system("pause");
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			cout << "森林高度：" << height(F) << endl;

			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			cout << "叶子结点数：" << leaf(T);
			cout << endl;

			system("pause");
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			cout << "叶子结点数：" << leaf(F);
			cout << endl;

			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			int w = 0;
			width(T, w);
			cout << "树的度：" << w << endl;

			system("pause");
			w = 0;
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			width(F, w);
			cout << "森林的度：" << w << endl;
			system("pause");
			system("cls");
			break;
		}
		case '5':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			printNodesAndLevel(T);
			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			printNodesAndLevel(F);
			system("pause");
			system("cls");
			break;
		}
		case '6':
		{
			cout << "现在进行第一组数据测试：使用树tree11.tre" << endl;
			genList(T);
			cout << endl;

			system("pause");
			cout << "现在进行第二组数据测试：使用森林F20.tre" << endl;
			genList(F);
			system("pause");
			system("cls");
			break;
		}
		case 'Q':
		case 'q':
		{
			cout << "已退出系统，谢谢使用！" << endl;
			destroy(T);
			destroy(F);
			exit(0);
		}
		default:
			cout << "输入有误！请重新输入" << endl;
			break;
		}
	}
	return 0;
}