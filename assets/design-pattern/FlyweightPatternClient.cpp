//============================
//FlyweightPatternClient.cpp
//============================
/**
 * @file   FlyweightPatternClient.cpp
 * @brief  FlyweightPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */

#include "FlyweightPattern.h"

int main(){
    CWebsiteFactory *pWebsiteFactory = new CWebsiteFactory();

    CWebsite *pShowWebsite = pWebsiteFactory->getWebsiteCategory("Product Show");
    pShowWebsite->use(CUser("Cai"));

    pShowWebsite = pWebsiteFactory->getWebsiteCategory("Product Show");
    pShowWebsite->use(CUser("BigBird"));

    delete pShowWebsite;

    CWebsite *pUnshareWebsite = new UnShareWebsite("Test");
    pUnshareWebsite->use(CUser("QA"));
    delete pUnshareWebsite;

    return 1;
}
