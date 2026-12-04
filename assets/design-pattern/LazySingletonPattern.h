//============================
//LazySingletonPattern.h
//============================
/**
 * @file   LazySingletonPattern.h
 * @brief  LazySingletonPattern.h
 * @note   教学示例代码，需 C++11 及以上编译
 */

#ifndef SINGLETONPATTERN_H
#define SINGLETONPATTERN_H

#include<iostream>
using namespace std;

//Lazy Singleton Pattern-C++11 local static is thread-safe
class CLazySingleton{
public:
    static CLazySingleton& getInstance(){
        static CLazySingleton lazySingleton; //C++11标准下local static对象初始化在多线程条件下安全
        return lazySingleton;
    }
    void eat(){ cout<<"I am mutex lock lazy and want to eat"<<endl; }
private:
private:
    CLazySingleton(){}
    CLazySingleton( const CLazySingleton&){}
    CLazySingleton &operator=(const CLazySingleton&){ return *this; }
    ~CLazySingleton(){}
};
#define MUTEX_LAZY_SINGLETON CLazySingleton::getInstance()

//Lazy Singleton Pattern-thread safe in C++11
class CMeyersSingleton{
public:
    static CMeyersSingleton& getInstance(){
        static CMeyersSingleton meyersSingleton;
        return meyersSingleton;
    }
    void drink(){ cout<<"I am meyers In c++11 lazy and want to drink "<<endl; }
private:
    CMeyersSingleton(){}
    ~CMeyersSingleton(){}
    CMeyersSingleton(const CMeyersSingleton&){}
    CMeyersSingleton &operator=(const CMeyersSingleton&){ return *this; }
};
#define C11_LAZY_SINGLETON CMeyersSingleton::getInstance()

#endif // SINGLETONPATTERN_H
