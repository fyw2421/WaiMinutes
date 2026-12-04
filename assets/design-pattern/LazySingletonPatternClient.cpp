//============================
//LazySingletonPatternClient.cpp
//============================
/**
 * @file   LazySingletonPatternClient.cpp
 * @brief  LazySingletonPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "LazySingletonPattern.h"


int main(){

    //mutex lock lazy singleton
    CLazySingleton::getInstance().eat();
    MUTEX_LAZY_SINGLETON.eat();

    //c++11 lazy singleton
    CMeyersSingleton::getInstance().drink();
    C11_LAZY_SINGLETON.drink();
    return 1;
}
