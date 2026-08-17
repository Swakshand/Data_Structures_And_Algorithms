#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
template <typename T>
class graph{
    public:
    unordered_map<T, list<T>> adj;

    void addEdge(T u, T v, bool direction){
        //direction=0 -> undirected graph
        //direction=1 -> directed graph
        //In any case, we have to create an edge from u to v:
        adj[u].push_back(v);
        if(direction==0) adj[v].push_back(u);
    }

    void printAdjList(){
        for(auto i : adj){
            cout<<i.first<<"->";
            for(auto j : i.second){
                cout<<j<<", ";
            }
            cout<<endl;
        }
    }
};

//Questions:
//https://www.codingninjas.com/studio/problems/create-a-graph-and-print-it_1214551?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
vector<vector<int>> printAdjacency(int n, int m, vector<vector<int>>& edges){
    vector<vector<int>> ans(n);
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        ans[u].push_back(v);
        ans[v].push_back(u);
    }
    vector<vector<int>> adj(n);
    for(int i=0; i<n; i++){
        adj[i].push_back(i);
        for(int j=0; j < ans[i].size(); j++){
            adj[i].push_back(ans[i][j]);
        }
    }
    return adj;
} //accepted
int main(){
    //Graph is a DS which is a combination of nodes and edges. Node is an entity in which we can store data. Edge is just a connection b/w 2 nodes
    //There are mainly 2 types of Graphs: directed and undirected. In undirected graph, we can go from node1 to node2 and vice-versa.
    //But in directed graph, we can move only in the direction of arrow(ie, edges exist only in 1 direction).
    //Degree of a Node(in case of undirected graph): No. of edges connected to a node
    //Indegree of a Node(in case of directed graph): No. of edges coming in to a node
    //Outdegree of a Node(in case of directed graph): No. of edges going out from a node
    //Weighted graph: There are some weights(ie, some numbers) on edges.
    //In cases of directed & undirected graph when nothing is given, it is safe to assume that on every edge, the weight is 1
    //Path: is is a seq. of nodes while traversing the graph, in which each node comes exactly once.
    //Cyclic graph: if we reach a node which we have started with/travelled before, then it is a cyclic graph. Else the garph is acyclic
    //Similarly, weighted cyclic directed graph and weighted acyclic directed graph.
    //Learn Implementation of graphs(Adjescency matrix & adjecency list) from the video @11 mins.
    int n;
    cout<<"enter the no. of nodes: "<<endl;
    cin>>n;
    int m;
    cout<<"enter the no. of edges: "<<endl;
    cin>>m;

    graph<int> g;
    for(int i=0; i<m; i++){
        int u,v;
        cin>>u>>v;
        //creating an undirected graph
        g.addEdge(u,v,0);
    }
    g.printAdjList(); //printing the graph
    return 0;
}