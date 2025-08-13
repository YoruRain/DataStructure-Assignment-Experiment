#include "search.h"

int main()
{
	char n = '#';
	btNode* T = NULL;
	btNode* T1 = NULL;
	elementType a2[] = { 100,150,120,50,70,60,80,170,180,160,110,30,40,35,175 };
	elementType b2[] = { 100,70,60,80,150,120,50,160,30,40,170,180,175,35 };
	int na2 = sizeof(a2) / sizeof(a2[0]);
	int nb2 = sizeof(b2) / sizeof(b2[0]);
	
	elementType x;

	while (n)
	{
		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           查找实现以下功能                                |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.对给出的数据表，分别采用二分查找算法实现查找                             |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.构建二叉排序树，并在其中插入结点                                         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.在二叉排序树中查找指定值的结点                                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.在二叉排序树中删除特定值的结点                                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.对给定的二叉排序树，求出在等概论情况下的平均查找长度                     |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.判断该二叉树是否是二叉排序树（各结点的值均不相同）                       |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~6）（输入 Q 退出系统）：";

		arrCreateBtTree(T, a2, na2);
		arrCreateBtTree(T1, b2, nb2);

		cin >> n;
		switch (n)
		{
		case '1':
		{
			ElementType A[MAXLEN];
			ElementType B[MAXLEN];

			int a[] = { 1,2,3,4,6,7,8,9,10,11,12,13,17,18,19,20,24,25,26,30,35,40,45,50,100 };
			int b[] = { 2,3,5,7,8,10,12,15,18,20,22,25,30,35,40,45,50,55,60, 80,100 };
			int na = sizeof(a) / sizeof(a[0]);
			int nb = sizeof(b) / sizeof(b[0]);
			cout << "现在进行第一组数据测试，使用数据表：\n(";
			for (int i = 0; i < na; i++)
			{
				cout << a[i];
				if (i == na - 1)
				{
					cout << ")";
				}
				else
				{
					cout << ", ";
				}
				A[i].key = a[i];
			}
			while (1)
			{
				cout << "\n请输入查找的元素（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				bin_search(A, na, x);
				cout << endl;
			}

			cout << "现在进行第二组数据测试，使用数据表：\n(";
			for (int i = 0; i < nb; i++)
			{
				cout << b[i];
				if (i == nb - 1)
				{
					cout << ")";
				}
				else
				{
					cout << ", ";
				}
				B[i].key = b[i];
			}
			while (1)
			{
				cout << "\n请输入查找的元素（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				bin_search(B, nb, x);
				cout << endl;
			}
			system("pause");
			system("cls");
			break;
		}

		case '2':
		{

			cout << "现在进行第一组数据测试，使用输入序列：" << endl;
			for (int i = 0; i < na2; i++)
			{
				cout << a2[i] << " ";
			}
			cout << "\n创建完成后，二叉排序树的中序遍历序列如下：" << endl;
			inOrder(T);
			elementType x;
			while (1)
			{
				cout << "\n请输入要插入的元素（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				btNode* p = new btNode{ x, NULL, NULL };
				insert(T, p);
				cout << "\n插入后，排序二叉树的中序遍历序列如下：" << endl;
				inOrder(T);
			}
			
			cout << "\n现在进行第二组数据测试，使用输入序列：" << endl;
			for (int i = 0; i < nb2; i++)
			{
				cout << b2[i] << " ";
			}
			cout << "\n创建完成后，二叉排序树的中序遍历序列如下：" << endl;
			inOrder(T1);
			while (1)
			{
				cout << "\n请输入要插入的元素（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				btNode* p = new btNode{ x, NULL, NULL };
				insert(T1, p);
				cout << "\n插入后，排序二叉树的中序遍历序列如下：" << endl;
				inOrder(T1);
			}

			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			cout << "使用输入序列：" << endl;
			for (int i = 0; i < na2; i++)
			{
				cout << a2[i] << " ";
			}
			cout << "\n二叉排序树的中序遍历序列：" << endl;
			inOrder(T);
			while(1)
			{
				cout << "\n请输入要查找的元素值（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				Search(T, x);
			}
			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			cout << "使用输入序列：" << endl;
			for (int i = 0; i < na2; i++)
			{
				cout << a2[i] << " ";
			}
			cout << "\n二叉排序树的中序遍历序列：" << endl;
			inOrder(T);
			while (1)
			{
				cout << "\n请输入要删除的元素值（输入-999退出）：";
				cin >> x;
				if (x == -999)
				{
					break;
				}
				if(delNode(T, x))
				{
					cout << "删除成功！删除后，二叉排序树的中序遍历序列：" << endl;
					inOrder(T);
				}
				else
				{
					cout << "删除失败！数据表中无元素" << x << endl;
				}
				
			}
			system("pause");
			system("cls");
			break;
		}
		case '5':
		{
			cout << "现在进行第一组数据测试，使用输入序列：" <<endl;
			for (int i = 0; i < na2; i++)
			{
				cout << a2[i] << " ";
			}
			cout << "\n构建的二叉排序树的中序遍历序列：" << endl;
			inOrder(T);
			double tsl = TSL(T, 1);
			cout << "\n二叉排序树的总查找长度：" << tsl << "，平均查找长度：" << tsl / na2 << endl;

			system("pause");
			cout << "现在进行第二组数据测试，使用输入序列：" << endl;
			for (int i = 0; i < nb2; i++)
			{
				cout << b2[i] << " ";
			}
			cout << "\n构建的二叉排序树的中序遍历序列：" << endl;
			inOrder(T1);
			tsl = TSL(T1, 1);
			cout << "\n二叉排序树的总查找长度：" << tsl << "，平均查找长度：" << tsl / nb2 << endl;

			system("pause");
			system("cls");
			break;
		}
		case '6':
		{
			cout << "现在进行第一组数据测试，使用输入序列：" << endl;
			for (int i = 0; i < na2; i++)
			{
				cout << a2[i] << " ";
			}
			cout << "\n构建的二叉排序树的中序遍历序列：" << endl;
			inOrder(T);
			cout << endl;
			display(T);

			system("pause");
			cout << "\n现在进行第二组数据测试，使用输入序列：" << endl;
			for (int i = 0; i < nb2; i++)
			{
				cout << b2[i] << " ";
			}
			cout << "\n构建的二叉排序树的中序遍历序列：" << endl;
			inOrder(T1);
			cout << endl;
			display(T1);

			system("pause\n");
			btNode* Ts[7];
			Ts[6] = new btNode{ 6, NULL, NULL };
			Ts[5] = new btNode{ 5, NULL, NULL };
			Ts[4] = new btNode{ 4, NULL, NULL };
			Ts[3] = new btNode{ 3, Ts[6], NULL };
			Ts[2] = new btNode{ 2, Ts[4], Ts[5] };
			Ts[1] = new btNode{ 1, Ts[2], Ts[3] };
			Ts[0] = NULL;

			cout << "\n某二叉树的中序遍历序列如下：" << endl;
			inOrder(Ts[1]);
			cout << endl;
			display(Ts[1]);
			system("pause");
			system("cls");
			break;
		}
		case 'Q':
		case 'q':
			cout << "已退出系统，谢谢使用！" << endl;
			destroy(T);
			destroy(T1);
			exit(0);
		default:
			cout << "输入有误！请重新输入：" << endl;
			break;
		}
		destroy(T);
		destroy(T1);
	}
	return 0;
}