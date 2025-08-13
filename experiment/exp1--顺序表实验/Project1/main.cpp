#include"seqList.h"
int main()
{
	char n = '7';
	seqList A, B, C;
	while (n)
	{
		

		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           顺序表实现以下功能                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.在第 i 个结点位置插入值为 x 的结点                                       |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.删除顺序表中第 i 个元素结点                                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.在一个递增有序的顺序表 L 中插入一个值为 x 的元素，并保持其递增有序特性   |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.将顺序表 Ｌ 中的奇数项和偶数项（元素值）结点分别放入新的顺序表中         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.求两个递增有序顺序表 L1 和 L2 中的公共元素，放入新的顺序表 L3 中         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.删除递增有序顺序表中的重复元素，并统计移动元素次数                       |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |A.实现并集操作 C = A ∪ B                                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |B.实现交集操作 C = A ∩ B                                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |C.实现补集操作 A = A - B                                                   |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |D.判断 A 是否为 B 的补集                                                   |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |E.求等长序列 A、B 的中位数                                                 |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~6，A~E）（输入 Q 退出系统）：";

		initialList(A);
		initialList(B);
		initialList(C);

		cin >> n;
		switch (n)
		{
		case '1':
		{
			cout << "请输入表长，系统将随机生成数据在100以内的顺序表：";
			int num;
			cin >> num;
			rndCList(A, num, 100);
			cout << "随机生成表数据如下：" << endl;
			printList(A);

			elementType x;
			int i;
			cout << "请输入要插入的数：";
			cin >> x;
			cout << "请输入要插入的位置：";
			cin >> i;
			if (insertList(A, i, x))
			{
				cout << "插入成功！当前表内数据如下：" << endl;
				printList(A);
			}
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '2':
		{
			cout << "请输入表长，系统将随机生成数据在100以内的顺序表：";
			int num2;
			cin >> num2;
			rndCList(A, num2, 100);
			cout << "随机生成表数据如下：" << endl;
			printList(A);

			int i2;
			elementType x2;
			cout << "请输入要删除的位置：";
			cin >> i2;
			if (listDelete(A, i2, x2))
			{
				cout << "删除的数据为：" << x2 << "，删除后表内数据如下：" << endl;
				printList(A);
			}
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			elementType a3[] = { 10,20,30,40,50,60,70,80,90,100 };
			listInput(A, a3, sizeof(a3) / sizeof(a3[0]));
			cout << "当前表内数据如下：" << endl;
			printList(A);
			cout << "请输入要插入的数：";
			elementType x3;
			cin >> x3;
			if (increasingListInsert(A, x3))
			{
				cout << "插入成功！当前表内数据如下：" << endl;
				printList(A);
			}
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			elementType a41[] = { 1,2,3,4,5,6,7,8,9,10,20,30,40,50,60 };
			elementType a42[] = { 10,20,30,40,50,60,70,80,90,100 };
			cout << "现在进行第一组数据的测试：" << endl;
			listInput(A, a41, sizeof(a41) / sizeof(a41[0]));
			divideList(A, B, C);

			system("pause");
			cout << "现在进行第二组数据的测试：" << endl;
			initialList(A);
			initialList(B);
			initialList(C);
			listInput(A, a42, sizeof(a42) / sizeof(a42[0]));
			divideList(A, B, C);
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '5':
		{
			elementType a51[] = { 1, 3, 6, 10, 15, 16, 17, 18, 19, 20 };
			elementType a52[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 18, 20, 30 };
			elementType a53[] = { 1, 3, 6, 10, 15, 16, 17, 18, 19, 20 };
			elementType a54[] = { 2, 4, 5, 7, 8, 9, 12, 22 };
			//elementType a55[] = { NULL };
			elementType a56[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
			cout << "现在进行第一组数据的测试：" << endl;
			listInput(A, a51, sizeof(a51) / sizeof(a51[0]));
			listInput(B, a52, sizeof(a52) / sizeof(a52[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			if (intersectList(A, B, C))
			{
				cout << "L3表：";
				printList(C);
			}
			initialList(A);
			initialList(B);
			initialList(C);
			system("pause");
			cout << "现在进行第二组数据的测试：" << endl;
			listInput(A, a53, sizeof(a53) / sizeof(a53[0]));
			listInput(B, a54, sizeof(a54) / sizeof(a54[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			if (intersectList(A, B, C))
			{
				cout << "L3表：";
				printList(C);
			}
			initialList(A);
			initialList(B);
			initialList(C);
			system("pause");
			cout << "现在进行第三组数据的测试：" << endl;
			//listInput(A, a55, sizeof(a55) / sizeof(a55[0]));
			listInput(B, a56, sizeof(a56) / sizeof(a56[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			if (intersectList(A, B, C))
			{
				cout << "L3表：";
				printList(C);
			}
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '6':
		{
			elementType a61[] = { 1,2,3,4,5,6,7,8,9 };
			elementType a62[] = { 1,1,2,2,2,3,4,5,5,5,6,6,7,7,8,8,9 };
			elementType a63[] = { 1,2,3,4,5,5,6,7,8,8,9,9,9,9,9 };
			cout << "现在进行第一组数据的测试：" << endl;
			listInput(A, a61, sizeof(a61) / sizeof(a61[0]));
			cout << "当前表内数据为：" << endl;
			printList(A);
			int count = 0;
			DelRepeatedElem(A, count);
			cout << "去重后，表内数据为：" << endl;
			printList(A);
			cout << "移动次数为：" << count << endl;
			system("pause");
			cout << endl;
			count = 0;
			cout << "现在进行第二组数据的测试：" << endl;
			listInput(B, a62, sizeof(a62) / sizeof(a62[0]));
			cout << "当前表内数据为：" << endl;
			printList(B);
			DelRepeatedElem(B, count);
			cout << "去重后，表内数据为：" << endl;
			printList(B);
			cout << "移动次数为：" << count << endl;
			system("pause");
			cout << endl;
			count = 0;
			cout << "现在进行第三组数据的测试：" << endl;
			listInput(C, a63, sizeof(a63) / sizeof(a63[0]));
			cout << "当前表内数据为：" << endl;
			printList(C);
			DelRepeatedElem(C, count);
			cout << "去重后，表内数据为：" << endl;
			printList(C);
			cout << "移动次数为：" << count << endl;
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case 'A':
		case 'a':
		{
			elementType A1[] = { 1,3,5,7,9,11,13 };
			elementType A2[] = { 2,3,5,7,11,13,17 };
			listInput(A, A1, sizeof(A1) / sizeof(A1[0]));
			listInput(B, A2, sizeof(A2) / sizeof(A2[0]));
			cout << "A表：";
			printList(A);
			cout << "B表：";
			printList(B);
			unionList(A, B, C);
			cout << "C表：";
			printList(C);
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case 'B':
		case 'b':
		{
			elementType B1[] = { 1,3,5,7,9,11,13 };
			elementType B2[] = { 2,3,5,7,11,13,17 };
			listInput(A, B1, sizeof(B1) / sizeof(B1[0]));
			listInput(B, B2, sizeof(B2) / sizeof(B2[0]));
			cout << "A表：";
			printList(A);
			cout << "B表：";
			printList(B);
			intersectList(A, B, C);
			cout << "C表：";
			printList(C);
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case 'C':
		case 'c':
		{
			elementType C1[] = { 1,2,3,4,5,6,7,8,9,10 };
			elementType C2[] = { 1,3,5,7,9 };
			listInput(A, C1, sizeof(C1) / sizeof(C1[0]));
			listInput(B, C2, sizeof(C2) / sizeof(C2[0]));
			cout << "A表：";
			printList(A);
			cout << "B表：";
			printList(B);
			supList(A, B);
			cout << "求补后，A表：";
			printList(A);
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case 'D':
		case 'd':
		{
			elementType D1[] = { 1,2,3,4,5,6,7,8,9,10 };
			elementType D2[] = { 1,3,5,7,9 };
			elementType D3[] = { 5,7,11,15,19,20 };
			listInput(A, D1, sizeof(D1) / sizeof(D1[0]));
			listInput(B, D2, sizeof(D2) / sizeof(D2[0]));
			listInput(C, D3, sizeof(D3) / sizeof(D3[0]));
			cout << "A表：";
			printList(A);
			cout << "B表：";
			printList(B);
			cout << "C表：";
			printList(C);
			if (isSubset(B, A))
			{

				cout << "B 表是 A 表的子集" << endl;
			}
			else
			{
				cout << "B 表不是 A 表的子集" << endl;
			}
			if (isSubset(C, A))
			{
				cout << "C 表是 A 表的子集" << endl;
			}
			else
			{
				cout << "C 表不是 A 表的子集" << endl;
			}
			cout << endl;
			system("pause");
			system("cls");
			break;
		}

		case 'E':
		case 'e':
		{
			elementType E1[] = { 1,2,5,8,10,16 };
			elementType E2[] = { 3,6,12,14,18,20 };
			listInput(A, E1, sizeof(E1) / sizeof(E1[0]));
			listInput(B, E2, sizeof(E2) / sizeof(E2[0]));
			cout << "A表：";
			printList(A);
			cout << "B表：";
			printList(B);
			cout << "两表中位数为：" << median(A, B) << endl;
			cout << endl;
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


	return 0;
}
