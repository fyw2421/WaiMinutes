/**
 * @file   SequenceQueue.h
 * @brief  顺序队列
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//SequenceQueue.h
//顺序队列
//============================
#ifndef SEQUENCEQUEUE_H
#define SEQUENCEQUEUE_H

#include <iostream>
using namespace std;

template <typename T>
class SequenceQueue{
public:
    /**
     * @brief 构造循环顺序队列并分配定长数组
     * @param nMaxSize 最大容量（实际可存 nMaxSize-1 个，留一空位判满），默认 10
     */
    SequenceQueue(int nMaxSize = 10);
    /**
     * @brief 析构，释放数据数组
     */
    ~SequenceQueue();
    /**
     * @brief 入队
     * @param data 入队数据
     * @return 队列未满并入队成功返回 true
     */
    bool enter(T data);
    /**
     * @brief 出队
     * @return 队头数据；空队列时打印提示并返回 T()
     */
    T leave();
    /**
     * @return 队头等于队尾下一位置时返回 true（留一空位口径）
     */
    bool isFull();
    /**
     * @return 队头等于队尾时返回 true
     */
    bool isEmpty();
    /**
     * @brief 将队头队尾归位，逻辑清空（不擦除底层数据）
     */
    void clear();
    /**
     * @brief 从队头到队尾输出全部数据（每行最多 5 个）
     */
    void print();
private:
    T *mData;
    const int mMaxSize;
    int mFront;
    int mRear;
};

template <typename T>
SequenceQueue<T>::SequenceQueue(int nMaxSize):mMaxSize(nMaxSize),mFront(0),mRear(0){
    mData = new T[nMaxSize];
}

template <typename T>
SequenceQueue<T>::~SequenceQueue(){
    delete[] mData;
    mData = nullptr;

    mFront = 0;
    mRear = 0;
}

template <typename T>
bool SequenceQueue<T>::enter(T data){
    if( isFull()){
        cout<<"Queue is Full"<<endl;
        return false;
    }
    mData[ mRear ] = data;
    mRear = (mRear+1)%mMaxSize;
    return true;
}

template <typename T>
T SequenceQueue<T>::leave(){
    if( isEmpty()){
        cout<<"Queue is empty"<<endl;
        return -1;
    }
    T tmpData = mData[ mFront ];
    mFront = (mFront+1)%mMaxSize;
    return tmpData;
}

template <typename T>
bool SequenceQueue<T>::isFull(){
    return mFront == (mRear + 1)%mMaxSize;
}

template <typename T>
bool SequenceQueue<T>::isEmpty(){
    return mFront == mRear;
}

template <typename T>
void SequenceQueue<T>::clear(){
    mFront = mRear;
}

template <typename T>
void SequenceQueue<T>::print(){
    cout<<"SequenceQueue :"<<endl;
    cout<<"Front";
    int nCnt = 0;
    for( int nIdx = mFront ; nIdx != mRear ; nIdx = (nIdx + 1)%mMaxSize ){
        cout<<"->"<<mData[ nIdx ];
        nCnt++;
        if( nCnt%5 ==0)
            cout<<endl;
    }
    cout<<"->Rear"<<endl<<endl;
}

#endif // SEQUENCEQUEUE_H
