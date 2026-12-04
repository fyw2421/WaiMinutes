/**
 * @file   DoubleLinkedList.h
 * @brief  双向链表
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//DoublelinkedList.h
//双向链表
//============================
#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include <iostream>
#include <iomanip>
using namespace std;

template<typename T>
class DoubleLinkedList{
public:
    /**
     * @brief 构造带头结点的空双向链表
     */
    DoubleLinkedList();
    /**
     * @brief 析构，释放全部数据节点与头结点
     */
    ~DoubleLinkedList();
    /**
     * @return 链表中数据节点个数（不含头结点）
     */
    int length();
    /**
     * @brief 在指定下标前插入节点
     * @param data 待插入数据
     * @param nIndex 插入位置，范围 [0, length())
     * @return 位置合法并插入成功返回 true，越界返回 false
     */
    bool insert(T data,int nIndex); // nIndex : [0,mLength)
    /**
     * @brief 删除指定下标的节点
     * @param nIndex 待删除位置，范围 [0, length())
     * @return 被删节点的数据；越界或删尾节点失败时返回 T()
     */
    T remove(int nIndex);
    /**
     * @brief 按值查找
     * @param data 待查找数据
     * @return 首次匹配的下标，未找到返回 -1
     */
    int find(T data);
    /**
     * @brief 从头结点后第一个节点起输出全部数据（每行最多 5 个）
     */
    void print();
private:
    struct Node{
        T data;
        Node *prior;
        Node *next;
    };

    Node *__getNode(int nIndex); // nIndex : [-1,mLength),-1 is head
private:
    int mLength;
    Node *mpHead;
};

template<typename T>
DoubleLinkedList<T>::DoubleLinkedList():mLength(0){
    mpHead = new Node;
    mpHead->prior = nullptr;
    mpHead->next = nullptr;
}

template<typename T>
DoubleLinkedList<T>::~DoubleLinkedList(){
    Node *pNode = nullptr;
    while(mpHead->next){
        pNode = mpHead->next;
        mpHead->next = pNode->next;
        delete pNode;
        pNode = nullptr;
    }
    delete mpHead;
    mpHead = nullptr;
}

template<typename T>
int DoubleLinkedList<T>::length(){
    return mLength;
}

template<typename T>
bool DoubleLinkedList<T>::insert(T data,int nIndex){

    //move the pointer to the previous position of the destination
    Node *pNode = __getNode(nIndex-1);
    if( pNode == nullptr)
        return false;

    Node *pInsertNode = new Node;
    pInsertNode->data = data;
    pInsertNode->prior = nullptr;
    pInsertNode->next = nullptr;

    pInsertNode->next = pNode->next;
    if( pNode->next)
        pNode->next->prior = pInsertNode;
    pInsertNode->prior = pNode;
    pNode->next = pInsertNode;

    mLength++;

    return true;
}

template<typename T>
T DoubleLinkedList<T>::remove(int nIndex){

    //move the pointer to the previous position of the destination
    Node *pNode = __getNode(nIndex-1);
    if( pNode == nullptr )
        return T();

    Node *pDelNode = pNode->next;
    // deleting the tail node: pDelNode->next is null, must not dereference it
    if( pDelNode == nullptr )
        return T();
    pNode->next = pDelNode->next;
    if( pDelNode->next )
        pDelNode->next->prior = pNode;

    T tmpData = pDelNode->data;
    delete pDelNode;
    pDelNode = nullptr;

    mLength--;

    return tmpData;
}

template<typename T>
int DoubleLinkedList<T>::find(T data){
    Node *pNode = mpHead;
    int nIndex = 0;
    while( pNode->next ){
        pNode = pNode->next;
        if( pNode->data == data)
            return nIndex;
        nIndex++;
    }
    return -1;
}

template<typename T>
void DoubleLinkedList<T>::print(){
    int nCnt = 0;
    cout<<"Head";
    for( Node *pNode = mpHead->next ; pNode ; pNode = pNode->next){
        cout<<"->"<<left<<setw(2)<<pNode->data;
        nCnt++;
        if( nCnt % 5 == 0 )
            cout<<endl;
    }
}

template<typename T>
typename DoubleLinkedList<T>::Node *DoubleLinkedList<T>::__getNode(int nIndex){
    Node *pNode = mpHead;
    int nIdx = -1;
    while( pNode && nIdx < nIndex ){
        pNode = pNode->next;
        nIdx++;
    }
    if( pNode == nullptr || nIdx > nIndex ){
        cout<<"index error!"<<endl;
        return nullptr;
    }
    return pNode;
}
#endif // DOUBLELINKLIST_H
