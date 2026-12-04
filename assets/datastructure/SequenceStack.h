/**
 * @file   SequenceStack.h
 * @brief  顺序栈
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//SequenceStack.h
//顺序栈
//============================
#ifndef SEQUENCESTACK_H
#define SEQUENCESTACK_H

#include <iostream>
using namespace std;

template <typename T>
class SequenceStack{
public:
    /**
     * @brief 构造顺序栈并分配定长数组
     * @param nMaxSize 最大容量，默认 10
     */
    SequenceStack(int nMaxSize=10);
    /**
     * @brief 析构，释放数据数组
     */
    ~SequenceStack();
    /**
     * @brief 压栈
     * @param data 入栈数据
     * @return 栈未满并压入成功返回 true
     */
    bool push(T data);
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
     * @brief 将栈顶下标置 -1，逻辑清空
     */
    void clear();
    /**
     * @return 栈顶下标为 -1 时返回 true
     */
    bool isEmpty() const;
    /**
     * @return 栈顶下标等于容量-1 时返回 true
     */
    bool isFull() const;
    /**
     * @brief 从栈顶到栈底输出全部数据
     */
    void print() const;
private:
    T *mData;
    const int mMaxSize;
    int mTop;
};

template <typename T>
SequenceStack<T>::SequenceStack(int nMaxSize):mMaxSize(nMaxSize),mTop(-1){
    mData = new T[nMaxSize];
}

template <typename T>
SequenceStack<T>::~SequenceStack(){
    delete[] mData;
    mData = nullptr;
    mTop = -1;
}

template <typename T>
bool SequenceStack<T>::push(T data){
    if( isFull() ){
        cout<<"Stack is Full"<<endl;
        return false;
    }
    mData[ ++mTop ] = data;
    return true;
}

template <typename T>
T SequenceStack<T>::pop(){
    if( isEmpty() ){
        cout<<"Stack is empty"<<endl;
        return -1;
    }
    T tmpData = mData[ mTop-- ];
    return tmpData;
}

template <typename T>
T SequenceStack<T>::getTop(){
    if( isEmpty() ){
        cout<<"Stack is empty"<<endl;
        return -1;
    }
    return mData[ mTop ];
}

template <typename T>
void SequenceStack<T>::clear(){
    mTop = -1;
}

template <typename T>
bool SequenceStack<T>::isEmpty() const{
    return mTop == -1;
}

template <typename T>
bool SequenceStack<T>::isFull() const{
    return mMaxSize == mTop + 1;
}

template <typename T>
void SequenceStack<T>::print() const{
    cout<<"SequenceStatck :"<<endl;
    cout<<"Top";
    for( int nIdx = mTop ; nIdx >= 0 ; nIdx-- ){
        cout<<"<-"<<mData[ nIdx ];
        if( nIdx%5 == 0 )
            cout<<endl;
    }
    cout<<"<-Bottom"<<endl<<endl;
}

#endif // SEQUENCESTACK_H
