//============================
//MementoPatternClient.cpp
//============================
/**
 * @file   MementoPatternClient.cpp
 * @brief  MementoPatternClient.cpp
 * @note   教学示例代码，需 C++11 及以上编译
 */

#include "MementoPattern.h"

int main(){
    cout<<"original status: "<<endl;
    CGameRole *pJetLi = new CGameRole();
    pJetLi->display();

    //save status
    CRoleStateCaretaker *pRoleStateCaretaker = new CRoleStateCaretaker();
    CRoleStateMemento roleStateMemento = pJetLi->saveState();
    pRoleStateCaretaker->setRoleMemento( &roleStateMemento ) ;

    cout<<endl;
    cout<<"Fighting status"<<endl;
    pJetLi->fight();
    pJetLi->display();

    cout<<endl;
    cout<<"resume status"<<endl;
    pJetLi->resumeState( pRoleStateCaretaker->getRoleMemento() );
    pJetLi->display();

    delete pRoleStateCaretaker;
    delete pJetLi;
    return 1;
}
