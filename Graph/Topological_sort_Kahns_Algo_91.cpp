#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/topological-sort_982938?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
//In Kahn's algo, we use BFS to find Topological sort of a DAG.
//Step: 1-> Create an Indegree array of all nodes of graph.
//Step: 2->Push all nodes whose indegree is 0, into a queue.
//Step: 3->apply almost same BFS logic as earlier.
//Step: 4->Jo jo node remove kiye hain, uske children ka indegree would be reduced by 1
//Repeat the above steps until the program terminates.
vector<int> topologicalSort(vector<vector<int>> &edges, int v, int e){
    unordered_map<int, vector<int>> adj; //create adj list
    for(int i=0; i<e; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
    }
    //find all indegrees:
    vector<int> indegree(v);
    for(auto i:adj){
        for(auto j : i.second) indegree[j]++;
    }
    //0 indegree walon ko push krdo
    queue<int> q;
    for(int i=0; i<v; i++){
        if(indegree[i]==0) q.push(i);
    }
    //do BFS:
    vector<int> ans;
    while(!q.empty()){
        int front=q.front();
        q.pop();
        ans.push_back(front); //store the ans
        //neighbour ka indegree update kar do:
        for(auto neighbour : adj[front]){
            indegree[neighbour]--;
            if(indegree[neighbour]==0) q.push(neighbour);
        }
    }
    return ans;
} //TC: O(N+E) ans SC: O(N+E)

int main(){
    return 0;
}