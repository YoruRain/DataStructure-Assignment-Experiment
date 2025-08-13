#include "linkedList.h"
//int main()
//{
//    cout <<"              ___________________________________________________________________________ " << endl;
//    cout <<"             |                           单链表实现以下功能                              |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |1.在第i个结点位置插入值为x的结点                                           |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |2.删除单链表中第i个元素结点                                                |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |3.在一个递增有序的单链表L中插入一个值为x的元素，并保持其递增有序特性       |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |4.将单链表Ｌ中的奇数项和偶数项（元素值）结点分别放入新的单链表中           |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |5.求两个递增有序单链表L1和L2中的公共元素，放入新的单链表L3中               |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |6.删除递增有序单链表中的重复元素                                           |" << endl;
//    cout <<"             |                                                                           |" << endl;
//    cout <<"             |7.合并递增有序单链表L1、L2，合并后用L1的头结点作为头结点，删除多余的结点   |" << endl;
//    cout <<"             |___________________________________________________________________________|" << endl;
//    cout << endl;
//    int n, x, i;
//    linkList L, L1, L2;
//
//    cout << "输入要执行的功能：";
//    cin >> n;
//    switch(n)
//    {
//    case 1:
//        creatList(L);
//        cout << "输入要插入的数：";
//        cin >> x;
//        cout << "输入要插入的位置：";
//        cin >> i;
//        listInsert(L, i, x);
//        delete L;
//        break;
//    case 2:
//        creatList(L);
//        cout << "输入要删除的位置：";
//        cin >> i;
//        listDelete(L, i);
//        delete L;
//        break;
//    case 3:
//        creatList(L);
//        cout << "输入要插入的数：";
//        cin >> x;
//        incListInsert(L, x);
//        delete L;
//        break;
//    case 4:
//        creatList(L);
//        listSeparate(L);
//        delete L;
//        break;
//    case 5:
//        cout << "L1:" << endl;
//        creatList(L1);
//        cout << "L2:" << endl;
//        creatList(L2);
//        listCommon(L1, L2);
//        delete L1;
//        delete L2;
//        break;
//    case 6:
//        creatList(L);
//        incListDelete(L);
//        delete L;
//        break;
//    case 7:
//        cout << "L1:" << endl;
//        creatList(L1);
//        cout << "L2:" << endl;
//        creatList(L2);
//        listUnite(L1, L2);
//
//    }//switch
//    delete L;
//}
