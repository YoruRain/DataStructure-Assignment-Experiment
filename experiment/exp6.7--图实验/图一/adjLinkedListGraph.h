#pragma once
#include<iostream>
#include<string>
#include<queue>
using namespace std;



#define INF 65535          //定义无穷大
#define MaxVerNum  100     //定义最大顶点个数

typedef char elementType;  //定义图中顶点的数据类型
typedef int eInfoType;     //边链表中关于边的信息的数据类型，比如，带权图中可以表示边的权值  
typedef int cellType;      //定义邻接矩阵中元素的数据类型
//对无权图，1-相邻（有边），0-不相邻（无边）
//对有权图，为边的权值，特别是无穷大。




namespace lGraph
{
    bool visited[MaxVerNum + 1];  //全局数组，标记顶点是否已经访问，visited[0]单元不用

    typedef enum { UDG, UDN, DG, DN } GraphKind;  //枚举图的类型--无向图，无向网，有向图，有向网

    typedef struct eNode       //边链表结点结构
    {
        int adjVer;            //邻接顶点地址，此处为顶点在顶点表中序号，从1开始
        eInfoType eInfo;       //边链表中表示边的相关信息，比如表的权值
        struct eNode* next;    //指向边链表中的下一个结点
    }EdgeNode;                 //边链表结点类型

    typedef struct vNode       //顶点表中元素结构
    {
        elementType data;      //存放图中顶点的数据
        EdgeNode* firstEdge;   //指向此顶点关联的第一条边的指针，即边链表的头指针
    }VerNode;

    typedef struct GraphAdjLinkList
    {
        VerNode VerList[MaxVerNum + 1];  //存放顶点的顺序表，数组0单元不用
        int VerNum;                    //顶点数
        int ArcNum;                    //弧（边）数
        GraphKind gKind;               //图的类型:0-无向图；1-无向网；2-有向图；3-有向网
    }Graph;                            //图的类型名

    //访问图中顶点
    void visit(Graph& G, int verID)
    {         //顶点编号从1开始，数组0单元不用
        cout << G.VerList[verID].data << " ";
        visited[verID] = true;
    }

    //图中查找目标顶点
    int LocateVertex(Graph& G, elementType v)
    {
        for (int i = 1;i <= G.VerNum;i++)
        {
            if (G.VerList[i].data == v)
                return i;
        }
        return -1;
    }

    //搜索顶点v的第一个邻接顶点
    int firstAdj(Graph& G, int v)
    {
        EdgeNode* p;
        p = G.VerList[v].firstEdge;
        if (p)
            return p->adjVer;
        else
            return 0;
    }

    //搜索顶点v位于邻接点w之后的下一个邻接点
    int nextAdj(Graph& G, int v, int w)
    {
        EdgeNode* p;
        p = G.VerList[v].firstEdge;         //取顶点v的边链表头指针
        while (p->next)
        {
            if (p->adjVer == w)
                return p->next->adjVer;  //返回w之后下一个邻接点编号
            p = p->next;
        }
        return 0;                        //未找到下一个邻接点，返回0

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
        cout << "编号\t顶点\t边链表" << endl;
        EdgeNode* p;
        for (i = 1;i <= G.VerNum;i++)
        {
            cout << i << "\t" << G.VerList[i].data << "\t";
            p = G.VerList[i].firstEdge;
            while (p != NULL)
            {
                cout << p->adjVer << "\t";
                p = p->next;
            }
            cout << endl;
        }
        cout << endl;
        //打印邻接矩阵
        //cout << "邻接矩阵：" << endl;
        //for (i = 1;i <= G.VerNum;i++)
        //{
        //	cout << "\t";
        //	p = G.VerList[i].firstEdge;
        //	j = 1;
        //	while (p != NULL || j <= G.VerNum)
        //	{
        //		if ((j <= G.VerNum) && (p != NULL) && j == p->adjVer)  //有边
        //		{
        //			cout << p->eInfo << "\t";
        //			j++;
        //			p = p->next;
        //		}
        //		else   //无边
        //		{
        //			if (G.gKind == UDN || G.gKind == DN)
        //				cout << "INF" << "\t";  //网，无边时打印权值为无穷大，用“INF”表示
        //			else
        //				cout << "0" << "\t";    //图，无边时用0表示
        //			j++;
        //		}

        //	}
        //	cout << endl;
        //}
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

    bool CreateGraphFromFile(const char fileName[], Graph& G)
    {
        FILE* pFile;
        char str[1000];
        char strTemp[10];

        int i = 0, j = 0;
        int edgeNum = 0;

        eInfoType eWeight;
        GraphKind graphType;

        fopen_s(&pFile, fileName, "r");
        if (!pFile)
        {
            printf("错误：文件%s打开失败。\n", fileName);
            return false;
        }

        while (fgets(str, 1000, pFile) != NULL)
        {
            strLTrim(str);
            if (str[0] == '\n')
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)
                continue;
            else
                break;
        }

        if (strstr(str, "Graph") == NULL)
        {
            printf("错误：打开的文件格式错误！\n");
            fclose(pFile);
            return false;
        }

        while (fgets(str, 1000, pFile) != NULL)
        {
            strLTrim(str);
            if (str[0] == '\n')
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)
                continue;
            else
                break;
        }

        if (strstr(str, "UDG"))
            graphType = UDG;
        else if (strstr(str, "UDN"))
            graphType = UDN;
        else if (strstr(str, "DG"))
            graphType = DG;
        else if (strstr(str, "DN"))
            graphType = DN;
        else
        {
            printf("错误：读取图的类型标记失败！\n");
            fclose(pFile);
            return false;
        }

        while (fgets(str, 1000, pFile) != NULL)
        {
            strLTrim(str);
            if (str[0] == '\n')
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)
                continue;
            else
                break;
        }

        char* context;
        char* token = strtok_s(str, " ", &context);
        int nNum = 0;
        while (token != NULL)
        {
            G.VerList[nNum + 1].data = *token;
            G.VerList[nNum + 1].firstEdge = NULL;
            token = strtok_s(NULL, " ", &context);
            nNum++;
        }

        int nRow = 1;
        int nCol = 1;
        EdgeNode* eR;
        EdgeNode* p;

        elementType Nf, Ns;
        while (fgets(str, 1000, pFile) != NULL)
        {
            strLTrim(str);
            if (str[0] == '\n')
                continue;

            strncpy_s(strTemp, str, 2);
            if (strstr(strTemp, "//") != NULL)
                continue;

            char* token = strtok_s(str, " ", &context);

            if (token == NULL)
            {
                printf("错误：读取图的边数据失败！\n");
                fclose(pFile);
                return false;
            }
            Nf = *token;

            token = strtok_s(NULL, " ", &context);
            if (token == NULL)
            {
                printf("错误：读取图的边数据失败！\n");
                fclose(pFile);
                return false;
            }

            Ns = *token;
            for (nRow = 1; nRow <= nNum; nRow++)
            {
                if (G.VerList[nRow].data == Nf)
                    break;
            }

            for (nCol = 1; nCol <= nNum; nCol++)
            {
                if (G.VerList[nCol].data == Ns)
                    break;
            }

            if (graphType == UDN || graphType == DN)
            {
                token = strtok_s(NULL, " ", &context);
                if (token == NULL)
                {
                    printf("错误：读取图的边数据失败！\n");
                    fclose(pFile);
                    return false;
                }
                eWeight = atoi(token);
            }

            eR = G.VerList[nRow].firstEdge;
            while (eR != NULL && eR->next != NULL)
            {
                eR = eR->next;
            }

            p = new EdgeNode;
            p->adjVer = nCol;
            if (graphType == UDN || graphType == DN)
                p->eInfo = eWeight;
            else
                p->eInfo = 1;
            p->next = NULL;

            if (G.VerList[nRow].firstEdge == NULL)
            {
                G.VerList[nRow].firstEdge = p;
                eR = p;
            }
            else
            {
                eR->next = p;
                eR = p;
            }

            edgeNum++;
        }

        G.VerNum = nNum;
        if (graphType == UDG || graphType == UDN)
            G.ArcNum = edgeNum / 2;
        else
            G.ArcNum = edgeNum;

        G.gKind = graphType;

        fclose(pFile);
        return true;
    }

    //从文件创建邻接矩阵表示的图
    bool createLinkedGrp(string fileName, Graph& G)
    {
        const char* fileNameChar = fileName.c_str();
        if (!CreateGraphFromFile(fileNameChar, G))
        {
            return false;
        }
        return true;
    }

    //销毁图
    void DestroyGraph(Graph& G)
    {
        EdgeNode* p, * u;
        int vID;
        for (vID = 1; vID <= G.VerNum; vID++)  //循环删除每个顶点的边链表
        {
            p = G.VerList[vID].firstEdge;
            G.VerList[vID].firstEdge = NULL;
            while (p)  //循环删除当前顶点所有的关联边 
            {
                u = p->next;  //u指向下一个边结点
                delete(p);  //删除当前边结点
                p = u;
            }
        }
        p = NULL;
        u = NULL;
        G.VerNum = -1;  //编辑图已经销毁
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
        int num = 0;  //对所有边链表的结点进行计数
        //遍历顶点表
        for (int i = 1; i <= G.VerNum; i++)
        {
            EdgeNode* p = G.VerList[i].firstEdge;  //取表中顶点的边链表头指针，存于变量p中
            while (p)  //若p不为空
            {
                num++;  //则将num+1
                p = p->next;  //取p的下一个边指针于p，进行下一轮循环
            }
        }
        if (G.gKind == UDG || G.gKind == UDN)
        {
            return num / 2;  //对无向图或无向网，边数等于边链表结点数之和除以2
        }
        else return num;  //对有向图或有向网，弧数等于边链表结点数之和
    }

    //打印邻接表
    void printList(Graph& G)
    {
        for (int i = 1; i <= G.VerNum; i++)
        {
            cout << i << "  " << G.VerList[i].data;
            EdgeNode* p = G.VerList[i].firstEdge;
            if (p)
            {
                cout << " -> ";
            }
            while (p)
            {
                cout << p->adjVer;
                p = p->next;
                if (p)
                {
                    cout << " -> ";
                }
            }
            cout << endl;
        }
    }

    //构造生成树（森林）的邻接表
    void buildList(Graph& spTree, int v, int w)
    {
        EdgeNode* p = new EdgeNode;  //申请新边链表结点
        p->adjVer = w;               //存入边的邻接点信息，即编号w
        p->next = NULL;              //将结点的next指针置空

        EdgeNode* t = spTree.VerList[v].firstEdge;  //指针t指向顶点表中编号为v的边链表头指针
        if (!t)  //若t为空
        {
            spTree.VerList[v].firstEdge = p;  //则新结点作为顶点的首条边
        }
        else
        {
            while (t->next)
            {
                t = t->next;  //否则，向边链表后搜寻，直到最后一个边链表结点
            }
            t->next = p;  //将p插入至边链表尾
        }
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
                //在邻接表中创建新的边链表结点
                buildList(spTree, v0, w);
                buildList(spTree, w, v0);

                DFS_getTree(G, w, spTree);
            }
            w = nextAdj(G, v0, w);
        }
    }

    //DFS遍历全图，构造全图的生成树或生成森林
    void DFSTraverse_getTree(Graph& G, int v0, Graph& spTree)
    {
        spTree.VerNum = G.VerNum;  //生成树（森林）的顶点数等于图的顶点数

        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;

            //初始化生成树（森林）的顶点表，并将各顶点的边链表头指针置空
            spTree.VerList[i].data = G.VerList[i].data;
            spTree.VerList[i].firstEdge = NULL;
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
                    //在邻接表中创建新的边链表结点
                    buildList(spTree, x, w);
                    buildList(spTree, w, x);
                    visit(G, x);
                    Q.push(x);
                }
                x = nextAdj(G, w, x);
            }
        }
    }

    //BFS遍历全图，构造全图的生成树或生成森林
    void BFSTraverse_getTree(Graph& G, int v0, Graph& spTree)
    {
        spTree.VerNum = G.VerNum;  //生成树（森林）的顶点数等于图的顶点数

        for (int i = 1; i <= G.VerNum; i++)
        {
            visited[i] = false;  //初始化访问标记数组

            //初始化生成树（森林）的顶点表，并将各顶点的边链表头指针置空
            spTree.VerList[i].data = G.VerList[i].data;
            spTree.VerList[i].firstEdge = NULL;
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

    int inTree[MaxVerNum + 1] = { 0 }; //标记顶点已经在Prim生成树中，或已经访问过。1或true--已访问，0或false--未访问
    //inTree[0]单元未用
    //或者为标记已经在集合U中的顶点
    //保存候选边的信息
    typedef struct minEdgeType
    {
        int v;              //V-U中当前选中的顶点编号，从1开始。即刚从V-U中选出放到U中的顶点
        cellType eWeight;  //U中某个顶点到V-U中当前顶点v的最小距离
    } MinEdgeType;


    ////同时返回此边的权值，用引用或指针返回
    //eWeight为当前边的权值
    //检查图G中编号为vBegin和vEnd之间是否有边
    int HasEdge(Graph& G, int vBegin, int vEnd, eInfoType& eWeight)
    {
        EdgeNode* p;  //边链表结点指针

        int f = 0;  //是否有边的标记
        eWeight = INF;  //边的权值初始化为无穷大

        p = G.VerList[vBegin].firstEdge;
        while (p)
        {
            if (p->adjVer == vEnd)
            {
                f = 1;  //vBegin与vEnd之间有边，退出循环，返回1
                eWeight = p->eInfo;
                break;
            }
            p = p->next;
        }
        return f;
    }


    //初始化候选边数组，和已经选择边数组
    void InitMinEdges(Graph& G, MinEdgeType minEdges[], int vID)
    {
        eInfoType eWeight;
        for (int i = 1;i <= G.VerNum;i++)
        {
            //初始化候选边数组
            if (HasEdge(G, vID, i, eWeight))
            {
                minEdges[i].v = vID;
                minEdges[i].eWeight = eWeight;
            }
            else
                minEdges[i].eWeight = INF;
        }
    }

    //从候选边集合中选出最小边，返回在V-U中的关联顶点编号
    int GetMinEdge(Graph& G, MinEdgeType minEdges[])
    {
        eInfoType eMin = INF;  //保存最小的权值
        int j;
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

    //新选出一条最小边后，顶点加入U中，更新其邻接顶点的最小权值
    void ChangeMinEdgesWeight(Graph& G, MinEdgeType minEdges[], int vID)
    {
        //对新选出的编号为vID的顶点（新加入集合U中），调整候选边集合
        eInfoType eWeight;
        for (int i = 1;i <= G.VerNum;i++)
        {
            if (inTree[i] == 0)  //编号i顶点在V-U中，不在U中
            {
                //检查vID与i之间是否相邻（有边）
                //检查U中顶点vID与i之间的边权值是否更小，若更小则更新(vID,i)权值
                if (HasEdge(G, vID, i, eWeight) && eWeight < minEdges[i].eWeight)
                {
                    minEdges[i].v = vID;
                    minEdges[i].eWeight = eWeight;
                }
            }
        }
    }

    void Prim(Graph& G, int vID)
    {

        MinEdgeType minEdges[MaxVerNum];  //minEdges[i]的下标加1，即i+1为选定边的起始点
        //minEdges[i].v为选定边的终点  

        int	curID;  //当前选择顶点编号
        eInfoType wAll = 0;  //权值总和

        InitMinEdges(G, minEdges, vID);  //初始化候选边数组

        inTree[vID] = true;  //标记vID已在生成树上，即集合U中

        for (int i = 1;i < G.VerNum;i++)  //选择n-1条边，形成生成树
        {
            curID = GetMinEdge(G, minEdges);  //选择V-U中最小边关联的顶点		
            inTree[curID] = true;  //标记curID已选进U中
            ChangeMinEdgesWeight(G, minEdges, curID);  //修改权值		
        }

        cout << endl;  //输出结果
        cout << "Prim生成树起始顶点：" << G.VerList[vID].data << "，编号：" << vID << endl;
        cout << "选择的边和权值：" << endl;
        for (int i = 1;i <= G.VerNum;i++)
        {

            if (i != vID)
            {
                cout << "(" << G.VerList[minEdges[i].v].data << "," << G.VerList[i].data << ")";
                cout << " 或 (" << minEdges[i].v << "," << i << ")  权值：" << minEdges[i].eWeight << endl;
                wAll += minEdges[i].eWeight;
            }
        }
        cout << "生成树总权值：" << wAll << endl;
        cout << endl;
    }

    typedef struct edgetype
    {
        int vBegin;  //边的起始顶点编号，从1开始 
        int vEnd;    //边的另一顶点编号，从1开始
        eInfoType eWeight;  //边的权值
    }EdgeType;

    //从图的邻接链表读取所有边的信息，存储到一维数组edges[]中
    void GetEdges(Graph& G, EdgeType edges[])
    {
        int i;
        int k = 0;
        EdgeNode* p;
        for (i = 1;i <= G.VerNum;i++)
        {
            p = G.VerList[i].firstEdge;
            while (p)
            {
                edges[k].vBegin = LocateVertex(G, G.VerList[i].data);  //由顶点数据获取顶点编号
                edges[k].vEnd = p->adjVer;
                edges[k].eWeight = p->eInfo;

                p = p->next;
                k++;
            }
        }

        //for(i=0;i<k;i++)
        //{
        //	cout<<edges[i].vBegin<<"<-->"<<edges[i].vEnd<<"\t"<<edges[i].eWeight<<endl;
        //}
    }

    //获取当前可用最小边--替代方法：对edges[]数组进行递增排序后，就不需要此函数
    EdgeType GetMinEdge(Graph& G, EdgeType edges[], int edgeUsed[], int& n)  //n为返回的最小边在edges[]数组中的下标
    {
        EdgeType minEdge;
        eInfoType wMin = INF;  //保存最小权值
        int i, M;
        if (G.gKind == UDN || G.gKind == UDG)
            M = G.ArcNum * 2;  //无向图和无向网，由于对称性，edges[]有效数据个数是边数的2倍	
        else
            M = G.ArcNum;
        for (i = 0;i < M;i++)
        {
            if (edgeUsed[i] == 0 && edges[i].eWeight < wMin)
            {
                wMin = edges[i].eWeight;
                minEdge.eWeight = edges[i].eWeight;
                minEdge.vBegin = edges[i].vBegin;
                minEdge.vEnd = edges[i].vEnd;
                n = i;
            }
        }

        return minEdge;  //返回取得的最小边
    }

    //Kruskal算法
    void Kruskal(Graph& G)
    {
        int conVerID[MaxVerNum];  //存放连通分量（子树）编号
        EdgeType edges[MaxVerNum * MaxVerNum];  //存放所有的边信息
        EdgeType treeEdges[MaxVerNum - 1];  //存放生成树的所有边信息，共n-1条边

        int edgeUsed[MaxVerNum * MaxVerNum];  //与edges[]数组对应，标记一条边是否已经使用过。1--已用过，0--未用过
        //也可以用排序算法先对图的所有边进行排序来完成这个工作。
        EdgeType minEdge;  //保存最小边

        int n;  //返回的最小边的序号
        int conID;  //获取连通分量编号

        int M;  //循环次数
        if (G.gKind == UDG || G.gKind == UDN)
            M = G.ArcNum * 2; //因为无向图、无向网邻接矩阵对称，有效数据是边数的2倍，所以乘2
        else
            M = G.ArcNum;   //有向图或有向网，M=边数

        //获取图所有边的信息，存入数组edges[]
        GetEdges(G, edges);

        for (int i = 0; i < M; i++)
            edgeUsed[i] = 0;  //标记edges[]中所有边都可用。

        //初始化连通分量编号。开始每个顶点作为一个连通分量，每个一个编号，从1开始，与顶点编号相同
        for (int i = 1;i <= M;i++)
        {
            conVerID[i] = i;  //顶点编号与数组下标差1
        }

        for (int i = 1; i < G.VerNum; i++)  //取出n-1条边，构成生成树
        {
            minEdge = GetMinEdge(G, edges, edgeUsed, n);  //取得本轮循环的最小边
            while (conVerID[minEdge.vBegin] == conVerID[minEdge.vEnd])  //当前最小边2个顶点已经属于同一个连通分量，不可用，继续取下一条最小边、
            {
                edgeUsed[n] = 1; //标记边edges[n]（从0开始）不可用
                minEdge = GetMinEdge(G, edges, edgeUsed, n);  //继续取下一条最小边
            }
            //取得有效最小边，加入最小生成树中
            treeEdges[i] = minEdge;
            conID = conVerID[minEdge.vBegin];  //取得此最小边开始顶点的连通编号

            for (int j = 1;j <= G.VerNum;j++)
            {
                if (conVerID[j] == conID)
                    conVerID[j] = conVerID[minEdge.vEnd];
            }

            edgeUsed[i] = 1;  //当前最小边标记为已使用边
        }
        //输出结果	
        eInfoType wAll = 0;  //总权值
        cout << endl;  //输出结果
        cout << "Kruskal最小生成树：" << endl;
        cout << "选择的边和权值：" << endl;
        for (int i = 1;i < G.VerNum;i++)  //n-1条边
        {
            cout << "(" << G.VerList[treeEdges[i].vBegin].data << "," << G.VerList[treeEdges[i].vEnd].data << ")";
            cout << " 或 (" << treeEdges[i].vBegin << "," << treeEdges[i].vEnd << ")  权值：" << treeEdges[i].eWeight << endl;
            wAll += treeEdges[i].eWeight;
        }
        cout << "生成树总权值：" << wAll << endl;
        cout << endl;

    }
}