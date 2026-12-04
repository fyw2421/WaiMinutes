//============================
//CommandPattern.h
//============================
/**
 * @file   CommandPattern.h
 * @brief  CommandPattern.h
 * @note   教学示例代码，需 C++11 及以上编译
 */

#ifndef COMMANDPATTERN_H
#define COMMANDPATTERN_H

#include <iostream>
#include <vector>
#include <typeinfo>
#include <ctime>
using namespace std;

//Receiver:烤羊肉串者
class CBarbecuer{
public:
    void bakeMutton(){ cout<<"Barbecuer bake mutton"<<endl; }
    void bakeChickenWing(){ cout<<"Barbecuer bake chicken wing"<<endl; }
};

//Command:抽象命令
class CCommand{
public:
    CCommand(CBarbecuer *pBarbecuer):mpBarbecuer(pBarbecuer){}
    virtual void execute() = 0 ;
protected:
    CBarbecuer *mpBarbecuer;
};

//ConcreteCommand: 具体命令:烤羊肉串
class CBakeMuttonCmd : public CCommand{
public:
    CBakeMuttonCmd(CBarbecuer *pBarbecuer):CCommand(pBarbecuer){}
    virtual void execute(){ mpBarbecuer->bakeMutton(); }
};

//ConcreteCommand: 具体命令:烤鸡翅膀
class CBakeChickerWingCmd : public CCommand{
public:
    CBakeChickerWingCmd(CBarbecuer *pBarbecuer):CCommand(pBarbecuer){}
    virtual void execute(){ mpBarbecuer->bakeChickenWing(); }
};

//Invoker:服务员
class CWaiter{
public:
    CWaiter(){
        mpCommandVector = new vector<CCommand *>();
    }
    ~CWaiter(){
        if( mpCommandVector != nullptr){
            delete mpCommandVector;
            mpCommandVector = nullptr;
        }
    }

    //设置菜单
    void order(CCommand *pCommand){
        if( typeid(*pCommand) == typeid(CBakeChickerWingCmd) )
            cout<<"Log: Waiter :Chicken Wings are gone ,please order something else"<<endl;
        else if( typeid(*pCommand) == typeid(CBakeMuttonCmd) ){
            mpCommandVector->push_back(pCommand);
            time_t now = time(0);
            cout<<"Log: Waiter : add order: bake mutton . Time : "<<asctime(gmtime(&now));
        }
        else
            cout<<"Log: No Service"<<endl;
    }

    void notify(){
        for( auto it = mpCommandVector->begin(); it != mpCommandVector->end(); it++)
            (*it)->execute();
    }
private:
    vector<CCommand *> *mpCommandVector;
};
#endif // COMMANDPATTERN_H
