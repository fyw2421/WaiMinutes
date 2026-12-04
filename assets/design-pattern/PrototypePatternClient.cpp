//============================
//PrototypePatternClient.cpp
//============================
/**
 * @file   PrototypePatternClient.cpp
 * @brief  PrototypePatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */

#include "PrototypePattern.h"

int main(){
    CPrototype *pPrototype = new CConcretePrototype1("Wai");
    CConcretePrototype2 *pConcretePrototype2 = (CConcretePrototype2*)pPrototype->clone();
    pPrototype->show();
    pConcretePrototype2->show();
    delete pPrototype;
    delete pConcretePrototype2;
    return 1;
}
