#include"BiTree.h"

int main()
{
	char n = '#';
	btNode* T = NULL;
	btNode* T1 = NULL;
	while (n)
	{
		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           二叉树实现以下功能                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.按中序次序输出二叉树中各结点的值及其所对应的层次数                       |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.求二叉树的叶子结点数和1度结点数                                          |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.求输入元素x的父节点、兄弟节点和孩子结点                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.求输入元素x在二叉树中的层次                                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.将顺序存储于数组的二叉树转换为二叉链表存储形式                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.输出从每个叶子结点到根节点的路径                                         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |7.层次遍历二叉树                                                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |A.复制一棵二叉树T到T1                                                      |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |B.交换二叉树中每个结点的左右孩子指针的值                                   |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |C.求2个结点在二叉树中的最近公共祖先                                        |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~7，A~C）（输入 Q 退出系统）：";

		cin >> n;
		switch (n)
		{
		case '1':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt15.btr" << endl;
			createBiTree("BTdata\\bt15.btr", T);
			printInOrder(T, 1);

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			printInOrder(T1, 1);

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
			
		case '2':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt261.btr" << endl;
			createBiTree("BTdata\\bt261.btr", T);
			int _leaf = 0;
			int _1degree = 0;
			leafAnd1Degree(T, _leaf, _1degree);
			cout << "叶子结点数：" << _leaf << "   1度结点树：" << _1degree << endl;

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			_leaf = 0;
			_1degree = 0;
			leafAnd1Degree(T1, _leaf, _1degree);
			cout << "叶子结点数：" << _leaf << "   1度结点数：" << _1degree << endl;

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
			
		case '3':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt9.btr" << endl;
			createBiTree("BTdata\\bt9.btr", T);
			cout << "请输入指定元素（树中元素：小写a~i）：";
			char x;
			cin >> x;
			relatedNodes(T, x);

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			cout << "请输入指定元素（树中元素：小写a~u）：";
			cin >> x;
			relatedNodes(T1, x);

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
			
		case '4':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt261.btr" << endl;
			createBiTree("BTdata\\bt261.btr", T);
			cout << "请输入指定元素（树中元素：小写a~z）：";
			char x;
			cin >> x;
			if (!Level(T, x, 1))
			{
				cout << "树中无元素" << x << endl;
			}

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			cout << "请输入指定元素（树中元素：小写a~u）：";
			cin >> x;
			if (!Level(T1, x, 1))
			{
				cout << "树中无元素" << x << endl;
			}

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}

		case '5':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt8.btr" << endl;
			elementType arr1[12] = { '#', '1', '2', '8', '3', '6', '#', '#', '4', '5', '#', '7' };
			cout << "按顺序方式存储的二叉树数组：";
			for (int i = 0; i < 12; i++)
			{
				cout << arr1[i] << " ";
			}
			T = arrCreBiTree(arr1, 12, 1);
			cout << "\n转换完成后，按先序次序遍历该二叉树：" << endl;
			PreOrder(T);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt14.btr" << endl;
			elementType arr2[85] = { '#', 'a',
							   'b', '#',
							   'c', 'i', '#', '#',
							   'd', 'f', 'j', '#', '#', '#', '#', '#',
							   '#', 'e', 'g', '#', 'k', 'l', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#',
							   '#', '#', '#', '#', '#', 'h', '#', '#', '#', '#', 'm', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#',
							   '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'n' };
			cout << "按顺序方式存储的二叉树数组：";
			for (int i = 0; i < 85; i++)
			{
				cout << arr2[i] << " ";
			}
			T1 = arrCreBiTree(arr2, 85, 1);
			cout << "\n转换完成后，按先序次序遍历该二叉树：" << endl;
			PreOrder(T1);
			cout << endl;

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
		case '6':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt261.btr" << endl;
			createBiTree("BTdata\\bt261.btr", T);
			stack<btNode*> S;
			leaf2root(T, S);

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			stack<btNode*> S1;
			leaf2root(T1, S1);

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
		case '7':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt261.btr" << endl;
			createBiTree("BTdata\\bt261.btr", T);
			levelOrder(T);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			levelOrder(T1);

			cout << endl;
			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
		case 'A':
		case 'a':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt15.btr" << endl;
			createBiTree("BTdata\\bt15.btr", T);
			cout << "复制前，先序遍历T：";
			PreOrder(T);
			T1 = copyTree(T);
			cout << "\n复制后，先序遍历T1：";
			PreOrder(T1);

			cout << endl;
			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T);
			cout << "复制前，先序遍历T：";
			PreOrder(T);
			T1 = copyTree(T);
			cout << "\n复制后，先序遍历T1：";
			PreOrder(T1);

			cout << endl;
			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
			
		case 'B':
		case 'b':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt15.btr" << endl;
			createBiTree("BTdata\\bt15.btr", T);
			cout << "交换前，层次遍历T：";
			levelOrder(T);
			swapChildren(T);
			cout << "\n交换后，层次遍历T：";
			levelOrder(T);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			cout << "交换前，层次遍历T：";
			levelOrder(T1);
			swapChildren(T1);
			cout << "\n交换后，层次遍历T：";
			levelOrder(T1);

			cout << endl;
			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
			break;
		}
		case 'C':
		case 'c':
		{
			cout << "现在进行第一组数据测试：使用二叉树bt261.btr" << endl;
			createBiTree("BTdata\\bt261.btr", T);
			cout << "请输入第1个结点元素（树中元素：小写a~z）：";
			char x;
			cin >> x;
			cout << "请输入第2个结点元素（树中元素：小写a~z）：";
			char y;
			cin >> y;
			btNode* ca = commonAncestor(T, x, y);
			if (ca)
			{
				cout << "结点" << x << "和结点" << y << "的最近公共祖先：" << ca->data << endl;
			}
			else
			{
				cout << "结点" << x << "和结点" << y << "无公共祖先" << endl;
			}

			system("pause");
			cout << "现在进行第二组数据测试：使用二叉树bt21.btr" << endl;
			createBiTree("BTdata\\bt21.btr", T1);
			cout << "请输入第1个结点元素（树中元素：小写a~u）：";
			cin >> x;
			cout << "请输入第2个结点元素（树中元素：小写a~u）：";
			cin >> y;
			ca = commonAncestor(T1, x, y);
			if (ca)
			{
				cout << "结点" << x << "和结点" << y << "的最近公共祖先：" << ca->data << endl;
			}
			else
			{
				cout << "结点" << x << "和结点" << y << "无公共祖先" << endl;
			}

			system("pause");
			destroyBiTree(T);
			destroyBiTree(T1);
			system("cls");
		}
			break;
		case 'Q':
		case 'q':
			cout << "已退出系统，谢谢使用！";
			exit(0);
		default:
			cout << "输入有误！请重新输入" << endl;
			break;
		}
	}
}