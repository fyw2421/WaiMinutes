//============================
//ProxyPatternClient.cpp
//============================
/**
 * @file   ProxyPatternClient.cpp
 * @brief  ProxyPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "ProxyPattern.h"

int main(){
    CProxy *pProxy = new CProxy();
    pProxy->request();
    delete pProxy;
    pProxy = nullptr;
    return 1;
}
