/**
 * @file   LinkedStack.h
 * @brief  链栈
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//LinkedStack.h
//链栈
//============================
#ifndef LINKEDSTACK_H
#define LINKEDSTACK_H

#include <iostream>
using namespace std;

template <typename T>
class LinkedStack{
public:
    /**
     * @brief 构造空链栈，栈顶指针为 nullptr
     */
    LinkedStack();
    /**
     * @brief 析构，先 clear 再释放剩余节点
     */
    ~LinkedStack();
    /**
     * @brief 压栈（头插）
     * @param data 入栈数据
     */
    void push(T data);
    /**
     * @brief 弹栈
     * @return 原栈顶数据；空栈时打印提示并返回 T()
     */
    T pop();
    /**
     * @brief 读取栈顶但不弹出
     * @return 栈顶数据；空栈时打印提示并返回 T()
     */
    T getTop();
    /**
     * @brief 删除全部节点，栈顶置空
     */
    void clear();
    /**
     * @return 栈为空返回 true
     */
    bool isEmpty() const;
    /**
     * @brief 从栈顶到栈底输出全部数据
     */
    void print() const;
private:
    struct Node{
        T data;
        Node *next;
    };
    Node *mpTop;
};

template <typename T>
LinkedStack<T>::LinkedStack():mpTop(nullptr){}

template <typename T>
LinkedStack<T>::~LinkedStack(){
    clear();
}

template <typename T>
void LinkedStack<T>::push(T data){
    Node *pNewNode = new Node;
    pNewNode->data = data;
    pNewNode->next = mpTop;
    mpTop = pNewNode;
}

template <typename T>
T LinkedStack<T>::pop(){
    if( isEmpty() ){
        cout<<"Stack is empty"<<endl;
        return -1;
    }
    T tmpData = mpTop->data;
    Node *pDelNode = mpTop;
    mpTop = mpTop->next;
    delete pDelNode;
    return tmpData;
}

template <typename T>
T LinkedStack<T>::getTop(){
    if( isEmpty() ){
        cout<<"Stack is empty"<<endl;
        return -1;
    }
    return mpTop->data;
}

template <typename T>
void LinkedStack<T>::clear(){
    Node *pDelNode = nullptr;
    while(mpTop){
        pDelNode = mpTop;
        mpTop = mpTop->next;
        delete pDelNode;
        pDelNode = nullptr;
    }
}

template <typename T>
bool LinkedStack<T>::isEmpty() const{
    return mpTop == nullptr;
}

template <typename T>
void LinkedStack<T>::print() const{
    cout<<"LinkedStatck :"<<endl;
    cout<<"Top";
    int nIdx = 0;
    for( Node *pNode = mpTop ; pNode ; pNode = pNode->next ){
        cout<<"<-"<<pNode->data;
        nIdx++;
        if( nIdx%5 == 0 )
            cout<<endl;
    }
    cout<<"<-Bottom"<<endl<<endl;
}

#endif // LINKEDSTACK_H
