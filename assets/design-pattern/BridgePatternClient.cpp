//============================
//BridgePatternClient.cpp
//============================
/**
 * @file   BridgePatternClient.cpp
 * @brief  BridgePatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */


#include "BridgePattern.h"

int main(){
    cout<<"Handset Brand M :"<<endl;

    CHandsetBrand *pHandsetBrand = new CHandsetBrandM();
    pHandsetBrand->setHandsetSoft(new CHandsetGame());
    pHandsetBrand->run();

    pHandsetBrand->setHandsetSoft(new CHandsetAddressList());
    pHandsetBrand->run();

    delete pHandsetBrand;

    cout<<endl;
    cout<<"Handset Brand N :"<<endl;

    pHandsetBrand = new CHandsetBrandN();
    pHandsetBrand->setHandsetSoft(new CHandsetGame());
    pHandsetBrand->run();

    pHandsetBrand->setHandsetSoft(new CHandsetAddressList());
    pHandsetBrand->run();

    delete pHandsetBrand;
    return 1;
}
