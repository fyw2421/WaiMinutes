//============================
//AdapterPatternClient.cpp
//============================
/**
 * @file   AdapterPatternClient.cpp
 * @brief  AdapterPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "AdapterPattern.h"

int main(){

    CPlayer *pForward = new CForwards("XXX");
    pForward->attack();

    CPlayer *pGuard = new CGuards("YYY");
    pGuard->defense();

    CPlayer *pTranslator = new CTranslator("ZZZ");
    pTranslator->attack();
    pTranslator->defense();

    delete pForward;
    delete pGuard;
    delete pTranslator;

    return 1;
}
