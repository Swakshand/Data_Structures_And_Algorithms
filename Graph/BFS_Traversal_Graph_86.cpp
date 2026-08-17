#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/bfs-in-graph_973002?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
vector<int> bfsTraversal(int n, vector<vector<int>> &adj){
    vector<int> ans;
    unordered_map<int, bool> m;
    deque<int> d; //we can also use queue<int> in place of deque. Same thing.
    //This for loop is v. imp in case of disconnected graph.
    for(int i=0; i<n; i++){ //in the given question, there was no need to use this for loop, as it asked to print all nodes directly/indirectly connected to 0
        if(m[i]==false){
            d.push_back(i);
            m[i]=true;
            while(!d.empty()){
                int frontnode=d.front();
                ans.push_back(frontnode);
                d.pop_front();
                for(int j=0; j<adj[frontnode].size(); j++){
                    int neighbour=adj[frontnode][j];
                    if(m[neighbour]==false){
                        d.push_back(neighbour);
                        m[neighbour]=true;
                    }
                }
            }
        }
    }
    return ans;
} //code written by me and accepted. TC and SC both: O(N+E), where N: no. of nodes, E: no. of edges
int main(){
    //BFS: Breadth First Search
    return 0;
}