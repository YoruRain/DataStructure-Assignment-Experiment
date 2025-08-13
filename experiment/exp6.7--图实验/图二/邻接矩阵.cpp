//#include<iostream>
//#include<string>
//#include<stack>
//using namespace std;
//
//#define INF 65535          //定义无穷大
//#define MaxVerNum  100     //定义最大顶点个数
////typedef int elementType;  //定义图中顶点的数据类型
//typedef char elementType;  //定义图中顶点的数据类型
//typedef int cellType;      //定义邻接矩阵中元素的数据类型
////对无权图，1-相邻（有边），0-不相邻（无边）
////对有权图，为边的权值，特别是无穷大。
////枚举图的类型--无向图(UDG)，无向网(UDN)，有向图(DG)，有向网(DN)
//typedef enum { UDG, UDN, DG, DN } GraphKind;
//
//bool visited[MaxVerNum + 1];  //全局数组，标记顶点是否已经访问，visited[0]单元不用
//
//typedef struct GraphAdjMatrix
//{
//	elementType Data[MaxVerNum + 1];                 //顶点数组，存放顶点元素的值，Data[0]单元不用
//	cellType AdjMatrix[MaxVerNum + 1][MaxVerNum + 1];  //邻接矩阵，数组下标为0单元不用，从AdjMatrix[1][1]单元开始
//	int VerNum;       //顶点数
//	int ArcNum;       //弧（边）数
//	GraphKind gKind;  //图的类型:0-无向图；1-无向网；2-有向图；3-有向网
//} Graph;  //图的类型名
//
////访问图中顶点
//void visit(Graph& G, int verID)
//{        //顶点编号从1开始，数组0单元不用
//	cout << G.Data[verID] << " ";
//	visited[verID] = true;
//}
//
////查找图中目标顶点
//int LocateVertex(Graph& G, elementType v)
//{
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		if (G.Data[i] == v)
//			return i;
//	}
//	return -1;
//}
//
////求顶点v的第一个邻接点
//int firstAdj(Graph& G, int v)
//{
//	int w;
//	for (w = 1;w <= G.VerNum;w++)
//	{
//		if ((G.AdjMatrix[v][w] >= 1) &&
//			(G.AdjMatrix[v][w]) < INF)
//			return w;    //返回第一个邻接点编号
//	}
//	return 0;          //未找到邻接点，返回0
//}
//
////求顶点v的位于邻接点w后的下一个邻接点
//int nextAdj(Graph& G, int v, int w)
//{
//	int k;
//	for (k = w + 1;k <= G.VerNum;k++)
//	{
//		if ((G.AdjMatrix[v][k] >= 1) &&
//			(G.AdjMatrix[v][k]) < INF)
//			return k;    //返回v的位于w之后的下一个邻接点k
//	}
//	return 0;           //不存在下一个邻接点，返回0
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
//	cout << "编  号：";
//	for (i = 1;i <= G.VerNum;i++)
//	{
//		cout << i << "\t";
//	}
//	cout << endl;
//	cout << "顶  点：";
//	for (i = 1;i <= G.VerNum;i++)
//	{
//		cout << G.Data[i] << "\t";
//	}
//	cout << endl;
//
//	//打印邻接矩阵
//	cout << "图的邻接矩阵：" << endl;
//	for (i = 1;i <= G.VerNum;i++)
//	{
//		cout << "\t";
//		for (j = 1;j <= G.VerNum;j++)
//		{
//			if ((G.gKind == UDN || G.gKind == DN) && G.AdjMatrix[i][j] == INF)
//				cout << "INF" << "\t";  //网，无穷大时，打印“INF”表示
//			else
//				cout << G.AdjMatrix[i][j] << "\t";
//		}
//		cout << endl;
//	}
//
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
//bool CreateGrpFromFile(const char fileName[], Graph& G)
//{
//    FILE* pFile;      //定义顺序表的文件指针
//    char str[1000];   //存放读出一行文本的字符串
//    char strTemp[10]; //判断是否注释行
//
//    cellType eWeight;     //边的信息，常为边的权值
//    GraphKind GrpType;  //图类型枚举变量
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
//        //删除字符串左边空格
//        strLTrim(str);
//        if (str[0] == '\n')  //空行，继续读取下一行
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)  //跳过注释行
//            continue;
//        else  //非注释行、非空行，跳出循环
//            break;
//    }
//
//    //循环结束，str中应该已经是文件标识，判断文件格式
//    if (strstr(str, "Graph") == NULL)
//    {
//        printf("错误：打开的文件格式错误！\n");
//        fclose(pFile); //关闭文件
//        return false;
//    }
//
//    //读取图的类型，跳过空行
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        //删除字符串左边空格
//        strLTrim(str);
//        if (str[0] == '\n')  //空行，继续读取下一行
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
//            continue;
//        else  //非空行，也非注释行，即图的类型标识
//            break;
//    }
//
//    //设置图的类型
//    if (strstr(str, "UDG"))
//        GrpType = UDG;  //无向图
//    else if (strstr(str, "UDN"))
//        GrpType = UDN;  //无向网
//    else if (strstr(str, "DG"))
//        GrpType = DG;   //有向图
//    else if (strstr(str, "DN"))
//        GrpType = DN;   //有向网
//    else
//    {
//        printf("错误：读取图的类型标记失败！\n");
//        fclose(pFile); //关闭文件
//        return false;
//    }
//
//    //读取顶点元素，到str。跳过空行
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        //删除字符串左边空格
//        strLTrim(str);
//        if (str[0] == '\n')  //空行，继续读取下一行
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
//            continue;
//        else  //非空行，也非注释行，即图的顶点元素行
//            break;
//    }
//
//    //顶点数据放入图的顶点数组	
//    char* context;
//    char* token = strtok_s(str, " ", &context);
//    int nNum = 1;
//    while (token != NULL)
//    {
//        G.Data[nNum] = *token; // atoi(token);	//顶点数据转换为整数，若为字符则不需转换		
//        token = strtok_s(NULL, " ", &context);
//        nNum++;
//    }
//    nNum--;   //顶点数
//
//    //图的邻接矩阵初始化
//    int nRow = 1;  //矩阵行下标，从1开始
//    int nCol = 1;  //矩阵列下标，从1开始
//    if (GrpType == UDG || GrpType == DG)
//    {
//        for (nRow = 1; nRow <= nNum; nRow++)
//            for (nCol = 1; nCol <= nNum; nCol++)
//                G.AdjMatrix[nRow][nCol] = 0;
//    }
//    else
//    {
//        for (nRow = 1; nRow <= nNum; nRow++)
//            for (nCol = 1; nCol <= nNum; nCol++)
//                G.AdjMatrix[nRow][nCol] = INF;  //INF表示无穷大
//    }
//
//    //循环读取边的数据到邻接矩阵
//
//    int edgeNum = 0;  //边的数量
//    elementType Nf, Ns; //边或弧的2个相邻顶点
//    while (fgets(str, 1000, pFile) != NULL)
//    {
//        //删除字符串左边空格
//        strLTrim(str);
//        if (str[0] == '\n')  //空行，继续读取下一行
//            continue;
//
//        strncpy_s(strTemp, str, 2);
//        if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
//            continue;
//
//        token = strtok_s(str, " ", &context);  //以空格为分隔符，分割一行数据，写入邻接矩阵
//
//        if (token == NULL)  //分割为空串，失败退出
//        {
//            printf("错误：读取图的边数据失败！\n");
//            fclose(pFile); //关闭文件
//            return false;
//        }
//        Nf = *token;  //获取边的第一个顶点
//
//        token = strtok_s(NULL, " ", &context);  //读取下一个子串，即第二个顶点
//        if (token == NULL)  //分割为空串，失败退出
//        {
//            printf("错误：读取图的边数据失败！\n");
//            fclose(pFile); //关闭文件
//            return false;
//        }
//
//        Ns = *token;  //获取边的第二个顶点
//        //从第一个顶点获取行号		
//        for (nRow = 1; nRow <= nNum; nRow++)
//        {
//            if (G.Data[nRow] == Nf)  //从顶点列表找到第一个顶点的编号
//                break;
//        }
//        //从第二个顶点获取列号		
//        for (nCol = 1; nCol <= nNum; nCol++)
//        {
//            if (G.Data[nCol] == Ns)  //从顶点列表找到第二个顶点的编号
//                break;
//        }
//
//        //如果为网，读取权值
//        if (GrpType == UDN || GrpType == DN)
//        {
//            token = strtok_s(NULL, " ", &context);  //读取下一个子串，即边的附加信息，常为边的权重
//            if (token == NULL)  //分割为空串，失败退出
//            {
//                printf("错误：读取图的边数据失败！\n");
//                fclose(pFile); //关闭文件
//                return false;
//            }
//            eWeight = atoi(token);  //取得边的附加信息
//        }
//        if (GrpType == UDN || GrpType == DN)  //如果为网，邻接矩阵中对应的边设置权值，否则置为1
//            G.AdjMatrix[nRow][nCol] = eWeight;
//        else
//            G.AdjMatrix[nRow][nCol] = 1;  //atoi(token);	//字符串转为整数
//
//        edgeNum++;   //边数加1
//    }
//
//    G.VerNum = nNum;  //图的顶点数
//    if (GrpType == UDG || GrpType == UDN)
//        G.ArcNum = edgeNum / 2;  //无向图或网的边数等于统计的数字除2  
//    else
//        G.ArcNum = edgeNum;
//
//    G.gKind = GrpType;  //图的类型
//
//    fclose(pFile); //关闭文件
//    return true;
//}
//
////从文件创建邻接矩阵表示的图
//bool createMatrixGrp(string fileName, Graph& G)
//{
//    const char* fileNameChar = fileName.c_str();
//    if (!CreateGrpFromFile(fileNameChar, G))
//    {
//        return false;
//    }
//    return true;
//}
//
//void Dijkstra(Graph& G, int path[], int dist[], int vID)
//{
//	bool solved[MaxVerNum];  //标记顶点是否已经求出最短路径。1--已求解，0--未求解
//	int v;
//	cellType minDist;  //最短距离，cellType为自定义的邻接矩阵中元素的数据类型
//	//初始化集合S和距离向量
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		solved[i] = 0;  //所有顶点均待求
//		dist[i] = G.AdjMatrix[vID][i];
//		if (dist[i] != INF)
//			path[i] = vID;  //第i顶点的前驱为vID
//		else
//			path[i] = -1;   //当前顶点i无前驱
//	}
//	solved[vID] = 1; //标记顶点vID已求解
//	dist[vID] = 0;   //vID到自身的距离为0
//	path[vID] = -1;  //vID为起始顶点，无前驱
//
//	//依次找出其它n-1个顶点加入已求解集合S
//	for (int i = 1; i < G.VerNum; i++)
//	{
//		minDist = INF;
//		for (int j = 1;j <= G.VerNum;j++)  //在未解顶点中寻找距vID距离最近的顶点，编号保存到v。
//		{
//			if (solved[j] == 0 && dist[j] < minDist)  //j目前尚在V-S中，为未解顶点
//			{
//				v = j;
//				minDist = dist[j];
//			}
//		}
//
//		if (minDist == INF)
//			return;
//
//		solved[v] = 1;  //顶点v已找到最短距离，加入已解集合S中
//
//		//对选中的顶点v，修改未解顶点集V-S中，v的邻接顶点（直接后继）到顶点vID的距离
//		for (int j = 1; j <= G.VerNum; j++)
//		{
//			if (solved[j] == 0 && (minDist + G.AdjMatrix[v][j]) < dist[j])
//			{
//				dist[j] = minDist + G.AdjMatrix[v][j];   //更新顶点j到顶点vID的最短距离。
//				path[j] = v;   //更新顶点j的直接前驱为顶点v
//			}
//		}
//	}
//}
//
////Dijkstra算法的输出
//void PrintDijkstra(Graph& G, int path[], int dist[], int vID)
//{
//	int vPre;  //前驱结点编号
//
//	stack<int> S;  //栈S用于保存vID到目标顶点i的最短路径顶点
//
//	for (int i = 1; i <= G.VerNum; i++)
//	{
//		cout << G.Data[vID] << " => " << G.Data[i];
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
//				cout << G.Data[S.top()];  //依次输出栈中顶点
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
//void Floyd(Graph& G, cellType dist[MaxVerNum][MaxVerNum], int path[MaxVerNum][MaxVerNum])
//{
//	//初始化距离矩阵和路径矩阵
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		for (int j = 1;j <= G.VerNum;j++)
//		{
//			dist[i][j] = G.AdjMatrix[i][j];   //距离矩阵初始化为邻接矩阵
//			//初始化路径矩阵，路径矩阵元素path[i][j]中保存编号j顶点的前驱的顶点编号
//			if (i != j && G.AdjMatrix[i][j] < INF)  //如果i,j之间存在边，则j的前驱为i。否则前驱置为-1
//				path[i][j] = i;
//			else
//				path[i][j] = -1;
//		}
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
//			cout << G.Data[i] << " => " << G.Data[j];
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
//						cout << G.Data[S.top()];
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
////初始化获取每个顶点的入度，存入入度数组inds[]中
//void GetInDegrees(Graph& G, int inds[])
//{
//	for (int j = 1;j <= G.VerNum;j++)  //邻接矩阵列循环
//	{
//		for (int i = 1;i <= G.VerNum;i++)  //邻接矩阵行循环
//		{
//			if (G.AdjMatrix[i][j] >= 1 && G.AdjMatrix[i][j] < INF)
//				inds[j]++;  //编号j的入度加1.
//		}
//	}
//}
//
////拓扑排序算法
//int TopologicalSort(Graph& G, int topoList[])
//{
//	int inds[MaxVerNum];  //定义顶点入度数组
//	stack<int> S;  //定义一个顺序栈，保存入度为0的顶点
//	int v;  //顶点编号
//	int vCount = 0; //记录顶点入度为0的顶点数
//
//
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		inds[i] = 0;  //入度数组初始化
//	}
//
//	//拓扑序列数组初始化
//	for (int i = 1;i < G.VerNum;i++)
//	{
//		topoList[i] = -1;  //初始化顶点编号为-1
//	}
//
//	//从邻接矩阵获取图中各个顶点的初始入度
//	GetInDegrees(G, inds);
//
//	//入度为0的顶点入栈
//	for (int i = 1;i <= G.VerNum;i++)
//	{
//		if (inds[i] == 0)
//		{
//			S.push(i);
//		}
//	}
//
//	while (!S.empty())
//	{
//		v = S.top();  //从栈顶弹出一个入度为0的顶点编号到v
//		S.pop();
//		topoList[vCount + 1] = v;  //当前入度为0顶点v，加入拓扑序列
//		vCount++;  //已处理顶点（入度为0）数加1		
//
//		//与v邻接的顶点的入度减1
//		for (int i = 1;i <= G.VerNum;i++)
//		{
//			if (G.AdjMatrix[v][i] >= 1 && G.AdjMatrix[v][i] < INF && inds[i]>0)
//			{
//				inds[i]--;  //与v邻接的顶点i的入度减1
//				if (inds[i] == 0) //顶点i的入度已经为0，入栈
//				{
//					S.push(i);
//				}
//			}
//		}
//	}
//
//	if (vCount == G.VerNum)
//	{
//		for (int i = 1; i <= G.VerNum; i++)
//		{
//			cout << G.Data[topoList[i]];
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
//void KeyPath(Graph& G, int E[], int L[], int topoList[])
//{
//	int vPre, vSuc;  //保存顶点的前驱顶点和后继顶点编号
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
//			if (G.AdjMatrix[vPre][j] >= 1 && G.AdjMatrix[vPre][j] < INF)
//			{
//				if (E[j] < E[vPre] + G.AdjMatrix[vPre][j])
//				{
//					E[j] = E[vPre] + G.AdjMatrix[vPre][j];  //更新顶点j的最早发生事件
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
//			if (G.AdjMatrix[j][vSuc] >= 1 && G.AdjMatrix[j][vSuc] < INF)
//			{
//				if (L[j] > L[vSuc]-G.AdjMatrix[j][vSuc])
//				{
//					L[j] = L[vSuc] - G.AdjMatrix[j][vSuc];  //更新顶点j的最迟发生事件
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
//	cout << G.Data[v] << " -> ";  //输出源点
//	while (v)
//	{
//		int w = firstAdj(G, v);  //搜索v的第一个邻接点
//		while (w)
//		{
//			if (E[w] == L[w])
//			{
//				cout << G.Data[w];  //若w为关键路径中的顶点，则输出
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
//int main()
//{
//	Graph G;
//	//int path[MaxVerNum][MaxVerNum];
//	//int dist[MaxVerNum][MaxVerNum];
//	int E[MaxVerNum];
//	int L[MaxVerNum];
//	int topoList[MaxVerNum];
//	cout << "使用dag12.grp作为测试数据，" << "求关键路径：" << endl;
//	createMatrixGrp("grpData\\dag12.grp", G);
//	cout << "拓扑序列：";
//	TopologicalSort(G, topoList);
//	cout << endl;
//	KeyPath(G, E, L, topoList);
//	PrintKeyPath(G, E, L, topoList);
//
//	//printGraph(G);
//	return 0;
//}