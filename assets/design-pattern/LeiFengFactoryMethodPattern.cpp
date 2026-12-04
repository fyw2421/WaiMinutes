//============================
//Factory Method Pattern-LeiFeng Factory Client
//============================
/**
 * @file   LeiFengFactoryMethodPattern.cpp
 * @brief  Factory Method Pattern-LeiFeng Factory Client
 * @note   教学示例代码，需 C++11 及以上编译
 */

#include "LeiFengFactoryMethodPattern.h"

int main(){

    CAbstractFactory *pAbstractFactory = new CVolunteerFactory();
    CLeiFeng *pLeiFeng = nullptr;
    if( pAbstractFactory != nullptr)
       pLeiFeng = pAbstractFactory->create();

    pLeiFeng->sweep();
    pLeiFeng->wash();
    pLeiFeng->buyRice();


    if( pLeiFeng != nullptr){
        delete pLeiFeng;
        pLeiFeng = nullptr;
    }
    if( pAbstractFactory != nullptr){
        delete pAbstractFactory;
        pAbstractFactory = nullptr;
    }

    return 1;
}
