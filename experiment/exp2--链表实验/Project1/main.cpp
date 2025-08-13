#include "linkedList.h"

int main()
{
	char n = 'x';
	linkedList A, B, C;
	while (n)
	{


		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           链表实现以下功能                                |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.在第 i 个结点位置插入值为 x 的结点                                       |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.删除单链表中第 i 个元素结点                                              |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.在一个递增有序的单链表 L 中插入一个值为 x 的元素，并保持其递增有序特性   |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.将单链表 Ｌ 中的奇数项和偶数项（元素值）结点分别放入新的单链表中         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.求两个递增有序单链表 L1 和 L2 中的公共元素，放入新的单链表 L3 中         |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.删除递增有序单链表中的重复元素                                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |7.就地合并递增有序单链表L1、L2                                             |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~7）（输入 Q 退出系统）：";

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
			if (listInsert(A, i, x))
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
			cout << "请输入要删除的位置：";
			cin >> i2;
			if (listDelete(A, i2))
			{
				cout << "删除后表内数据如下：" << endl;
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
			insertIncrsList(A, x3);
			cout << "插入成功！当前表内数据如下：" << endl;
			printList(A);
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
			delRepeatedElem(A);
			cout << "去重后，表内数据为：" << endl;
			printList(A);
			system("pause");
			cout << endl;
			count = 0;
			cout << "现在进行第二组数据的测试：" << endl;
			listInput(B, a62, sizeof(a62) / sizeof(a62[0]));
			cout << "当前表内数据为：" << endl;
			printList(B);
			delRepeatedElem(B);
			cout << "去重后，表内数据为：" << endl;
			printList(B);
			system("pause");
			cout << endl;
			count = 0;
			cout << "现在进行第三组数据的测试：" << endl;
			listInput(C, a63, sizeof(a63) / sizeof(a63[0]));
			cout << "当前表内数据为：" << endl;
			printList(C);
			delRepeatedElem(C);
			cout << "去重后，表内数据为：" << endl;
			printList(C);
			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '7':
		{
			elementType a71[] = { 1, 3, 6, 10, 15, 16, 17, 18, 19, 20 };
			elementType a72[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 18, 20, 30 };
			elementType a73[] = { 1, 3, 6, 10, 15, 16, 17, 18, 19, 20 };
			elementType a74[] = { 2, 4, 5, 7, 8, 9, 12, 22 };
			//elementType a75[] = { NULL };
			elementType a76[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
			cout << "现在进行第一组数据的测试：" << endl;
			listInput(A, a71, sizeof(a71) / sizeof(a71[0]));
			listInput(B, a72, sizeof(a72) / sizeof(a72[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			cout << "合并后，L1表：";
			mergeList(A, B);
			printList(A);
			
			initialList(A);
			initialList(B);
			initialList(C);
			system("pause");
			cout << "现在进行第二组数据的测试：" << endl;
			listInput(A, a73, sizeof(a73) / sizeof(a73[0]));
			listInput(B, a74, sizeof(a74) / sizeof(a74[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			mergeList(A, B);
			cout << "合并后，L1表：";
			printList(A);

			initialList(A);
			initialList(B);
			initialList(C);
			system("pause");
			cout << "现在进行第三组数据的测试：" << endl;
			//listInput(A, a75, sizeof(a75) / sizeof(a75[0]));
			listInput(B, a76, sizeof(a76) / sizeof(a76[0]));
			cout << "L1表：";
			printList(A);
			cout << "L2表：";
			printList(B);
			mergeList(A, B);

			cout << "合并后，L1表：";
			printList(A);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case 'Q':
		case 'q':
			exit(0);
		default:
			cout << "输入有误！请重新输入" << endl;
			break;
		}
	}
}