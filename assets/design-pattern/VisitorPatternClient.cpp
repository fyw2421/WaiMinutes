//============================
//VisitorPatternClient.cpp
//============================
/**
 * @file   VisitorPatternClient.cpp
 * @brief  VisitorPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "VisitorPattern.h"

int main(){
    CObjectStructure *pObjectStructure = new CObjectStructure();
    pObjectStructure->attach(new CMan());
    pObjectStructure->attach(new CWomen());

    CSuccess *pSuccess = new CSuccess();
    pObjectStructure->display(pSuccess);
    delete pSuccess;

    CFailure *pFaiure = new CFailure();
    pObjectStructure->display(pFaiure);
    delete pFaiure;

    CAmativeness *pAmativeness = new CAmativeness();
    pObjectStructure->display(pAmativeness);
    delete pAmativeness;

    delete pObjectStructure;
    return 1;
}
