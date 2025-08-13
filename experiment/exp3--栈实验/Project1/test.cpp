//#include<iostream>
//using namespace std;
//
//const int N = 100;
//int stk[N], maxSize;
//int top = -1;
//int res[N], idx;
//
//void dfs(int m, int n)
//{
//	if (m == 0 && n == 0)
//	{
//		for (int i = 0; i < idx; i++)
//		{
//			cout << res[i];
//		}
//		cout << endl;
//		return;
//	}
//
//	if (m > 0)
//	{
//		res[idx++] = stk[top--];
//		dfs(m - 1, n);
//		top++;
//		idx--;
//	}
//	if (n > m)
//	{
//		stk[++top] = n;
//		dfs(m, n - 1);
//		top--;
//	}
//}
//int main8()
//{
//	maxSize = 5;
//	dfs(5, 5);
//	return 0;
//}