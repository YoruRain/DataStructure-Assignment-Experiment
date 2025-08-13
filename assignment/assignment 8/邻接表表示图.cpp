#include<iostream>
using namespace std;
#include<stack>
#include<queue>

#define INF 65535
#define MaxVerNum 100
typedef char elementType;
typedef int eInfoType;
typedef enum { UDG, UDN, DG, DN } GraphKind;

typedef struct eNode
{
	int adjVer;
	eInfoType eInfo;
	struct eNode* next;
}EdgeNode;  //边链表

typedef struct vNode
{
	elementType data;
	EdgeNode* firstEdge;
}VerNode;  //顶点表

typedef struct GraphAdjLinkList
{
	VerNode VerList[MaxVerNum];
	int VerNum;
	int ArcNum;
	GraphKind gKind;
}Graph;  //图

//输出用邻接表存储的图的所有边或弧
void printEdge(Graph& G)
{
	if (G.gKind == DG)  //若图为有向图，则输出其所有边（弧）
	{
		for (int i = 1; i <= G.VerNum; i++)  //遍历顶点表
		{
			EdgeNode *v = G.VerList[i].firstEdge;
			while (v)  //遍历第i个顶点的边链表（假设为射出边链表）
			{
				cout << "<" << i << "," << v->adjVer << ">\t";  //输出边（弧）
				v = v->next;
			}
			cout << endl;
		}
	}
	else if (G.gKind == UDG)  //若图为无向图，则在输出时需要剔除重复输出的边
	{
		bool printed[MaxVerNum][MaxVerNum];  //printed二维数组作为是否访问的标识
		for (int i = 1; i <= G.VerNum; i++)  //遍历顶点表
		{
			EdgeNode* v = G.VerList[i].firstEdge;
			while (v)  //遍历第i个顶点的边链表
			{
				if (!printed[v->adjVer][i])  //若该边未被输出
				{
					cout << "(" << i << "," << v->adjVer << ")\t";  //输出边
					printed[i][v->adjVer] = true;                   //标记该边已打印过
				}
				v = v->next;
			}
			cout << endl;
		}
	}
}

void DFS(Graph& G, int v, int& dist, int& fDist, int& vmax, bool visited[])
{
	visited[v] = true;
	dist++;

	EdgeNode* p = G.VerList[v].firstEdge;
	while (p)
	{
		if (!visited[p->adjVer])
		{
			if (dist > fDist)     //若当前顶点到v的距离大于记录的最大距离
			{
				fDist = dist;     //更新最大距离
				vmax = p->adjVer; //更新最远顶点
			}
			DFS(G, p->adjVer, dist, fDist, vmax, visited);  //递归访问v的邻接点
		}
		p = p->next;
	}

	visited[v] = false;  //将该顶点标记为未访问
	                     //便于后续遍历可以继续从该顶点出发进行遍历
}

void farthestVer(Graph& G, int v0)
{
	if (G.VerList[v0].firstEdge == NULL)
	{
		cout << "v0无邻接顶点！" << endl;
		return;
	}
	int dist = 0, fDist = 0, vmax = v0;
	bool visited[MaxVerNum] = { false };  //初始化visited数组

	DFS(G, v0, dist, fDist, vmax, visited);

	cout << "最远顶点为：" << vmax << endl;
}

//void shortestPath(Graph& G, int vi, int vj)
//{
//	bool visited[MaxVerNum] = { false };
//	int dist[MaxVerNum] = { 0 };  //记录各个顶点到vi间的距离
//	int pre[MaxVerNum] = { -1 };  //记录各个顶点的前驱顶点
//	queue<int> Q;
//
//	visited[vi] = true;
//	Q.push(vi);  //将vi入队
//
//	while (!Q.empty())  //队列非空时
//	{
//		int v = Q.front();  //取队头到变量v
//		Q.pop();            //v出队
//
//		EdgeNode* p = G.VerList[v].firstEdge;  //取v的边链表的头指针到p
//		while (p)  //p非空，即v有未遍历的邻接顶点时
//		{
//			int adjVer = p->adjVer;  //取邻接顶点
//			if (!visited[adjVer])    //若未访问
//			{
//				visited[adjVer] = true;     //更新访问标志
//				dist[adjVer] = dist[v] + 1; //由于该顶点是v的邻接顶点，故该顶点到vi的距离为v到vi的距离+1
//				pre[adjVer] = v;            //记录该顶点的前驱顶点，即v
//				Q.push(adjVer);             //将该顶点入队
//			}
//			p = p->next;  //继续访问下一个邻接顶点
//		}
//	}
//
//	if (!visited[vj])  //若vj未被访问过
//	{
//		cout << "vi到vj间没有路径！" << endl;
//		return;
//	}
//
//	int path[MaxVerNum];  //用数组构造最短路径
//	int pathLen = 0;
//	int v = vj;
//	while (v != -1)
//	{
//		path[pathLen] = v;
//		pathLen++;
//		v = pre[v];
//	}
//
//	cout << "最短路径为：";
//	for (int i = pathLen - 1; i >= 0; i--)
//	{
//		cout << path[i] << "->";
//	}
//}

void Dijkstra(Graph& G, int path[], int dist[], int vID)
{
	int solved[MaxVerNum] = { 0 };
	int minDist;
	int v;
	EdgeNode* p;
	for (int i = 1; i <= G.VerNum; i++)
	{
		solved[i - 1] = 0;
		dist[i - 1] = INF;
		path[i - 1] = -1;
	}
	solved[vID - 1] = 1;
	dist[vID - 1] = 0;
	path[vID - 1] = -1;
	p = G.VerList[vID - 1].firstEdge;
	while (p)
	{
		v = p->adjVer;
		dist[v - 1] = 1;
		path[v - 1] = vID;
		p = p->next;
	}
	for (int i = 1; i < G.VerNum; i++)
	{
		minDist = INF;
		for (int j = 1; j <= G.VerNum; j++)
		{
			if (solved[j - 1] == 0 && dist[j - 1] < minDist)
			{
				v = j;
				minDist = dist[j - 1];
			}
		}
		if (minDist == INF)
		{
			return;
		}
		cout << "选择顶点：" << G.VerList[v - 1].data << "--距离：" << minDist << endl;
		solved[v - 1] = 1;
		p = G.VerList[v - 1].firstEdge;
		while (p)
		{
			int j = p->adjVer;
			if (solved[j - 1] == 0 && minDist + 1 < dist[j - 1])
			{
				dist[j - 1] = minDist + 1;
				path[j - 1] = v;
			}
			p = p->next;
		}
	}
}

void shortestPath(Graph& G, int path[], int dist[], int vi, int vj)
{
	stack<int> S;  //栈S用于保存vj到vi的最短路径的顶点
	if (dist[vj - 1] == INF)  //即在Dijkstra算法中，从vi开始无法访问到vj
	{
		cout << "vi与vj无可达路径" << endl;
		return;
	}
	else
	{
		cout << "最短距离：" << dist[vj - 1] << endl;
		cout << "路径：" << endl;
	}
	S.push(vj);           //将vj入栈
	int vPre = path[vj - 1];  //取vj的直接前驱
	while (vPre != -1)  //迭代求前驱结点直到vi
	{
		S.push(vPre);
		vPre = path[vPre - 1];
	}
	while (!S.empty())  //输出栈中顶点，即最短路径
	{
		cout << G.VerList[S.top() - 1].data;
		S.pop();
		if (!S.empty())
		{
			cout << "->";
		}
	}
}

int main()
{
	// 构建图 G

	Graph G;
	G.VerNum = 5;
	G.ArcNum = 6;
	G.gKind = UDG;

	for (int i = 0; i < G.VerNum; i++)
	{
		G.VerList[i].data = 'A' + i;
		G.VerList[i].firstEdge = NULL;
	}

	// 添加边

	int edges[6][2] = {
		{0, 1},
		{0, 2},
		{1, 3},
		{2, 3},
		{2, 4},
		{3, 4}
	};

	for (int i = 0; i < G.ArcNum; i++)
	{
		int v1 = edges[i][0];
		int v2 = edges[i][1];

		EdgeNode* edge = new EdgeNode;
		edge->adjVer = v2 + 1;
		edge->next = G.VerList[v1].firstEdge;
		G.VerList[v1].firstEdge = edge;
	}

	// 调用函数求解最远顶点

	//farthestVer(G, 0);
	int path[MaxVerNum], dist[MaxVerNum];
	Dijkstra(G, path, dist, vi);
	shortestPath(G, path, dist, vi, vj);
	return 0;
}
