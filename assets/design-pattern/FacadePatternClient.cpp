//============================
//FacadePatternClient.cpp
//============================
/**
 * @file   FacadePatternClient.cpp
 * @brief  FacadePatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "FacadePattern.h"

int main(){
    CFacade *pFacade = new CFacade();
    pFacade->facadeMethod();
    return 1;
}
