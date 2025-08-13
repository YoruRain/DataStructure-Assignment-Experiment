#include "adjMatrixGraph.h"
#include "adjLinkedListGraph.h"

int main()
{
	char n = '#';
	mGraph::Graph mG;
	lGraph::Graph lG;

	while (n)
	{
		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           图实现以下功能                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.实现Dijkstra算法，求解给定图G指定顶点到其余顶点之间的最短路径            |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.实现Floyd算法，求解给定图G各顶点之间的最短路径                           |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.求解给定图G的拓扑序列                                                    |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.求解给定AOE网的关键路径                                                  |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~4）（输入 Q 退出系统）：";
		cin >> n;
		switch (n)
		{
		case '1':
		{
			int path[MaxVerNum];
			int dist[MaxVerNum];
			cout << "现在进行第一组数据测试：使用图udn6.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udn6.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn6.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Dijkstra(mG, path, dist, 1);
			mGraph::PrintDijkstra(mG, path, dist, 1);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Dijkstra(lG, path, dist, 1);
			lGraph::PrintDijkstra(lG, path, dist, 1);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图udn8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Dijkstra(mG, path, dist, 1);
			mGraph::PrintDijkstra(mG, path, dist, 1);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Dijkstra(lG, path, dist, 1);
			lGraph::PrintDijkstra(lG, path, dist, 1);

			cout << endl;
			system("pause");
			cout << "现在进行第三组数据测试：使用图dn8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Dijkstra(mG, path, dist, 1);
			mGraph::PrintDijkstra(mG, path, dist, 1);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Dijkstra(lG, path, dist, 1);
			lGraph::PrintDijkstra(lG, path, dist, 1);

			cout << endl;
			system("pause");
			cout << "现在进行第四组数据测试：使用图dn10.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn10.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn10.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Dijkstra(mG, path, dist, 1);
			mGraph::PrintDijkstra(mG, path, dist, 1);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Dijkstra(lG, path, dist, 1);
			lGraph::PrintDijkstra(lG, path, dist, 1);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '2':
		{
			int path[MaxVerNum][MaxVerNum];
			int dist[MaxVerNum][MaxVerNum];
			//cout << "现在进行第一组数据测试：使用图udn6.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udn6.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn6.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Floyd(mG, path, dist);
			mGraph::PrintFloyd(mG, path, dist);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Floyd(lG, path, dist);
			lGraph::PrintFloyd(lG, path, dist);
			lGraph::DestroyGraph(lG);
			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图udn8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Floyd(mG, path, dist);
			mGraph::PrintFloyd(mG, path, dist);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Floyd(lG, path, dist);
			lGraph::PrintFloyd(lG, path, dist);

			cout << endl;
			system("pause");
			cout << "现在进行第三组数据测试：使用图dn8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Floyd(mG, path, dist);
			mGraph::PrintFloyd(mG, path, dist);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Floyd(lG, path, dist);
			lGraph::PrintFloyd(lG, path, dist);

			cout << endl;
			system("pause");
			cout << "现在进行第四组数据测试：使用图dn10.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn10.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn10.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::Floyd(mG, path, dist);
			mGraph::PrintFloyd(mG, path, dist);
			cout << "\n使用邻接表表示：" << endl;
			lGraph::Floyd(lG, path, dist);
			lGraph::PrintFloyd(lG, path, dist);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			int topoList[MaxVerNum];
			cout << "现在进行第一组数据测试：使用图top6dg1.grp" << endl;
			mGraph::createMatrixGrp("grpData\\top6dg1.grp", mG);
			lGraph::createLinkedGrp("grpData\\top6dg1.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::TopologicalSort(mG, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			lGraph::TopologicalSort(lG, topoList);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图top7dg1.grp" << endl;
			mGraph::createMatrixGrp("grpData\\top7dg1.grp", mG);
			lGraph::createLinkedGrp("grpData\\top7dg1.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::TopologicalSort(mG, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			lGraph::TopologicalSort(lG, topoList);

			cout << endl;
			system("pause");
			cout << "现在进行第三组数据测试：使用图dn8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::TopologicalSort(mG, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			lGraph::TopologicalSort(lG, topoList);

			cout << endl;
			system("pause");
			cout << "现在进行第四组数据测试：使用图dn10.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dn10.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn10.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			mGraph::TopologicalSort(mG, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			lGraph::TopologicalSort(lG, topoList);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			int topoList[MaxVerNum], E[MaxVerNum], L[MaxVerNum];
			int adjMatrix[MaxVerNum][MaxVerNum];
			cout << "现在进行第一组数据测试：使用图dag11.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dag11.grp", mG);
			lGraph::createLinkedGrp("grpData\\dag11.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "拓扑序列：";
			mGraph::TopologicalSort(mG, topoList);
			cout << endl;
			mGraph::KeyPath(mG, E, L, topoList);
			mGraph::PrintKeyPath(mG, E, L, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			cout << "拓扑序列：";
			lGraph::createAdjMatrix(lG, adjMatrix);
			lGraph::TopologicalSort(lG, topoList);
			cout << endl;
			lGraph::KeyPath(lG, E, L, topoList, adjMatrix);
			lGraph::PrintKeyPath(lG, E, L, topoList);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图dag12.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dag12.grp", mG);
			lGraph::createLinkedGrp("grpData\\dag12.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "拓扑序列：";
			mGraph::TopologicalSort(mG, topoList);
			cout << endl;
			mGraph::KeyPath(mG, E, L, topoList);
			mGraph::PrintKeyPath(mG, E, L, topoList);
			cout << "\n\n使用邻接表表示：" << endl;
			cout << "拓扑序列：";
			lGraph::createAdjMatrix(lG, adjMatrix);
			lGraph::TopologicalSort(lG, topoList);
			cout << endl;
			lGraph::KeyPath(lG, E, L, topoList, adjMatrix);
			lGraph::PrintKeyPath(lG, E, L, topoList);

			cout << endl;

			system("pause");
			system("cls");
			break;
		}
		case 'q':
		case 'Q':
			cout << "已退出系统，谢谢使用！" << endl;
			lGraph::DestroyGraph(lG);
			exit(0);
		default:
			cout << "输入有误！请重新输入" << endl;
			break;
		}
	}
	return 0;
}