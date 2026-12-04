/**
 * @file   AdjacentMatrixGraph.h
 * @brief  邻接矩阵图
 * @note   教学示例代码，需 C++11 及以上编译
 */

//============================
//AdjacentMatrixGraph.h
//邻接矩阵图
//https://www.cnblogs.com/ECJTUACM-873284962/p/7900395.html
//https://blog.csdn.net/BastianFei/article/details/79349623
//https://www.cnblogs.com/weizhixiang/p/5815994.html
//https://zhidao.baidu.com/question/1238441103677962139.html
//============================
#ifndef ADJACENTMATRIXGRAPH_H
#define ADJACENTMATRIXGRAPH_H

#include <iostream>
#include <iomanip>
#include <string>
#include <queue>
#include <stack>
using namespace std;

class AdjacentMatrixGraph{
public:
    /**
     * @brief 构造空图（顶点数/边数为 0，邻接矩阵未分配）
     */
    AdjacentMatrixGraph();
    /**
     * @brief 析构，释放邻接矩阵与访问标记数组
     */
    ~AdjacentMatrixGraph();
    // 成员里是 vexs / edges / mVisited 三块裸数组：默认拷贝只复制指针，
    // 两个对象析构时会对同一块内存释放两次。显式禁用，需要拷贝时自己实现深拷贝。
    AdjacentMatrixGraph(const AdjacentMatrixGraph &) = delete;
    AdjacentMatrixGraph &operator=(const AdjacentMatrixGraph &) = delete;
private:
    struct MGraph{
        string *vexs;
        int **edges;
        int vexnum,arcnum;
    };
    enum Graph_TYPE{
        DG,
        UDG,
    };
    bool *mVisited;
    MGraph mMatrixGraph;
public:
    /**
     * @brief 由顶点表与边表建立无向图
     * @param szVexs 顶点名称数组，长度 nVexNum
     * @param edgeHeadTailVex 边表，每项为 {起点名, 终点名}
     * @param nVexNum 顶点数
     * @param nArcNum 边数（无向图每条边在矩阵中对称写两次）
     */
    void createUDG(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum);  //undirected graph
    /**
     * @brief 由顶点表与边表建立有向图
     * @param szVexs 顶点名称数组，长度 nVexNum
     * @param edgeHeadTailVex 边表，每项为 {弧尾名, 弧头名}
     * @param nVexNum 顶点数
     * @param nArcNum 弧数
     */
    void createDG(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum);   //directed graph
    /**
     * @brief 打印邻接矩阵与各顶点名称
     */
    void printMatrix();
    /**
     * @brief 深度优先遍历：先递归版结果，再非递归版结果（覆盖非连通分量）
     */
    void DFS();
    /**
     * @brief 广度优先遍历整个图（覆盖非连通分量）
     */
    void BFS();
private:
    void __createGraph(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum,MGraph &mGraph,Graph_TYPE eGraphType);
    int __locateVex(MGraph mGraph,string vex);
    void __print(MGraph mGraph) const;
    int __firstAdjVex(MGraph mGraph,int v);
    int __nextAdjVex(MGraph mGraph,int v,int w);
    void __dfsTraverse(MGraph mGraph);
    void __dfs(MGraph mGraph,int v);
    void __bfs(MGraph mGraph);
    void __destroy(MGraph &MGraph);

    //non-recursive deep first search
    void __dfs_non_recursive(MGraph mGraph);
};

AdjacentMatrixGraph::AdjacentMatrixGraph(){
    mMatrixGraph.vexnum = 0;
    mMatrixGraph.arcnum  = 0;

    mMatrixGraph.vexs = nullptr;
    mMatrixGraph.edges = nullptr;
    mVisited = nullptr;
}
AdjacentMatrixGraph::~AdjacentMatrixGraph(){
    __destroy(mMatrixGraph);
    if( mVisited ){
        delete[] mVisited;
        mVisited = nullptr;
    }
}

void AdjacentMatrixGraph::printMatrix(){
    cout<<setw(mMatrixGraph.vexs[0].size()+1)<<left<<" ";
    for( auto i = 0 ; i < mMatrixGraph.vexnum ; i++)
        cout<<setw(3)<<left<<mMatrixGraph.vexs[i];
    cout<<endl;
    for( auto i = 0 ; i < mMatrixGraph.vexnum ; i++){
        cout<<mMatrixGraph.vexs[i]<<" ";
        for( auto j = 0 ; j < mMatrixGraph.vexnum ; j++ )
            cout<<setw(3)<<left<<mMatrixGraph.edges[ i ][ j ];
        cout<<endl;
    }
    cout<<endl;
}

void AdjacentMatrixGraph::createUDG(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum){
    __destroy(mMatrixGraph);
    if( mVisited ){
        delete[] mVisited;
        mVisited = nullptr;
    }
    __createGraph(szVexs,edgeHeadTailVex,nVexNum,nArcNum,mMatrixGraph,UDG);
}
void AdjacentMatrixGraph::createDG(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum){
    __destroy(mMatrixGraph);
    if( mVisited ){
        delete[] mVisited;
        mVisited = nullptr;
    }
    __createGraph(szVexs,edgeHeadTailVex,nVexNum,nArcNum,mMatrixGraph,DG);
}

void AdjacentMatrixGraph::DFS(){
    cout<<"Recursive: "<<endl;
    __dfsTraverse(mMatrixGraph);
    cout<<"Non-Recursive: "<<endl;
    __dfs_non_recursive(mMatrixGraph);
    cout<<endl<<endl;
}

void AdjacentMatrixGraph::BFS(){
    __bfs(mMatrixGraph);
}

void AdjacentMatrixGraph::__createGraph(string szVexs[],string edgeHeadTailVex[][2],int nVexNum,int nArcNum,MGraph &mGraph,Graph_TYPE eGraphType){
    mGraph.vexnum = nVexNum;
    mGraph.arcnum  = nArcNum;
    mGraph.vexs = new string[ mGraph.vexnum ];
    mGraph.edges = new int*[ mGraph.vexnum ];
    for( int i = 0 ; i < mGraph.vexnum ; i++)
        mGraph.edges[ i ] = new int[ mGraph.vexnum ];

    for( int i = 0 ; i < mGraph.vexnum ; i++){
        mGraph.vexs[ i ] = szVexs[ i ];
            for( int j = 0 ; j < mGraph.vexnum ; j++)
        mGraph.edges[ i ][ j ] = 0;
    }
    for( int i = 0 ; i < mGraph.arcnum ; i++){

        int loc1 = __locateVex(mGraph,edgeHeadTailVex[i][0]);
        int loc2 = __locateVex(mGraph,edgeHeadTailVex[i][1]);
        // 任一顶点名不在 szVexs 里就跳过这条边并报出来。__locateVex 找不到时返回 -1，
        // 直接拿去当下标会越界写；返回 0 则更糟——静默把边连到 0 号顶点上。
        if( loc1 < 0 || loc2 < 0 ){
            cout<<"skip edge "<<edgeHeadTailVex[i][0]<<" -> "<<edgeHeadTailVex[i][1]
                <<" : vertex not found"<<endl;
            continue;
        }
        mGraph.edges[loc1][loc2] = 1;
        if( eGraphType == UDG )
            mGraph.edges[loc2][loc1] = 1;
    }

    mVisited = new bool[ mGraph.vexnum ];
    for( auto i = 0 ; i < mGraph.vexnum ; i++ )
        mVisited[ i ] = false;
}
int AdjacentMatrixGraph::__locateVex(MGraph mGraph,string vex){
    for( int i = 0 ; i < mGraph.vexnum ; i++ ){
        if( mGraph.vexs[ i ] == vex )
            return i;
    }
    // 未找到返回 -1。不能返回 0：0 是合法下标，调用方（__createGraph）会把
    // 「顶点名写错」的边静默连到 0 号顶点上，且全程没有任何报错。
    return -1;
}

int AdjacentMatrixGraph::__firstAdjVex(MGraph mGraph,int v){
    for( int i = 0 ; i < mGraph.vexnum ; i++){
        if( mGraph.edges[ v ][ i ] == 1 )
            return i;
    }
    return -1;
}

int AdjacentMatrixGraph::__nextAdjVex(MGraph mGraph,int v,int w){
    for( int i = w + 1 ; i < mGraph.vexnum ; i++){
        if( mGraph.edges[ v ][ i ] == 1 )
            return i;
    }
    return -1;
}

void AdjacentMatrixGraph::__dfsTraverse(MGraph mGraph){
    for( auto i = 0 ; i < mGraph.vexnum ; i++ )
        mVisited[ i ] = false;
    for( int v = 0 ; v < mGraph.vexnum ; v++){
        if( mVisited[ v ] == false )
            __dfs(mGraph,v);
    }
    cout<<endl;
}

void AdjacentMatrixGraph::__dfs(MGraph mGraph,int v){
    mVisited[ v ] = true;
    cout<<mGraph.vexs[v]<<" ";
    for( int w = __firstAdjVex(mGraph,v) ; w >= 0 ; w = __nextAdjVex(mGraph,v,w) ){
        if( mVisited[ w ] == false )
            __dfs(mGraph,w);
    }
}

void AdjacentMatrixGraph::__dfs_non_recursive(MGraph mGraph){
    if( mGraph.vexnum <= 0 )
        return;
    stack<int> vexStack;
    for( auto i = 0 ; i < mGraph.vexnum ; i++ )
        mVisited[ i ] = false;
    // 外层循环与递归版一致：非连通图要从每个未访问顶点重新起一轮，
    // 否则只输出 0 号顶点所在的连通分量，与上面那行 "Recursive:" 的结果对不上。
    for( int nStart = 0 ; nStart < mGraph.vexnum ; nStart++ ){
        if( mVisited[ nStart ] )
            continue;
        mVisited[ nStart ] = true;
        vexStack.push(nStart);
        cout<<mGraph.vexs[ nStart ]<<" ";
        while(!vexStack.empty()){
            int v = vexStack.top();
            int w = 0 ;
            for( w = 0 ; w < mGraph.vexnum ; w++){
                if( mVisited[ w ] == false && mGraph.edges[v][w] == 1 ){
                    mVisited[ w ] = true;
                    vexStack.push(w);
                    cout<<mGraph.vexs[ w ]<<" ";
                    break;
                }
            }
            if( w == mGraph.vexnum )
                vexStack.pop();
        }
    }
}
void AdjacentMatrixGraph::__bfs(MGraph mGraph){
    queue<int> vexQueue;    // BFS 队列，每次遍历重建
    for( auto i = 0 ; i < mGraph.vexnum ; i++ )
        mVisited[ i ] = false;
    for( auto v = 0 ; v < mGraph.vexnum ; v++){
        if( mVisited[ v ] == false){
            mVisited[ v ] = true;
            cout<<mGraph.vexs[ v ]<<" ";
            vexQueue.push(v);
            while( !vexQueue.empty() ){
                int u = vexQueue.front();
                vexQueue.pop();
                for( int w = __firstAdjVex(mGraph,u) ; w >= 0 ; w = __nextAdjVex(mGraph,u,w) ){
                    if( mVisited[ w ] == false){
                        mVisited[ w ] = true;
                        cout<<mGraph.vexs[ w ]<<" ";
                        vexQueue.push(w);
                    }
                }
            }
        }
    }
    cout<<endl;
}

void AdjacentMatrixGraph::__destroy(MGraph &mGraph){
    if( mGraph.vexs ){
        delete[] mGraph.vexs;    // new string[] 分配，必须 delete[]：标量 delete 只析构首元素
        mGraph.vexs = nullptr;
    }
    for( auto i = 0 ; i < mGraph.vexnum ; i++ ){
        if( mGraph.edges[ i ]){
            delete[] mGraph.edges[ i ];
            mGraph.edges[ i ] = nullptr;
        }
    }
    if( mGraph.edges ){
        delete[] mGraph.edges;
        mGraph.edges = nullptr;
    }
    mGraph.vexnum = 0 ;
    mGraph.arcnum = 0 ;
}

#endif // ADJACENTMATRIXGRAPH_H
