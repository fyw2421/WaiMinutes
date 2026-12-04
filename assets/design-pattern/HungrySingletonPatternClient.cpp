//============================
//HungrySingletonPatternClient.cpp
//============================
/**
 * @file   HungrySingletonPatternClient.cpp
 * @brief  HungrySingletonPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */

#include "HungrySingletonPattern.h"

CHungrySingleton CHungrySingleton::hungrySingleton;

int main(){
    CHungrySingleton::hungrySingleton.eat();
    HUNGRY_SINGLETON.eat();
    return 1;
}
