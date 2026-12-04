//============================
//StrategyPattern.h
//============================
/**
 * @file   StrategyPattern.h
 * @brief  StrategyPattern.h
 * @note   教学示例代码，需 C++11 及以上编译
 */

#ifndef STRATEGYPATTERN_H
#define STRATEGYPATTERN_H

#include <iostream>
using namespace std;

//策略基类
class COperation{
public:
    virtual ~COperation(){}
    virtual int getResult(){
        auto result = 0 ;
        return result;
    }
protected:
    int mFirstOperand = 0;
    int mSecondOperand = 0;
};

//策略具体类:加法
class CAddOperation : public COperation{
public:
    CAddOperation(int nFirstOperand,int nSecondOperand){
        mFirstOperand = nFirstOperand;
        mSecondOperand = nSecondOperand;
    }
    virtual ~CAddOperation(){}
    virtual int getResult(){
        return (mFirstOperand + mSecondOperand);
    }
};

//策略具体类:减法
class CSubOperation : public COperation{
public:
    CSubOperation(int nFirstOperand,int nSecondOperand){
        mFirstOperand = nFirstOperand;
        mSecondOperand = nSecondOperand;
    }
    virtual ~CSubOperation(){}
    virtual int getResult(){
        return (mFirstOperand - mSecondOperand);
    }
};

class CContext{
public:
    CContext(COperation *pOperation):mpOperation(pOperation){}
    CContext(const CContext&) = delete;
    CContext& operator=(const CContext&) = delete;
    int getResult(){ return mpOperation->getResult();}
private:
    COperation *mpOperation;
};

//策略模式与简单工厂模式相结合
class CCombineContext{
public:
    CCombineContext(int nFirstOperand,char cOperator,int nSecondOperand){
        mpOperation = nullptr;
        switch(cOperator){
        case '+':
            mpOperation= new CAddOperation(nFirstOperand,nSecondOperand);
            break;
        case '-':
            mpOperation = new CSubOperation(nFirstOperand,nSecondOperand);
            break;
        default:
            // invalid operator: keep mpOperation null, getResult() guards it
            break;
        }
    }
    CCombineContext(const CCombineContext&) = delete;
    CCombineContext& operator=(const CCombineContext&) = delete;
    ~CCombineContext(){
        if( mpOperation != nullptr){
            delete mpOperation;
            mpOperation = nullptr;
        }
    }
    int getResult(){
        // invalid operator leaves mpOperation null; dereferencing it would crash
        if( mpOperation == nullptr ){
            cout<<"unsupported operator"<<endl;
            return 0;
        }
        return mpOperation->getResult();
    }
private:
    COperation *mpOperation;
};
#endif // STRATEGYPATTERN_H
