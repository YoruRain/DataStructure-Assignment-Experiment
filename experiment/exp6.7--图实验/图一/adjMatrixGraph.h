#pragma once
#include<iostream>
#include<string>
#include<queue>
using namespace std;



#define INF 65535          //定义无穷大
#define MaxVerNum  100     //定义最大顶点个数
//typedef int elementType;  //定义图中顶点的数据类型
typedef char elementType;  //定义图中顶点的数据类型
typedef int cellType;      //定义邻接矩阵中元素的数据类型
//对无权图，1-相邻（有边），0-不相邻（无边）
//对有权图，为边的权值，特别是无穷大。
//枚举图的类型--无向图(UDG)，无向网(UDN)，有向图(DG)，有向网(DN)




namespace mGraph
{
    bool visited[MaxVerNum + 1];  //全局数组，标记顶点是否已经访问，visited[0]单元不用

    typedef enum { UDG, UDN, DG, DN } GraphKind;
    typedef struct GraphAdjMatrix
    {
        elementType Data[MaxVerNum + 1];                 //顶点数组，存放顶点元素的值，Data[0]单元不用
        cellType AdjMatrix[MaxVerNum + 1][MaxVerNum + 1];  //邻接矩阵，数组下标为0单元不用，从AdjMatrix[1][1]单元开始
        int VerNum;       //顶点数
        int ArcNum;       //弧（边）数
        GraphKind gKind;  //图的类型:0-无向图；1-无向网；2-有向图；3-有向网
    } Graph;  //图的类型名

    //访问图中顶点
    void visit(Graph& G, int verID)
    {        //顶点编号从1开始，数组0单元不用
        cout << G.Data[verID] << " ";
        visited[verID] = true;
    }

    //查找图中目标顶点
    int LocateVertex(Graph& G, elementType v)
    {
        for (int i = 1;i <= G.VerNum;i++)
        {
            if (G.Data[i] == v)
                return i;
        }
        return -1;
    }

    //求顶点v的第一个邻接点
    int firstAdj(Graph& G, int v)
    {
        int w;
        for (w = 1;w <= G.VerNum;w++)
        {
            if ((G.AdjMatrix[v][w] >= 1) &&
                (G.AdjMatrix[v][w]) < INF)
                return w;    //返回第一个邻接点编号
        }
        return 0;          //未找到邻接点，返回0
    }

    //求顶点v的位于邻接点w后的下一个邻接点
    int nextAdj(Graph& G, int v, int w)
    {
        int k;
        for (k = w + 1;k <= G.VerNum;k++)
        {
            if ((G.AdjMatrix[v][k] >= 1) &&
                (G.AdjMatrix[v][k]) < INF)
                return k;    //返回v的位于w之后的下一个邻接点k
        }
        return 0;           //不存在下一个邻接点，返回0
    }

    //打印图的相关信息
    void printGraph(Graph& G)
    {
        int i = 0, j = 0;
        //打印图的类型
        switch (G.gKind)
        {
        case UDG:
            cout << "图类型：无向图" << endl;
            break;
        case UDN:
            cout << "图类型：无向网" << endl;
            break;
        case DG:
            cout << "图类型：有向图" << endl;
            break;
        case DN:
            cout << "图类型：有向网" << endl;
            break;
        default:
            cout << "图类型错误。" << endl;
            break;
        }
        //打印图的顶点数
        cout << "顶点数：" << G.VerNum << endl;
        //打印图的边数
        cout << "边  数：" << G.ArcNum << endl;
        //打印顶点及其编号
        cout << "编  号：";
        for (i = 1;i <= G.VerNum;i++)
        {
            cout << i << "\t";
        }
        cout << endl;
        cout << "顶  点：";
        for (i = 1;i <= G.VerNum;i++)
        {
            cout << G.Data[i] << "\t";
        }
        cout << endl;

        //打印邻接矩阵
        cout << "图的邻接矩阵：" << endl;
        for (i = 1;i <= G.VerNum;i++)
        {
            cout << "\t";
            for (j = 1;j <= G.VerNum;j++)
            {
                if ((G.gKind == UDN || G.gKind == DN) && G.AdjMatrix[i][j] == INF)
                    cout << "INF" << "\t";  //网，无穷大时，打印“INF”表示
                else
                    cout << G.AdjMatrix[i][j] << "\t";
            }
            cout << endl;
        }

    }

    //删除字符串、字符数组左边空格
    void strLTrim(char* str)
    {
        int i, j;
        int n = 0;
        n = strlen(str) + 1;
        for (i = 0;i < n;i++)
        {
            if (str[i] != ' ')  //找到左起第一个非空格位置
                break;
        }
        //以第一个非空格字符为手字符移动字符串
        for (j = 0;j < n;j++)
        {
            str[j] = str[i];
            i++;
        }
    }

    bool CreateGrpFromFile(const char fileName[], Graph& G)
    {
        FILE* pFile;      //定义顺序表的文件指针
        char str[1000];   //存放读出一行文本的字符串
        char strTemp[10]; //判断是否注释行

        cellType eWeight;     //边的信息，常为边的权值
        GraphKind GrpType;  //图类型枚举变量

        fopen_s(&pFile, fileName, "r");
        if (!pFile)
        {
            printf("错误：文件%s打开失败。\n", fileName);
            return false;
        }

        while (fgets(str, 1000, pFile) != NULL)
        {
            //删除字符串左边空格
            strLTrim(str);
            if (str[0] == '\n')  //空行，继续读取下一行
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)  //跳过注释行
                continue;
            else  //非注释行、非空行，跳出循环
                break;
        }

        //循环结束，str中应该已经是文件标识，判断文件格式
        if (strstr(str, "Graph") == NULL)
        {
            printf("错误：打开的文件格式错误！\n");
            fclose(pFile); //关闭文件
            return false;
        }

        //读取图的类型，跳过空行
        while (fgets(str, 1000, pFile) != NULL)
        {
            //删除字符串左边空格
            strLTrim(str);
            if (str[0] == '\n')  //空行，继续读取下一行
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
                continue;
            else  //非空行，也非注释行，即图的类型标识
                break;
        }

        //设置图的类型
        if (strstr(str, "UDG"))
            GrpType = UDG;  //无向图
        else if (strstr(str, "UDN"))
            GrpType = UDN;  //无向网
        else if (strstr(str, "DG"))
            GrpType = DG;   //有向图
        else if (strstr(str, "DN"))
            GrpType = DN;   //有向网
        else
        {
            printf("错误：读取图的类型标记失败！\n");
            fclose(pFile); //关闭文件
            return false;
        }

        //读取顶点元素，到str。跳过空行
        while (fgets(str, 1000, pFile) != NULL)
        {
            //删除字符串左边空格
            strLTrim(str);
            if (str[0] == '\n')  //空行，继续读取下一行
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
                continue;
            else  //非空行，也非注释行，即图的顶点元素行
                break;
        }

        //顶点数据放入图的顶点数组	
        char* context;
        char* token = strtok_s(str, " ", &context);
        int nNum = 1;
        while (token != NULL)
        {
            G.Data[nNum] = *token; // atoi(token);	//顶点数据转换为整数，若为字符则不需转换		
            token = strtok_s(NULL, " ", &context);
            nNum++;
        }
        nNum--;   //顶点数

        //图的邻接矩阵初始化
        int nRow = 1;  //矩阵行下标，从1开始
        int nCol = 1;  //矩阵列下标，从1开始
        if (GrpType == UDG || GrpType == DG)
        {
            for (nRow = 1; nRow <= nNum; nRow++)
                for (nCol = 1; nCol <= nNum; nCol++)
                    G.AdjMatrix[nRow][nCol] = 0;
        }
        else
        {
            for (nRow = 1; nRow <= nNum; nRow++)
                for (nCol = 1; nCol <= nNum; nCol++)
                    G.AdjMatrix[nRow][nCol] = INF;  //INF表示无穷大
        }

        //循环读取边的数据到邻接矩阵

        int edgeNum = 0;  //边的数量
        elementType Nf, Ns; //边或弧的2个相邻顶点
        while (fgets(str, 1000, pFile) != NULL)
        {
            //删除字符串左边空格
            strLTrim(str);
            if (str[0] == '\n')  //空行，继续读取下一行
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)  //注释行，跳过，继续读取下一行
                continue;

            token = strtok_s(str, " ", &context);  //以空格为分隔符，分割一行数据，写入邻接矩阵

            if (token == NULL)  //分割为空串，失败退出
            {
                printf("错误：读取图的边数据失败！\n");
                fclose(pFile); //关闭文件
                return false;
            }
            Nf = *token;  //获取边的第一个顶点

            token = strtok_s(NULL, " ", &context);  //读取下一个子串，即第二个顶点
            if (token == NULL)  //分割为空串，失败退出
            {
                printf("错误：读取图的边数据失败！\n");
                fclose(pFile); //关闭文件
                return false;
            }

            Ns = *token;  //获取边的第二个顶点
            //从第一个顶点获取行号		
            for (nRow = 1; nRow <= nNum; nRow++)
            {
                if (G.Data[nRow] == Nf)  //从顶点列表找到第一个顶点的编号
                    break;
            }
            //从第二个顶点获取列号		
            for (nCol = 1; nCol <= nNum; nCol++)
            {
                if (G.Data[nCol] == Ns)  //从顶点列表找到第二个顶点的编号
                    break;
            }

            //如果为网，读取权值
            if (GrpType == UDN || GrpType == DN)
            {
                token = strtok_s(NULL, " ", &context);  //读取下一个子串，即边的附加信息，常为边的权重
                if (token == NULL)  //分割为空串，失败退出
                {
                    printf("错误：读取图的边数据失败！\n");
                    fclose(pFile); //关闭文件
                    return false;
                }
                eWeight = atoi(token);  //取得边的附加信息
            }
            if (GrpType == UDN || GrpType == DN)  //如果为网，邻接矩阵中对应的边设置权值，否则置为1
                G.AdjMatrix[nRow][nCol] = eWeight;
            else
                G.AdjMatrix[nRow][nCol] = 1;  //atoi(token);	//字符串转为整数

            edgeNum++;   //边数加1
        }

        G.VerNum = nNum;  //图的顶点数
        if (GrpType == UDG || GrpType == UDN)
            G.ArcNum = edgeNum / 2;  //无向图或网的边数等于统计的数字除2  
        else
            G.ArcNum = edgeNum;

        G.gKind = GrpType;  //图的类型

        fclose(pFile); //关闭文件
        return true;
    }

    //从文件创建邻接矩阵表示的图
    bool createMatrixGrp(string fileName, Graph& G)
    {
        const char* fileNameChar = fileName.c_str();
        if (!CreateGrpFromFile(fileNameChar, G))
        {
            return false;
        }
        return true;
    }

    //深度优先遍历单个连通分量
    void DFS(Graph& G, int v)
    {
        visit(G, v);              //访问v编号结点
        int w = firstAdj(G, v);   //取v的第一个邻接点
        while (w)
        {
            if (!visited[w])          //若邻接点存在且未被访问
            {
                DFS(G, w);            //则对该邻接点进行递归深度优先遍历
            }
            w = nextAdj(G, v, w); //递归完成后，再取v的位于w后的下一个邻接点，进行下一轮循环
        }
    }

    //深度优先遍历全图
    void DFSTraverse(Graph& G, int v)
    {
        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;  //初始化访问标记数组
        }

        DFS(G, v);  //从指定的顶点v开始深度优先遍历其所在的连通分量

        for (int i = 1; i <= G.VerNum; i++)  //遍历完成后，检查所有顶点
        {
            if (!visited[i])
            {
                DFS(G, i);  //若有未访问的顶点，则从该顶点开始深度优先遍历所在连通分量
            }
        }
    }

    //广度优先遍历单个连通分量
    void BFS(Graph& G, int v)
    {
        visit(G, v);        //访问顶点v
        queue<int> Q;
        Q.push(v);          //将v入队
        while (!Q.empty())  //队列不为空时
        {
            int w = Q.front();      //取队头记录于w
            Q.pop();                //w出队
            int x = firstAdj(G, w); //取w的第一个邻接点
            while (x)
            {
                if (!visited[x])    //当邻接点存在且未访问时
                {
                    visit(G, x);    //访问该邻接点
                    Q.push(x);      //将该结点入队
                }
                x = nextAdj(G, w, x);  //取顶点w位于x后的下一个邻接点，记录于x
            }
        }
    }

    //广度优先遍历全图
    void BFSTraverse(Graph& G, int v)
    {
        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;  //初始化访问标记数组
        }

        BFS(G, v);  //从指定的顶点v开始深度优先遍历其所在的连通分量
        for (int i = 1; i <= G.VerNum; i++)
        {
            if (!visited[i])
            {
                BFS(G, i);  //若有未访问的顶点，则从该顶点开始深度优先遍历所在连通分量
            }
        }
    }

    //求图的边（弧）的数目
    int Enum(Graph& G)
    {
        int num = 0;  //对邻接矩阵内的有效元素进行计数
        //遍历邻接矩阵
        for (int i = 1; i <= G.VerNum; i++)
        {
            for (int j = 1; j <= G.VerNum; j++)
            {
                if ((G.AdjMatrix[i][j] >= 1) && G.AdjMatrix[i][j] < INF)
                {
                    num++;  //若矩阵内的元素为有效值，则num+1
                }
            }
        }
        if (G.gKind == UDG || G.gKind == UDN)
        {
            return num / 2;  //对无向图或无向网，边数等于有效元素数目除以2
        }
        else return num;  //对有向图或有向网，弧数等于有效元素数目
    }

    int inTree[MaxVerNum + 1] = { 0 }; //标记顶点已经在Prim生成树中，或已经访问过。1或true--已访问，0或false--未访问
    //inTree[0]单元未用
    //或者为标记已经在集合U中的顶点
    //保存候选边的信息
    typedef struct minEdgeType
    {
        int v;              //V-U中当前选中的顶点编号，从1开始。即刚从V-U中选出放到U中的顶点
        cellType eWeight;  //U中某个顶点到V-U中当前顶点v的最小距离
    } MinEdgeType;

    //保存已经选择的边的信息
    typedef struct selectedEdge
    {
        int vBegin;  //选中边的起始顶点编号，从1开始
        int vEnd;    //选中边的结束顶点编号，从1开始
        cellType eWeight;
    } SelectedEdgeType;

    //检查图G中编号为vBegin和vEnd之间是否有边
    int HasEdge(Graph& G, int vBegin, int vEnd)
    {
        if (G.gKind == UDN || G.gKind == DN)  //网情况
        {
            if (G.AdjMatrix[vBegin][vEnd] != INF)  //权值非无穷大即有边
            {
                return 1;  //有边，返回1
            }
            else
            {
                return 0;  //无边，返回0
            }
        }
        else  //图情况
        {
            if (G.AdjMatrix[vBegin][vEnd] == 1)  //顶点编号与数组下标差1
            {
                return 1;  //有边，返回1
            }
            else
            {
                return 0;  //无边，返回0
            }
        }
    }

    //初始化候选边数组，和已经选择边数组
    void InitMinEdges(Graph& G, MinEdgeType minEdges[], int vID)
    {
        for (int i = 1;i <= G.VerNum;i++)
        {
            //初始化候选边数组
            if (HasEdge(G, vID, i))
            {
                minEdges[i].v = vID;
                minEdges[i].eWeight = G.AdjMatrix[vID][i];  //权值初始化为无穷大
            }
            else
                minEdges[i].eWeight = INF;
        }
    }

    //从候选边集合中选出最小边，返回在V-U中的关联顶点编号
    int GetMinEdge(Graph& G, MinEdgeType minEdges[])
    {
        cellType eMin = INF;  //保存最小的权值
        int j = 0;
        for (int i = 1;i <= G.VerNum;i++)
        {
            if (inTree[i] == 0 && minEdges[i].eWeight < eMin)
            {
                j = i;  //如果当前编号为i的顶点在集合V-U中，且权值比eMin小，暂选为最小边
                eMin = minEdges[i].eWeight;
            }
        }
        return j;  //j即为V-U中，最小边关联顶点的编号
    }


    void ChangeMinEdgesWeight(Graph& G, MinEdgeType minEdges[], int vID)
    {
        //对新选出的编号为vID的顶点（新加入集合U中），调整候选边集合
        for (int i = 1; i <= G.VerNum; i++)
        {
            if (inTree[i] == 0)  //编号i顶点在V-U中，不在U中
            {
                //检查vID与i之间是否相邻（有边）
                //检查U中顶点vID与i之间的边权值是否更小，若更小则更新(vID,i)权值
                if (HasEdge(G, vID, i) && G.AdjMatrix[vID][i] < minEdges[i].eWeight)
                {
                    minEdges[i].v = vID;
                    minEdges[i].eWeight = G.AdjMatrix[vID][i];
                }
            }
        }
    }

    void Prim(Graph& G, int vID)
    {

        MinEdgeType minEdges[MaxVerNum];  //minEdges[i]的下标加1，即i+1为选定边的起始点
        //minEdges[i].v为选定边的终点  

        int	curID;  //当前选择顶点编号
        cellType wAll = 0;  //权值总和

        InitMinEdges(G, minEdges, vID);  //初始化候选边数组

        inTree[vID] = true;  //标记vID已在生成树上，即集合U中

        for (int i = 1;i < G.VerNum;i++)  //选择n-1条边，形成生成树
        {
            curID = GetMinEdge(G, minEdges);  //选择V-U中最小边关联的顶点		
            inTree[curID] = true;  //标记curID已选进U中
            ChangeMinEdgesWeight(G, minEdges, curID);  //修改权值
        }

        cout << endl;  //输出结果
        cout << "Prim生成树起始顶点：" << G.Data[vID] << "，编号：" << vID << endl;
        cout << "选择的边和权值：" << endl;
        for (int i = 1; i <= G.VerNum; i++)
        {
            if (i != vID)
            {
                cout << "(" << G.Data[minEdges[i].v] << "," << G.Data[i] << ")";
                cout << " 或 (" << minEdges[i].v << "," << i << ")  权值：" << minEdges[i].eWeight << endl;
                wAll += minEdges[i].eWeight;
            }
        }
        cout << "生成树总权值：" << wAll << endl;
        cout << endl;

    }

    //定义边的结构类型
    typedef struct edgeType
    {
        int vBegin;  //边的起始顶点编号，从1开始
        int vEnd;    //边的终止顶点编号，从1开始
        cellType eWeight;  //边的权值
    }EdgeType;

    //从图的邻接矩阵读取所有边的信息，存储到一个数组中
    void GetEdges(Graph& G, EdgeType edges[])
    {
        int k = 0;  //作为边的编号
        for (int i = 1;i <= G.VerNum;i++)  //行循环
        {
            for (int j = 1;j <= G.VerNum;j++)  //列循环
            {
                if ((G.AdjMatrix[i][j] >= 1) && (G.AdjMatrix[i][j] < INF))  //数组下标与顶点编号相同
                {
                    edges[k].vBegin = i;  //边的第一顶点
                    edges[k].vEnd = j;    //边的第二顶点 
                    edges[k].eWeight = G.AdjMatrix[i][j];  //边的权值
                    k++;
                }
            }
        }
    }

    //获取当前可用最小边
    EdgeType GetMinEdge(Graph& G, EdgeType edges[], int edgeUsed[], int& n)  //n为返回的最小边在edges[]数组中的下标
    {
        EdgeType minEdge;
        cellType wMin = INF;  //保存最小权值
        int M;  //控制循环次数
        if (G.gKind == UDG || G.gKind == UDN)
        {
            M = G.ArcNum * 2;  //无向网，无向图，应为对称性，邻接居中有效数据是边数的2倍
        }
        else
        {
            M = G.ArcNum;    //有向图，有向网中，M即为图的边数
        }

        for (int i = 0; i < M;i++) //因为无向图邻接矩阵对称中，有效数据是边数的2倍，所以乘2
        {
            if (edgeUsed[i] == 0 && edges[i].eWeight < wMin)
            {
                wMin = edges[i].eWeight;
                minEdge.eWeight = edges[i].eWeight;;
                minEdge.vBegin = edges[i].vBegin;
                minEdge.vEnd = edges[i].vEnd;
                n = i;
            }
        }
        return minEdge;  //返回取得的最小边
    }

    void Kruskal(Graph& G)
    {
        int conVerID[MaxVerNum];  //顶点的连通分量编号数组
        EdgeType edges[MaxVerNum * MaxVerNum];  //存放图的所有边信息
        EdgeType treeEdges[MaxVerNum];        //存放生成树中的边信息，n-1条

        int edgeUsed[MaxVerNum * MaxVerNum];  //辅助数组，标记图中的边是否已经尝试过。1--已用过，0--未用过
        //也可以用排序算法先对图的所有边进行排序来完成这个工作

        EdgeType minEdge;  //保存最小边
        int k = 0;
        int conID;  //边的终止顶点的连通分量的编号

        int n;  //返回的最小边的序号

        //获取图所有边的信息，存入数组edges[]
        GetEdges(G, edges);

        //初始化可用边数组--可用排序算法取代
        int M;  //循环次数
        if (G.gKind == UDG || G.gKind == UDN)
        {
            M = G.ArcNum * 2; //因为无向图、无向网邻接矩阵对称，有效数据是边数的2倍，所以乘2
        }
        else
        {
            M = G.ArcNum;
        }

        for (int i = 0; i < M; i++)
        {
            edgeUsed[i] = 0;
        }

        //初始化连通分量编号。开始每个顶点作为一个连通分量，每个一个编号，从1开始，与顶点编号相同
        for (int i = 1;i <= G.VerNum;i++)
        {
            conVerID[i] = i;  //顶点编号与数组下标差1
        }

        for (int i = 1; i < G.VerNum; i++)  //取出n-1条边，构成生成树
        {
            minEdge = GetMinEdge(G, edges, edgeUsed, n);
            while (conVerID[minEdge.vBegin] == conVerID[minEdge.vEnd])
            {
                edgeUsed[n] = 1;  //2个顶点属于同一个连通分量，必构成回路，此最小边不可用
                minEdge = GetMinEdge(G, edges, edgeUsed, n); //继续取下一条最小边，直到取得可用边为止
            }
            //到此取得了1条可用最小边，加入生成树中
            treeEdges[i] = minEdge;
            conID = conVerID[minEdge.vEnd]; //取得最小边的终点编号
            //conID=conVerID[minEdge.vBegin]; //取得最小边的起点编号

            for (int j = 1;j <= G.VerNum;j++)  //合并连通编号到最小编号
            {
                if (conVerID[j] == conID)  //所有连通分量编号为conID的顶点，连通分量编号都改为最小边起始顶点的连通号
                {
                    conVerID[j] = conVerID[minEdge.vBegin];
                }
            }


            edgeUsed[n] = 1;

        }

        //输出结果	
        cellType wAll = 0;  //总权值
        cout << endl;  //输出结果
        cout << "Kruskal最小生成树：" << endl;
        cout << "选择的边和权值：" << endl;
        for (int i = 1;i < G.VerNum;i++)  //n-1条边
        {
            cout << "(" << G.Data[treeEdges[i].vBegin] << "," << G.Data[treeEdges[i].vEnd] << ")";
            cout << " 或 (" << treeEdges[i].vBegin << "," << treeEdges[i].vEnd << ")  权值：" << treeEdges[i].eWeight << endl;
            wAll += treeEdges[i].eWeight;
        }
        cout << "生成树总权值：" << wAll << endl;
        cout << endl;

    }

    //修改DFS算法以构造生成树或生成森林
    void DFS_getTree(Graph& G, int v0, Graph& spTree)
    {
        visit(G, v0);
        int w = firstAdj(G, v0);
        while (w)
        {
            if (!visited[w])
            {
                //访问v0的邻接点w时，在生成树的邻接矩阵中标记对应元素为1
                spTree.AdjMatrix[v0][w] = 1;
                spTree.AdjMatrix[w][v0] = 1;
                DFS_getTree(G, w, spTree);
            }
            w = nextAdj(G, v0, w);
        }
    }

    //DFS遍历全图，构造全图的生成树或生成森林
    void DFSTraverse_getTree(Graph& G, int v0, Graph& spTree)
    {
        spTree.VerNum = G.VerNum;  //生成树（森林）的顶点数等于图的顶点数
        for (int i = 1; i <= spTree.VerNum; i++)
        {
            for (int j = 1; j <= spTree.VerNum; j++)
            {
                spTree.AdjMatrix[i][j] = 0;  //初始化生成树或生成森林的邻接矩阵
            }
        }

        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;
        }

        DFS_getTree(G, v0, spTree);

        for (int i = 1; i <= G.VerNum; i++)
        {
            if (!visited[i])
            {
                DFS_getTree(G, i, spTree);
            }
        }
    }

    //打印图的邻接矩阵
    void printMatrix(Graph& G)
    {
        for (int i = 1; i <= G.VerNum; i++)
        {
            cout << "\t";
            for (int j = 1; j <= G.VerNum; j++)
            {
                cout << G.AdjMatrix[i][j] << "\t";
            }
            cout << endl;
        }
    }

    //修改BFS算法以构造生成树或生成森林
    void BFS_getTree(Graph& G, int v0, Graph& spTree)
    {
        visit(G, v0);
        queue<int> Q;
        Q.push(v0);
        while (!Q.empty())
        {
            int w = Q.front();
            Q.pop();
            int x = firstAdj(G, w);
            while (x)
            {
                if (!visited[x])
                {
                    //访问v的邻接点w时，在生成树的邻接矩阵中标记对应元素为1
                    spTree.AdjMatrix[x][w] = 1;
                    spTree.AdjMatrix[w][x] = 1;
                    visit(G, x);    //访问该邻接点
                    Q.push(x);      //将该结点入队
                }
                x = nextAdj(G, w, x);  //取顶点w位于x后的下一个邻接点，记录于x
            }
        }
    }

    //BFS遍历全图，构造全图的生成树或生成森林
    void BFSTraverse_getTree(Graph& G, int v0, Graph& spTree)
    {
        spTree.VerNum = G.VerNum;  //生成树（森林）的顶点数等于图的顶点数
        for (int i = 1; i <= spTree.VerNum; i++)
        {
            for (int j = 1; j <= spTree.VerNum; j++)
            {
                spTree.AdjMatrix[i][j] = 0;  //初始化生成树或生成森林的邻接矩阵
            }
        }

        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;
        }

        BFS_getTree(G, v0, spTree);
        for (int i = 1; i <= G.VerNum; i++)
        {
            if (!visited[i])
            {
                BFS_getTree(G, i, spTree);
            }
        }
    }
}


