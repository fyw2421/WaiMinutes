/**
 * @file   SequenceList.h
 * @brief  顺序表
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//SequenceList.h
//顺序表
//============================
#ifndef SEQUENCELIST_H
#define SEQUENCELIST_H

#include <iostream>
using namespace std;

const int nDEFAULT_SIZE= 100;

template<typename T>
class SequenceList{
public:
    /**
     * @brief 构造顺序表并分配定长数组
     * @param nMaxSize 最大容量，默认 nDEFAULT_SIZE
     */
    SequenceList(int nMaxSize = nDEFAULT_SIZE);
    /**
     * @brief 析构，释放数据数组
     */
    ~SequenceList();
    /**
     * @return 当前元素个数
     */
    int length() const;
    /**
     * @brief 按值查找
     * @param data 待查找数据
     * @return 首次匹配下标，未找到返回 -1
     */
    int find(T data) const;
    /**
     * @brief 在指定下标处插入元素，其后元素整体后移
     * @param data 待插入数据
     * @param nIndex 插入位置，范围 [0, length()]
     * @return 容量足够且位置合法返回 true
     */
    bool insert(T data,int nIndex);
    /**
     * @brief 删除首个匹配元素，其后元素整体前移
     * @param data 待删除数据
     * @return 找到并删除返回 true，未找到返回 false
     */
    bool remove(T data);
    /**
     * @return 元素个数为 0 返回 true
     */
    bool isEmpty() const;
    /**
     * @return 元素个数达到容量返回 true
     */
    bool isFull() const;
    /**
     * @brief 按下标读取元素
     * @param nIndex 下标，范围 [0, length())
     * @return 该下标处的数据；越界返回 T()
     */
    T getData(int nIndex) const;
    /**
     * @brief 依次输出全部元素
     */
    void print() const;
private:
    T *mData;
    const int mMaxSize;
    int mLength;
};

template<typename T>
SequenceList<T>::SequenceList(int nMaxSize):mData(nullptr),mMaxSize(nMaxSize),mLength(0){
    if( nMaxSize > 0 )
        mData = new T[ nMaxSize ];
}

template<typename T>
SequenceList<T>::~SequenceList(){
    if( mData != nullptr){
        delete[] mData;
        mData = nullptr;
    }
}

template<typename T>
int SequenceList<T>::length() const{
    return mLength ;
}

template<typename T>
int SequenceList<T>::find(T data) const{
    for( int nIndex = 0 ; nIndex < length() ; nIndex++ ){
        if( data == mData[ nIndex ])
            return nIndex;
    }
    return -1;
}

template<typename T>
bool SequenceList<T>::insert(T data,int nIndex){
    if( mData == nullptr || nIndex < 0 || nIndex > mLength || mLength >= mMaxSize )
        return false;
    for( int nIdx = mLength ; nIdx >= nIndex ; nIdx-- ){
        mData[ nIdx + 1 ] = mData[ nIdx ];
    }
    mData[ nIndex ] = data;
    mLength++;
    return true;
}

template<typename T>
bool SequenceList<T>::remove(T data){
    int nLen = mLength;
    for( int nIndex = 0 ; nIndex < mLength ;){
        if( mData[ nIndex ] == data ){
            for( int nIdx = nIndex ; nIdx < mLength - 1 ; nIdx++ ){
                mData[ nIdx ] = mData[ nIdx + 1 ];
            }
            mLength--;
            continue;
        }
        nIndex++;
    }
    return nLen > mLength;
}

template<typename T>
bool SequenceList<T>::isEmpty() const{
    return mLength == 0;
}

template<typename T>
bool SequenceList<T>::isFull() const{
    return mLength >= mMaxSize;
}

template<typename T>
T SequenceList<T>::getData(int nIndex) const{
    if( nIndex >= 0 && nIndex < length() )
        return mData[ nIndex ];
    return T();
}

template<typename T>
void SequenceList<T>::print() const{
    int nCnt = 0;

    cout<<"Sequence List:"<<endl;
    for( int nIndex = 0 ; nIndex < length(); nIndex++ ){
        cout<<mData[nIndex] ;
        nCnt++;
        if( nCnt% 5 == 0 )
            cout<<endl;
        else
            cout<<" ";
    }
    cout<<endl;
}

#endif // SEQLIST_H
