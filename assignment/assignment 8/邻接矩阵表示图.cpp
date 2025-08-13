#include<iostream>
using namespace std;

#define INF 65535
#define MaxVerNum 100
typedef char elementType;
typedef int cellType;
typedef enum{UDG, UDN, DG, DN} GraphKind;

typedef struct GraphAdjMatrix
{
	elementType Data[MaxVerNum];
	cellType AdjMatrix[MaxVerNum][MaxVerNum];
	int VerNum;
	int ArcNum;
	GraphKind gKind;
}Graph;

//分别求解有向图G中顶点vi的入度、出度和度
void mGraphDegree(Graph &G, int i)
{
	int in = 0, out = 0;                  //入度、出度计数器
	for (int j = 0; j < G.VerNum; j++)
	{
		if (G.AdjMatrix[i-1][j] == 1)
		{
			out++;                        //出度为第i行中1的个数
		}
		if (G.AdjMatrix[j][i-1] == 1)
		{
			in++;                         //入度为第i列中1的个数
		}
	}
	//度数为入度与出度之和
	cout << "顶点v"  << i << "的出度为：" << out << "，入度为：" << in << "，度为：" << in + out << endl;
}

//实现用邻接矩阵存储的图G的firstAdj(G, v)函数
int firstAdj(Graph& G, int v)
{
	for (int i = 0; i < MaxVerNum; i++)  //对顶点v所在行进行遍历
	{
		if (G.AdjMatrix[v - 1][i] == 1)
		{
			return i + 1;                //若元素为1，则返回顶点编号（下标+1）
		}
	}
	return 0;                            //若所在行没有元素为1，则返回0
}

//实现用邻接矩阵存储的图G的nextAdj(G, v, w)函数
int nextAdj(Graph& G, int v, int w)
{
	for (int i = w; i < MaxVerNum; i++)  //从顶点v所在行的第(w+1)个元素开始向后遍历
	{
		if (G.AdjMatrix[v - 1][i] == 1)
		{
			return i + 1;                //若元素为1，则返回顶点编号（下标+1）
		}
	}
	return 0;                            //若所在行没有元素为1，则返回0
}

//以判断用邻接矩阵表示的图G是否是无向图
bool isUDG(Graph& G, int n)
{
	//判断图是否为无向图，即判断其邻接矩阵是否为对称矩阵
	//不妨遍历下三角矩阵，判断其中各元素是否与上三角中对应元素相等
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < i; j++)
		{
			if (G.AdjMatrix[i][j] != G.AdjMatrix[j][i])
			{
				return false;
			}
		}
	}
	return true;
}

//判断选择的最小边的两个顶点的连通分量编号是否相同
while (conVerID[minEdge.vBegin - 1] == conVerID[minEdge.vEnd - 1])
{
	//若相同，说明选择边与已选边会构成回路
	edgeUsed[n] = 1;                              //标记此最小边不可用
	minEdge = GetMinEdge(G, edges, edgeUsed, n);  //继续取下一条最小边
}

//int main()
//{
//	Graph g1; 
//	g1.AdjMatrix[0][0] = 0;
//	g1.AdjMatrix[0][2] = 0;
//	g1.AdjMatrix[0][3] = 0;
//	g1.AdjMatrix[1][0] = 0;
//	g1.AdjMatrix[1][1] = 0;
//	g1.AdjMatrix[1][3] = 0;
//	g1.AdjMatrix[2][1] = 0;
//	g1.AdjMatrix[2][2] = 0;
//	g1.AdjMatrix[3][1] = 0;
//	g1.AdjMatrix[3][2] = 0;
//	g1.AdjMatrix[3][3] = 0;
//	g1.AdjMatrix[0][1] = 1;
//	g1.AdjMatrix[1][2] = 1;
//	g1.AdjMatrix[2][0] = 1;
//	g1.AdjMatrix[2][3] = 1;
//	g1.AdjMatrix[3][0] = 1;
//	g1.gKind = DG;
//
//	Graph g2;
//	int a[5][5] =
//	{
//		{0, 1, 0, 1, 0},
//		{1, 0, 1, 0 ,0},
//		{0, 1, 0, 1, 0},
//		{1, 0, 1, 0, 1},
//		{0, 0, 0, 1, 0}
//	};
//	for (int i = 0; i < 5; i++)
//	{
//		for (int j = 0; j < 5; j++)
//		{
//			g2.AdjMatrix[i][j] = a[i][j];
//		}
//	}
//	//cout << nextAdj(g2, 1, 4);
//	cout << isUDG(g1, 4);
//
//	//mGraphDegree(g1, 4);
//	return 0;
//}