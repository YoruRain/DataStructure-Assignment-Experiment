//#include<iostream>
//using namespace std;
//
////#define Maxlen 100
//typedef int keyType;
//
//typedef struct elementType
//{
//	keyType key;
//}elementType;
//
////二分查找
//int bin_search(elementType A[], int n, keyType x)
//{
//	int low = 0;
//	int high = n - 1;
//	while (low <= high)
//	{
//		int mid = (low + high) / 2;
//		if (x == A[mid].key)
//		{
//			cout << "查找元素" << x << "成功！表内下标为：" << mid + 1<< endl;
//			return mid;  //查找成功，返回下标
//		}
//		else if(x < A[mid].key)
//		{
//			cout << "比较元素：" << x << " < " << A[mid].key << "（表内第"<< mid + 1 << "号元素），继续在左子表中查找" << endl;
//			high = mid - 1;  //目标元素可能在左子表中，则low不变，high变为mid-1
//		}
//		else
//		{
//			cout << "比较元素：" << x << " > " << A[mid].key << "（表内第" << mid + 1 << "号元素），继续在右子表中查找" << endl;
//			low = mid + 1;   //目标元素可能在右子表中，则high不变，low变为mid+1
//		}
//	}
//	cout << "表内无元素" << x << "，查找失败！" << endl;
//	return -1;  //循环结束，说明表内无目标元素，查找失败，返回-1
//}
//
//int main()
//{
//	elementType A[21];
//	int arr[21] = { 2,3,5,7,8,10,12,15,18,20,22,25,30,35,40,45,50,55,60, 80,100 };
//	for (int i = 0; i < 21; i++)
//	{
//		A[i].key = arr[i];
//	}
//	int x;
//
//	cout << "现在进行第二组数据测试。使用数据表：\n(";
//	for (int i = 0; i < 21; i++)
//	{
//		cout << A[i].key;
//		if (i < 20)
//		{
//			cout << ", ";
//		}
//		else
//		{
//			cout << ")" << endl;
//		}
//	}
//	while (1)
//	{
//		cout << "请输入要查找的元素（输入-999退出）：";
//		cin >> x;
//		if (x == -999)
//		{
//			break;
//		}
//		bin_search(A, 21, x);
//
//		cout << endl;
//	}
//	return 0;
//}