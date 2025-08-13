#include "adjLinkedListGraph.h"
#include "adjMatrixGraph.h"

int main()
{
	char n = '#';
	mGraph::Graph mG;
	lGraph::Graph lG;
	mGraph::Graph mspTree;
	lGraph::Graph lspTree;

	while (n)
	{
		cout << "              ___________________________________________________________________________ " << endl;
		cout << "             |                           图实现以下功能                                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |1.打印出图（网）的两种遍历序列                                             |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |2.求给定图中的边（或弧）的数目                                             |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |3.从V0出发深度优先遍历图G，并构造出相应的生成树或生成森林                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |4.从V0出发广度优先遍历图G，并构造出相应的生成树或生成森林                  |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |5.实现Prim算法，求解下列给定图G的最小生成树                                |" << endl;
		cout << "             |                                                                           |" << endl;
		cout << "             |6.实现Kruskal算法，求解下列给定图G的最小生成树                             |" << endl;
		cout << "             |___________________________________________________________________________|" << endl;
		cout << endl;
		cout << "请输入要执行的功能（1~6）（输入 Q 退出系统）：";
		cin >> n;
		switch (n)
		{
		case '1':
		{
			cout << "现在进行第一组数据测试：使用图udg8.grp，从1号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udg8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "深度优先遍历：";
			mGraph::BFSTraverse(mG, 1);
			cout << "\n广度优先遍历：";
			mGraph::DFSTraverse(mG, 1);
			cout << endl;
			cout << "\n使用邻接表表示：" << endl;
			cout << "深度优先遍历：";
			lGraph::BFSTraverse(lG, 1);
			cout << "\n广度优先遍历：";
			lGraph::DFSTraverse(lG, 1);

			cout << endl;
			system("pause");
			cout << endl;
			cout << "现在进行第二组数据测试：使用图udg115.grp，从2号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udg115.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg115.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "深度优先遍历：";
			mGraph::BFSTraverse(mG, 2);
			cout << "\n广度优先遍历：";
			mGraph::DFSTraverse(mG, 2);
			cout << endl;
			cout << "\n使用邻接表表示：" << endl;
			cout << "深度优先遍历：";
			lGraph::BFSTraverse(lG, 2);
			cout << "\n广度优先遍历：";
			lGraph::DFSTraverse(lG, 2);

			cout << endl;
			system("pause");
			cout << endl;
			cout << "现在进行第三组数据测试：使用图dg6.grp，从3号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\dg6.grp", mG);
			lGraph::createLinkedGrp("grpData\\dg6.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "深度优先遍历：";
			mGraph::BFSTraverse(mG, 3);
			cout << "\n广度优先遍历：";
			mGraph::DFSTraverse(mG, 3);
			cout << endl;
			cout << "\n使用邻接表表示：" << endl;
			cout << "深度优先遍历：";
			lGraph::BFSTraverse(lG, 3);
			cout << "\n广度优先遍历：";
			lGraph::DFSTraverse(lG, 3);

			cout << endl;
			system("pause");
			cout << endl;

			cout << "现在进行第四组数据测试：使用图f14.grp，从4号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\f14.grp", mG);
			lGraph::createLinkedGrp("grpData\\f14.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "深度优先遍历：";
			mGraph::BFSTraverse(mG, 4);
			cout << "\n广度优先遍历：";
			mGraph::DFSTraverse(mG, 4);
			cout << endl;
			cout << "\n使用邻接表表示：" << endl;
			cout << "深度优先遍历：";
			lGraph::BFSTraverse(lG, 4);
			cout << "\n广度优先遍历：";
			lGraph::DFSTraverse(lG, 4);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '2':
		{
			cout << "现在进行第一组数据测试：使用图udg8.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udg8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg8.grp", lG);
			cout << "使用邻接矩阵表示：图的边数为：" << mGraph::Enum(mG);
			cout << "\n使用邻接表表示：图的边数为：" << lGraph::Enum(lG);

			cout << endl;
			system("pause");
			cout << "\n现在进行第二组数据测试：使用图udg115.grp" << endl;
			mGraph::createMatrixGrp("grpData\\udg115.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg115.grp", lG);
			cout << "使用邻接矩阵表示：图的边数为：" << mGraph::Enum(mG);
			cout << "\n使用邻接表表示：图的边数为：" << lGraph::Enum(lG);

			cout << endl;
			system("pause");
			cout << "\n现在进行第三组数据测试：使用图dg6.grp" << endl;
			mGraph::createMatrixGrp("grpData\\dg6.grp", mG);
			lGraph::createLinkedGrp("grpData\\dg6.grp", lG);
			cout << "使用邻接矩阵表示：图的边数为：" << mGraph::Enum(mG);
			cout << "\n使用邻接表表示：图的边数为：" << lGraph::Enum(lG);

			cout << endl;
			system("pause");
			cout << "\n现在进行第四组数据测试：使用图f14.grp" << endl;
			mGraph::createMatrixGrp("grpData\\f14.grp", mG);
			lGraph::createLinkedGrp("grpData\\f14.grp", lG);
			cout << "使用邻接矩阵表示：图的边数为：" << mGraph::Enum(mG);
			cout << "\n使用邻接表表示：图的边数为：" << lGraph::Enum(lG);

			cout << endl;
			system("pause");
			system("cls");
			break;
		}
		case '3':
		{
			cout << "现在进行第一组数据测试：使用图udg8.grp，从3号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udg8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::DFSTraverse_getTree(mG, 3, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::DFSTraverse_getTree(lG, 3, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图dg6.grp，从5号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\dg6.grp", mG);
			lGraph::createLinkedGrp("grpData\\dg6.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::DFSTraverse_getTree(mG, 5, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::DFSTraverse_getTree(lG, 5, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第三组数据测试：使用图udn8.grp，从6号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::DFSTraverse_getTree(mG, 6, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::DFSTraverse_getTree(lG, 6, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第四组数据测试：使用图dn10.grp，从4号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\dn10.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn10.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::DFSTraverse_getTree(mG, 4, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::DFSTraverse_getTree(lG, 4, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			system("pause");
			system("cls");
			break;
		}
		case '4':
		{
			cout << "现在进行第一组数据测试：使用图udg8.grp，从3号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udg8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udg8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::BFSTraverse_getTree(mG, 3, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::BFSTraverse_getTree(lG, 3, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第二组数据测试：使用图dg6.grp，从5号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\dg6.grp", mG);
			lGraph::createLinkedGrp("grpData\\dg6.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::BFSTraverse_getTree(mG, 5, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::BFSTraverse_getTree(lG, 5, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第三组数据测试：使用图udn8.grp，从6号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\udn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn8.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::BFSTraverse_getTree(mG, 6, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::BFSTraverse_getTree(lG, 6, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			cout << endl;
			system("pause");
			cout << "现在进行第四组数据测试：使用图dn10.grp，从4号顶点开始遍历" << endl;
			mGraph::createMatrixGrp("grpData\\dn10.grp", mG);
			lGraph::createLinkedGrp("grpData\\dn10.grp", lG);
			cout << "使用邻接矩阵表示：" << endl;
			cout << "顶点遍历序列：";
			mGraph::BFSTraverse_getTree(mG, 4, mspTree);
			cout << "\n生成树的邻接矩阵表示：" << endl;
			mGraph::printMatrix(mspTree);
			cout << "\n使用邻接表表示：" << endl;
			cout << "顶点遍历序列：";
			lGraph::BFSTraverse_getTree(lG, 4, lspTree);
			cout << "\n生成树的邻接表表示：" << endl;
			lGraph::printList(lspTree);

			system("pause");
			system("cls");
			break;
		}
		case '5':
		{
			cout << "使用图udn6.grp进行测试" << endl;
			mGraph::createMatrixGrp("grpData\\udn6.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn6.grp", lG);
			cout << "使用邻接矩阵表示：";
			mGraph::Prim(mG, 1);
			cout << "使用邻接表表示：";
			lGraph::Prim(lG, 1);

			system("pause");
			system("cls");
			break;
		}
		case '6':
		{
			cout << "使用图udn8.grp进行测试" << endl;
			mGraph::createMatrixGrp("grpData\\udn8.grp", mG);
			lGraph::createLinkedGrp("grpData\\udn8.grp", lG);
			cout << "使用邻接矩阵表示：";
			mGraph::Kruskal(mG);
			cout << "使用邻接表表示：";
			lGraph::Kruskal(lG);
			system("pause");
			system("cls");
			break;
		}
		case 'Q':
		case 'q':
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