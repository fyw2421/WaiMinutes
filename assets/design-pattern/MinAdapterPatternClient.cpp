//============================
//MinAdapterPatternClient.cpp
//============================
/**
 * @file   MinAdapterPatternClient.cpp
 * @brief  MinAdapterPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "MinAdapterPattern.h"

int main(){
    CAdapter *pAdapter = new CAdapter();
    pAdapter->request();
    delete pAdapter;
    return 1;
}
