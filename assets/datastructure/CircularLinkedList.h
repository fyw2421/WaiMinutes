/**
 * @file   CircularLinkedList.h
 * @brief  循环链表-带头结点
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//CircularLinkedList.h
//循环链表-带头结点
//============================
#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <iostream>
#include <iomanip>
using namespace std;

template<typename T>
class CircularLinkedList{
public:
    /**
     * @brief 构造带头结点的空循环链表
     */
    CircularLinkedList();
    /**
     * @brief 析构，先 clear 再释放头结点
     */
    ~CircularLinkedList();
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
     * @return 被删节点的数据；越界时打印错误并返回 T()
     */
    T remove(int nIndex);
    /**
     * @brief 按值查找
     * @param data 待查找数据
     * @return 首次匹配的下标，未找到返回 -1
     */
    int find(T data);
    /**
     * @brief 删除全部数据节点，保留头结点并使其自环
     */
    void clear();
    /**
     * @brief 从头结点后第一个节点起输出全部数据
     */
    void print();
private:
    struct Node{
        T data;
        Node *next;
    };
    Node *__getNode(int nIndex); // nIndex : [-1,mLength),-1 is head
private:
    int mLength;
    Node *mpHead;
};

template<typename T>
CircularLinkedList<T>::CircularLinkedList():mLength(0){
    mpHead = new Node;
    mpHead->next = mpHead;
}

template<typename T>
CircularLinkedList<T>::~CircularLinkedList(){
    clear();
    delete mpHead;
    mpHead = nullptr;
}

template<typename T>
int CircularLinkedList<T>::length(){
    return mLength;
}

template<typename T>
bool CircularLinkedList<T>::insert(T data,int nIndex){

    //move the pointer to the previous position of the destination
    Node *pNode = __getNode(nIndex-1);
    if( pNode == nullptr)
        return false;

    Node *pInsertNode = new Node;
    pInsertNode->data = data;
    pInsertNode->next = mpHead;

    pInsertNode->next = pNode->next;
    pNode->next = pInsertNode;

    mLength++;
    return true;
}

template<typename T>
T CircularLinkedList<T>::remove(int nIndex){

    //move the pointer to the previous position of the destination
    Node *pNode = __getNode(nIndex-1);
    if( pNode == nullptr )
        return false;

    Node *pDelNode = pNode->next;
    pNode->next = pDelNode->next;
    T tmpData = pDelNode->data;

    delete pDelNode;
    pDelNode = nullptr;

    mLength--;

    return tmpData;
}

template<typename T>
int CircularLinkedList<T>::find(T data){
    Node *pNode = mpHead;
    int nIndex = 0;
    while( pNode->next != mpHead ){
        pNode = pNode->next;
        if( pNode->data == data)
            return nIndex;
        nIndex++;
    }
    return -1;
}

template<typename T>
void CircularLinkedList<T>::clear(){
    Node *pNode = nullptr;
    while( mpHead->next != mpHead ){
        pNode = mpHead->next;
        mpHead->next = pNode->next;
        delete pNode;
        pNode = nullptr;
        mLength--;
    }
}

template<typename T>
void CircularLinkedList<T>::print(){
    int nCnt = 0;
    cout<<"Head";
    for( Node *pNode = mpHead->next ; pNode != mpHead ; pNode = pNode->next){
        cout<<"->"<<left<<setw(2)<<pNode->data;
        nCnt++;
        if( nCnt % 5 == 0 )
            cout<<endl;
    }
    cout<<"->Head"<<endl;
}

template<typename T>
typename CircularLinkedList<T>::Node *CircularLinkedList<T>::__getNode(int nIndex){
    if( nIndex < -1 || nIndex > mLength ){
        cout<<"index error!"<<endl;
        return nullptr;
    }
    Node *pNode = mpHead;
    int nIdx = -1;
    while( pNode->next != mpHead && nIdx < nIndex ){
        pNode = pNode->next;
        nIdx++;
    }
    if( nIdx > nIndex ){
        cout<<"index error!"<<endl;
        return nullptr;
    }
    return pNode;
}

#endif // CIRCULARLINKLIST_H
