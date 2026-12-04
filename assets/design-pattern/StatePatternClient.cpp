//============================
//StatePatternClient.cpp
//============================
/**
 * @file   StatePatternClient.cpp
 * @brief  StatePatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "StatePattern.h"

int main(){
    CWork *pWork = new CWork();
    pWork->setTime(10);
    pWork->writeProgram();

    pWork->setTime(22);
    pWork->writeProgram();
    return 1;
}
