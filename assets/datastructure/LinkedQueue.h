/**
 * @file   LinkedQueue.h
 * @brief  链队列
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//LinkedQueue.h
//链队列
//============================
#ifndef LINKEDQUEUE_H
#define LINKEDQUEUE_H

#include <iostream>
using namespace std;

template <typename T>
class LinkedQueue{
public:
    /**
     * @brief 构造空链队列，首尾指针均为 nullptr
     */
    LinkedQueue();
    /**
     * @brief 析构，先 clear 再释放剩余节点
     */
    ~LinkedQueue();
    /**
     * @brief 入队（尾插）
     * @param data 入队数据
     */
    void enter(T data);
    /**
     * @brief 出队（头删）
     * @return 队头数据；空队列时打印提示并返回 T()
     */
    T leave();
    /**
     * @return 队列为空返回 true
     */
    bool isEmpty();
    /**
     * @brief 删除全部节点，首尾指针置空
     */
    void clear();
    /**
     * @brief 从队头到队尾输出全部数据
     */
    void print();
private:
    struct Node{
        T data;
        Node *next;
    };
    Node *mpFront;
    Node *mpRear;
};

template <typename T>
LinkedQueue<T>::LinkedQueue():mpFront(nullptr),mpRear(nullptr){
}

template <typename T>
LinkedQueue<T>::~LinkedQueue(){
    clear();
}

template <typename T>
void LinkedQueue<T>::enter(T data){
    Node *pNewNode = new Node;
    pNewNode->data = data;
    pNewNode->next = nullptr;
    if( mpRear == nullptr )
        mpFront = mpRear = pNewNode;
    else{
        mpRear->next = pNewNode;
        mpRear = pNewNode;
    }
}

template <typename T>
T LinkedQueue<T>::leave(){
    if( isEmpty()){
        cout<<"Queue is empty"<<endl;
        return -1;
    }
    T tmpData = mpFront->data;
    Node *pDelNode = mpFront;
    mpFront = mpFront->next;
    // 弹出最后一个节点后 mpRear 会悬空，下次 enter() 会写已释放内存
    if( mpFront == nullptr )
        mpRear = nullptr;
    delete pDelNode;
    return tmpData;
}

template <typename T>
bool LinkedQueue<T>::isEmpty(){
    return mpFront == nullptr;
}

template <typename T>
void LinkedQueue<T>::clear(){
    Node *pNode = mpFront ;
    while( mpFront ){
        pNode = mpFront;
        mpFront = mpFront->next;
        delete pNode;
    }
    mpFront = mpRear = nullptr;
}

template <typename T>
void LinkedQueue<T>::print(){
    cout<<"LinkedQueue :"<<endl;
    cout<<"Front";
    int nCnt = 0;
    for( Node *pNode = mpFront ; pNode ; pNode = pNode->next ){
        cout<<"->"<<pNode->data;
        nCnt++;
        if( nCnt%5 ==0)
            cout<<endl;
    }
    cout<<"->Rear"<<endl<<endl;
}

#endif // LINKEDQUEUE_H
