//#include<iostream>
//#include<string>
//#include<queue>
//#include<stack>
//using namespace std;
//
//#define INF 65535          //定义无穷大
//#define MaxVerNum  100     //定义最大顶点个数
//
//typedef char elementType;  //定义图中顶点的数据类型
//typedef int eInfoType;     //边链表中关于边的信息的数据类型，比如，带权图中可以表示边的权值  
//typedef int cellType;      //定义邻接矩阵中元素的数据类型
////对无权图，1-相邻（有边），0-不相邻（无边）
////对有权图，为边的权值，特别是无穷大。
//typedef enum { UDG, UDN, DG, DN } GraphKind;  //枚举图的类型--无向图，无向网，有向图，有向网
//
//typedef struct eNode       //边链表结点结构
//{
//	int adjVer;            //邻接顶点地址，此处为顶点在顶点表中序号，从1开始
//	eInfoType eInfo;       //边链表中表示边的相关信息，比如表的权值
//	struct eNode* next;    //指向边链表中的下一个结点
//}EdgeNode;                 //边链表结点类型
//
//typedef struct vNode       //顶点表中元素结构
//{
//	elementType data;      //存放图中顶点的数据
//	EdgeNode* firstEdge;   //指向此顶点关联的第一条边的指针，即边链表的头指针
//}VerNode;
//
//typedef struct GraphAdjLinkList
//{
//	VerNode VerList[MaxVerNum + 1];  //存放顶点的顺序表，数组0单元不用
//	int VerNum;                    //顶点数
//	int ArcNum;                    //弧（边）数
//	GraphKind gKind;               //图的类型:0-无向图；1-无向网；2-有向图；3-有向网
//}Graph;                            //图的类型名
//
//
//bool visited[MaxVerNum + 1];  //全局数组，标记顶点是否已经被访问。0--未访问；1--已访问。数组0单元不用
//
//
////访问图中顶点
//void visit(Graph& G, int verID)
//{         //顶点编号从1开始，数组0单元不用
//	cout << G.VerList[verID].data << " ";
//	visited[verID] = true;
//}
//
////图中查找目标顶点
//int LocateVertex(Graph& G, elementType v)
//{
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		if (G.VerList[i].data == v)
//			return i;
//	}
//	return -1;
//}
//
////搜索顶点v的第一个邻接顶点
//int firstAdj(Graph& G, int v)
//{
//	EdgeNode* p;
//	p = G.VerList[v].firstEdge;
//	if (p)
//		return p->adjVer;
//	else
//		return 0;
//}
//
////搜索顶点v位于邻接点w之后的下一个邻接点
//int nextAdj(Graph& G, int v, int w)
//{
//	EdgeNode* p;
//	p = G.VerList[v].firstEdge;         //取顶点v的边链表头指针
//	while (p->next)
//	{
//		if (p->adjVer == w)
//			return p->next->adjVer;  //返回w之后下一个邻接点编号
//		p = p->next;
//	}
//	return 0;                        //未找到下一个邻接点，返回0
//
//}
//
////打印图的相关信息
//void printGraph(Graph& G)
//{
//	int i = 0, j = 0;
//	//打印图的类型
//	switch (G.gKind)
//	{
//	case UDG:
//		cout << "图类型：无向图" << endl;
//		break;
//	case UDN:
//		cout << "图类型：无向网" << endl;
//		break;
//	case DG:
//		cout << "图类型：有向图" << endl;
//		break;
//	case DN:
//		cout << "图类型：有向网" << endl;
//		break;
//	default:
//		cout << "图类型错误。" << endl;
//		break;
//	}
//	//打印图的顶点数
//	cout << "顶点数：" << G.VerNum << endl;
//	//打印图的边数
//	cout << "边  数：" << G.ArcNum << endl;
//	//打印顶点及其编号
//	cout << "编号\t顶点\t边链表" << endl;
//	EdgeNode* p;
//	for (i = 1;i <= G.VerNum;i++)
//	{
//		cout << i << "\t" << G.VerList[i].data << "\t";
//		p = G.VerList[i].firstEdge;
//		while (p != NULL)
//		{
//			cout << p->adjVer << "\t";
//			p = p->next;
//		}
//		cout << endl;
//	}
//	cout << endl;
//	//打印邻接矩阵
//	//cout << "邻接矩阵：" << endl;
//	//for (i = 1;i <= G.VerNum;i++)
//	//{
//	//	cout << "\t";
//	//	p = G.VerList[i].firstEdge;
//	//	j = 1;
//	//	while (p != NULL || j <= G.VerNum)
//	//	{
//	//		if ((j <= G.VerNum) && (p != NULL) && j == p->adjVer)  //有边
//	//		{
//	//			cout << p->eInfo << "\t";
//	//			j++;
//	//			p = p->next;
//	//		}
//	//		else   //无边
//	//		{
//	//			if (G.gKind == UDN || G.gKind == DN)
//	//				cout << "INF" << "\t";  //网，无边时打印权值为无穷大，用“INF”表示
//	//			else
//	//				cout << "0" << "\t";    //图，无边时用0表示
//	//			j++;
//	//		}
//
//	//	}
//	//	cout << endl;
//	//}
//}
//
////删除字符串、字符数组左边空格
//void strLTrim(char* str)
//{
//	int i, j;
//	int n = 0;
//	n = strlen(str) + 1;
//	for (i = 0;i < n;i++)
//	{
//		if (str[i] != ' ')  //找到左起第一个非空格位置
//			break;
//	}
//	//以第一个非空格字符为手字符移动字符串
//	for (j = 0;j < n;j++)
//	{
//		str[j] = str[i];
//		i++;
//	}
//}
//
//bool CreateGraphFromFile(const char fileName[], Graph& G)
//{
//    FILE* pFile;
//    char str[1000];
//    char strTemp[10];
//
//    int i = 0, j = 0;
//    int edgeNum = 0;
//
//    eInfoType eWeight;
//    GraphKind graphType;
//
//    fopen_s(&pFile, fileName, "r");
//    if (!pFile)
//    {
//        printf("错误：文件%s打开失败。\n", fileName);
//        return false;
//    }
//
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//        else
//            break;
//    }
//
//    if (strstr(str, "Graph") == NULL)
//    {
//        printf("错误：打开的文件格式错误！\n");
//        fclose(pFile);
//        return false;
//    }
//
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//        else
//            break;
//    }
//
//    if (strstr(str, "UDG"))
//        graphType = UDG;
//    else if (strstr(str, "UDN"))
//        graphType = UDN;
//    else if (strstr(str, "DG"))
//        graphType = DG;
//    else if (strstr(str, "DN"))
//        graphType = DN;
//    else
//    {
//        printf("错误：读取图的类型标记失败！\n");
//        fclose(pFile);
//        return false;
//    }
//
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//        else
//            break;
//    }
//
//    char* context;
//    char* token = strtok_s(str, " ", &context);
//    int nNum = 0;
//    while (token != NULL)
//    {
//        G.VerList[nNum + 1].data = *token;
//        G.VerList[nNum + 1].firstEdge = NULL;
//        token = strtok_s(NULL, " ", &context);
//        nNum++;
//    }
//
//    int nRow = 1;
//    int nCol = 1;
//    EdgeNode* eR;
//    EdgeNode* p;
//
//    elementType Nf, Ns;
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        strLTrim(str);
//        if (str[0] == '\n')
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)
//            continue;
//
//        char* token = strtok_s(str, " ", &context);
//
//        if (token == NULL)
//        {
//            printf("错误：读取图的边数据失败！\n");
//            fclose(pFile);
//            return false;
//        }
//        Nf = *token;
//
//        token = strtok_s(NULL, " ", &context);
//        if (token == NULL)
//        {
//            printf("错误：读取图的边数据失败！\n");
//            fclose(pFile);
//            return false;
//        }
//
//        Ns = *token;
//        for (nRow = 1; nRow <= nNum; nRow++)
//        {
//            if (G.VerList[nRow].data == Nf)
//                break;
//        }
//
//        for (nCol = 1; nCol <= nNum; nCol++)
//        {
//            if (G.VerList[nCol].data == Ns)
//                break;
//        }
//
//        if (graphType == UDN || graphType == DN)
//        {
//            token = strtok_s(NULL, " ", &context);
//            if (token == NULL)
//            {
//                printf("错误：读取图的边数据失败！\n");
//                fclose(pFile);
//                return false;
//            }
//            eWeight = atoi(token);
//        }
//
//        eR = G.VerList[nRow].firstEdge;
//        while (eR != NULL && eR->next != NULL)
//        {
//            eR = eR->next;
//        }
//
//        p = new EdgeNode;
//        p->adjVer = nCol;
//        if (graphType == UDN || graphType == DN)
//            p->eInfo = eWeight;
//        else
//            p->eInfo = 1;
//        p->next = NULL;
//
//        if (G.VerList[nRow].firstEdge == NULL)
//        {
//            G.VerList[nRow].firstEdge = p;
//            eR = p;
//        }
//        else
//        {
//            eR->next = p;
//            eR = p;
//        }
//
//        edgeNum++;
//    }
//
//    G.VerNum = nNum;
//    if (graphType == UDG || graphType == UDN)
//        G.ArcNum = edgeNum / 2;
//    else
//        G.ArcNum = edgeNum;
//
//    G.gKind = graphType;
//
//    fclose(pFile);
//    return true;
//}
//
////从文件创建邻接矩阵表示的图
//bool createLinkedGrp(string fileName, Graph& G)
//{
//    const char* fileNameChar = fileName.c_str();
//    if (!CreateGraphFromFile(fileNameChar, G))
//    {
//        return false;
//    }
//    return true;
//}
//
////销毁图
//void DestroyGraph(Graph& G)
//{
//	EdgeNode* p, * u;
//	int vID;
//	for (vID = 1; vID <= G.VerNum; vID++)  //循环删除每个顶点的边链表
//	{
//		p = G.VerList[vID].firstEdge;
//		G.VerList[vID].firstEdge = NULL;
//		while (p)  //循环删除当前顶点所有的关联边 
//		{
//			u = p->next;  //u指向下一个边结点
//			delete(p);  //删除当前边结点
//			p = u;
//		}
//	}
//	p = NULL;
//	u = NULL;
//	G.VerNum = -1;  //编辑图已经销毁
//}
//
//void Dijkstra(Graph& G, int path[], int dist[], int vID)
//{
//	int solved[MaxVerNum];  //标记顶点是否已经求出最短路径（已在集合S中）。1-已求出；0-未求出。
//	int v;  //顶点编号
//	eInfoType minDist;  //保存最短距离值
//	EdgeNode* p; //指向边链表结点
//
//	//初始化集合S，距离数组dist[]，路径数组path[]
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		solved[i] = 0;  //所有顶点均为处理
//		dist[i] = INF;  //所有顶点初始距离置为无穷大（INF）
//		path[i] = -1;   //所有顶点的前驱置为-1，即无前驱
//	}
//	//处理顶点vID
//	solved[vID] = 1;  //标记vID已经处理
//	dist[vID] = 0;
//	path[vID] = -1;
//	//从邻接表初始化dist[]和path[]
//	p = G.VerList[vID].firstEdge;  //顶点vID的边链表指针
//	while (p)
//	{
//		v = p->adjVer;  //取得vID邻接顶点编号
//		dist[v] = p->eInfo;  //取得vID与v之间边的权值，赋给dist[v]
//		path[v] = vID;  //顶点v的前驱为vID 
//		p = p->next;
//	}
//
//	//依次找出余下n-1个顶点加入集合S中
//	for (int i = 1;i < G.VerNum;i++)
//	{
//		minDist = INF;
//		//寻找集合V-S中距离vID最近的顶点
//		for (int j = 1;j <= G.VerNum;j++)
//		{
//			if (solved[j] == 0 && dist[j] < minDist)
//			{
//				v = j;  //j为V-S中候选的距离vID最近的顶点
//				minDist = dist[j];
//			}
//		}
//
//		if (minDist == INF)  //S与V-S没有相邻的顶点，算法退出
//			return;
//
//		cout << "选择顶点：" << G.VerList[v].data << "--距离：" << minDist << endl;   //输出本次选择的顶点距离
//		solved[v] = 1;  //标记顶点v以找到最短距离，加入集合S中
//
//		//对选中的顶点v，更新集合V-S中所有与v邻接的顶点距离vID的距离
//		p = G.VerList[v].firstEdge;  //取得v的边链表指针
//		while (p)
//		{
//			int j = p->adjVer;  //取得v的邻接顶点编号
//			if (solved[j] == 0 && minDist + p->eInfo < dist[j])
//			{
//				dist[j] = minDist + p->eInfo;  //更新顶点j的最小距离
//				path[j] = v;  //j的前驱改为顶点v			
//			}
//			p = p->next;
//		}
//	}
//}
//
////打印Dijkstra算法结果
//void PrintDijkstra(Graph& G, int path[], int dist[], int vID)
//{
//	int vPre;  //前驱结点编号
//
//	stack<int> S;  //栈S用于保存vID到目标顶点i的最短路径顶点
//
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		cout << G.VerList[vID].data << " => " << G.VerList[i].data;
//		if (dist[i] == INF)
//			cout << " 无可达路径。" << endl;
//		else
//		{
//			cout << " 最短距离：" << dist[i] << endl;
//			cout << "           路径：";
//		}
//
//		S.push(i);  //将目标顶点编号压入栈底
//		vPre = path[i];  //i顶点的前驱顶点
//
//
//		while (vPre != -1)  //从第i个顶点，通过前驱顶点往前搜索到根结点，给出最短路径
//		{
//			S.push(vPre);      //将最短路径途径顶点入栈
//			vPre = path[vPre]; //取下一个前驱顶点
//		}
//
//		if (dist[i] != INF)
//		{
//			while (!S.empty())
//			{
//				cout << G.VerList[S.top()].data;  //依次输出栈中顶点
//				S.pop();                  //出栈
//				if (!S.empty())
//				{
//					cout << " -> ";
//				}
//			}
//		}
//		cout << endl;
//	}
//}
//
////初始化获取每个顶点的入度，存入入度数组inds[]中
//void GetInDegrees(Graph& G, int inds[])
//{
//	EdgeNode* p;  //边链表指针
//	int i;
//	int k;
//	for (i = 1;i <= G.VerNum;i++)
//	{
//		p = G.VerList[i].firstEdge;
//		while (p)
//		{
//			k = p->adjVer;
//			inds[k]++;  //编号为k的顶点入度加1
//			p = p->next;
//		}
//	}
//}
//
////拓扑排序算法
//int TopologicalSort(Graph& G, int topoList[])
//{
//	int inds[MaxVerNum];  //保存图中各个顶点的入度
//	stack<int> S; //定义栈，保存入度为0的顶点
//	int v;  //保存顶点编号
//	int vCount = 0;  //记录入度为0的顶点数
//	EdgeNode* p;   //边链表结点指针
//
//	//初始化
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		inds[i] = 0;       //每个顶点入度初始化为0
//		topoList[i] = -1;  //拓扑序列初始化为-1
//	}
//	//从邻接表读取顶点的初始入度
//	GetInDegrees(G, inds);
//	//入度为0的顶点编号入栈
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		if (inds[i] == 0)
//			S.push(i);
//	}
//
//	while (!S.empty())  //一次弹出入度为0的顶点，其邻接点入度减1
//	{
//		v = S.top();  //弹出一个入度0顶点到v
//		S.pop();
//		topoList[vCount + 1] = v;  //顶点v存入拓扑序列
//		vCount++;  //入度为0顶点数加1
//
//		//与v邻接的顶点入度减1
//		p = G.VerList[v].firstEdge;
//		while (p)
//		{
//			v = p->adjVer;  //依次取出邻接点
//			inds[v]--;
//			if (inds[v] == 0)  //如果入度减1后变为0，顶点v入栈
//				S.push(v);
//			p = p->next;
//		}
//	}
//
//	if (vCount == G.VerNum)
//	{
//		for (int i = 1; i <= G.VerNum; i++)
//		{
//			cout << G.VerList[topoList[i]].data;
//			if (i != G.VerNum)
//			{
//				cout << " -> ";
//			}
//		}
//		return 1;  //返回无回路标记
//	}
//	else
//	{
//		cout << "图存在回路，无法产生拓扑序列" << endl;
//		return 0;
//	}
//}
//
//void KeyPath(Graph& G, int E[], int L[], int topoList[], int adjMatrix[MaxVerNum][MaxVerNum])
//{
//	int vPre, vSuc;  //保存顶点的前驱顶点和后继顶点编号
//	EdgeNode* p;
//
//	//初始化AOE网中各个顶点的最早发生时间为0
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		E[i] = 0;
//	}
//
//	//按拓扑次序求各个顶点（事件）的最早发生事件，存放于E[]中
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		vPre = topoList[i];  //取出拓扑序列中的顶点编号
//		for (int j = 1; j <= G.VerNum; j++)
//		{
//			if (adjMatrix[vPre][j] >= 1 && adjMatrix[vPre][j] < INF)
//			{
//				if (E[j] < E[vPre] + adjMatrix[vPre][j])
//				{
//					E[j] = E[vPre] + adjMatrix[vPre][j];  //更新顶点j的最早发生事件
//				}
//			}
//		}
//	}
//
//	//初始化AOE网中各个顶点的最迟发生时间为E[G.VerNum]
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		L[i] = E[G.VerNum];
//	}
//
//	//按逆拓扑次序求各个顶点（事件）的最迟发生事件，存放于L[]中
//	for (int i = G.VerNum; i >= 1; i--)
//	{
//		vSuc = topoList[i];
//		for (int j = G.VerNum; j >= 1; j--)
//		{
//			if (adjMatrix[j][vSuc] >= 1 && adjMatrix[j][vSuc] < INF)
//			{
//				if (L[j] > L[vSuc]- adjMatrix[j][vSuc])
//				{
//					L[j] = L[vSuc] - adjMatrix[j][vSuc];  //更新顶点j的最迟发生事件
//				}
//			}
//		}
//	}
//}
//
//void PrintKeyPath(Graph& G, int E[], int L[], int topoList[])
//{
//	cout << "关键路径：";
//	int v = topoList[1];
//	cout << G.VerList[v].data << " -> ";  //输出源点
//	while (v)
//	{
//		int w = firstAdj(G, v);  //搜索v的第一个邻接点
//		while (w)
//		{
//			if (E[w] == L[w])
//			{
//				cout << G.VerList[w].data;  //若w为关键路径中的顶点，则输出
//				if (w != G.VerNum)
//				{
//					cout << " -> ";
//				}
//				break;
//			}
//			else
//			{
//				w = nextAdj(G, v, w);  //搜索下一个邻接点
//			}
//		}
//		v = w;  //跳出内层循环至此处，从关键路径中的顶点w后继续寻找下一个关键路径顶点
//	}
//}
//
//void Floyd(Graph& G, cellType dist[MaxVerNum][MaxVerNum], int path[MaxVerNum][MaxVerNum])
//{
//	//初始化距离矩阵和路径矩阵
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		EdgeNode* p = G.VerList[i].firstEdge;
//		int j = 1;
//		while (p || j <= G.VerNum)
//		{
//			if (j <= G.VerNum && p && j == p->adjVer)  //有边情况
//			{
//				dist[i][j] = p->eInfo;  //存入距离为边的权值
//				p = p->next;
//			}
//			else  //无边情况
//			{
//				dist[i][j] = INF;  //存入距离为无穷大
//			}
//
//			//初始化路径矩阵
//			////如果i,j之间存在边，则j的前驱为i。否则前驱置为-1
//			if (i != j && dist[i][j] < INF)
//			{
//				path[i][j] = i;
//			}
//			else
//			{
//				path[i][j] = -1;
//			}
//			j++;
//		}
//
//	}
//
//	//从k=1开始，迭代到k=G.verNum。依次选择一个顶点k，作为顶点i、j之间的中转顶点，优化顶点i、j之间的距离
//	//下面是Floyd算法的核心--三重for循环
//	for (int k = 1; k <= G.VerNum; k++)
//	{
//		for (int i = 1; i <= G.VerNum; i++)
//		{
//			for (int j = 1; j <= G.VerNum;j++)
//			{
//				if (i != j && dist[i][k] + dist[k][j] < dist[i][j])  //k作为中转跳点，i、j之间距离变小，接收k作为中转点，更新i、j之间的距离
//				{
//					dist[i][j] = dist[i][k] + dist[k][j];  //更新距离
//					path[i][j] = path[k][j];  //修改前驱顶点					
//				}
//			}
//		}
//	}
//}
//
////打印Floyd算法给出的最短路径
//void PrintFloyd(Graph& G, cellType dist[MaxVerNum][MaxVerNum], int path[MaxVerNum][MaxVerNum])
//{
//	stack<int> S;
//	int pra;  //前驱结点编号
//
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		for (int j = 1; j <= G.VerNum; j++)
//		{
//			cout << G.VerList[i].data << " => " << G.VerList[j].data;
//			if (dist[i][j] == INF)
//				cout << " 无可达路径。" << endl;
//			else
//			{
//				cout << " 最短距离：" << dist[i][j] << endl;
//				cout << "           路径：";
//				S.push(j);
//				pra = path[i][j];  //i顶点的前驱顶点
//				while (pra != i)
//				{
//					S.push(pra);
//					pra = path[i][pra];
//				}
//				S.push(i);
//
//				if (dist[i][j] != INF)
//				{
//					while (!S.empty())
//					{
//						cout << G.VerList[S.top()].data;
//						S.pop();
//						if (!S.empty())
//						{
//							cout << " -> ";
//						}
//					}
//				}
//				cout << endl;
//			}
//		}
//	}
//}
//
//void createAdjMatrix(Graph& G, int matrix[MaxVerNum][MaxVerNum])
//{
//	//遍历顶点表
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		EdgeNode* p = G.VerList[i].firstEdge;
//		int j = 1;
//		while (p || j <= G.VerNum)
//		{
//			if (j <= G.VerNum && p && j == p->adjVer)
//			{
//				matrix[i][j] = p->eInfo;  //若有边，则将权值记录于矩阵元素中
//				p = p->next;
//			}
//			else
//			{
//				matrix[i][j] = INF;  //若无边，则将矩阵元素记录为无穷大
//			}
//			j++;
//		}
//	}
//}
//
//int main()
//{
//	Graph G;
//	//int path[MaxVerNum][MaxVerNum];
//	//int dist[MaxVerNum][MaxVerNum];
//	int adjMatrix[MaxVerNum][MaxVerNum];
//	int E[MaxVerNum];
//	int L[MaxVerNum];
//	int topoList[MaxVerNum];
//	cout << "使用dag11.grp作为测试数据，" << "求关键路径：" << endl;
//	createLinkedGrp("grpData\\dag11.grp", G);
//	cout << "拓扑序列：";
//	TopologicalSort(G, topoList);
//	createAdjMatrix(G, adjMatrix);
//	cout << endl;
//	KeyPath(G, E, L, topoList, adjMatrix);
//	PrintKeyPath(G, E, L, topoList);
//	//printGraph(G);
//	//Floyd(G, dist, path);
//	//PrintFloyd(G, dist, path);
//
//	DestroyGraph(G);
//	return 0;
//}