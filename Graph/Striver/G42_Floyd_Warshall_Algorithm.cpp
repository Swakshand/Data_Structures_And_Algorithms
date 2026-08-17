#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//It is Multi-source shortest path algo, & helps to detect negative cycles also.
//It is applicable only in Directed Graphs. In case of an undirected graph, convert it into a directed graph.
class Solution{
    public:
	void shortest_distance(vector<vector<int>>& matrix){
	    int n = matrix.size();
	    for(int i=0; i<n; i++){
	        for(int j=0; j<n; j++){
	            if(matrix[i][j] == -1) matrix[i][j] = 1e8;
	        }
	    }
	    for(int via=0; via<n; via++){
	        for(int i=0; i<n; i++){
    	        for(int j=0; j<n; j++){
    	            matrix[i][j] = min(matrix[i][j], matrix[i][via] + matrix[via][j]);
    	        }
    	    }
	    }
        // for(int i=0; i<n; i++){ //to detect negative cycles
        //     if(matrix[i][i] < 0) //do something something.
        // }
	    for(int i=0; i<n; i++){
	        for(int j=0; j<n; j++){
	            if(matrix[i][j] == 1e8) matrix[i][j] = -1;
	        }
	    }
	}
}; //if -ve cycles are not present in the graph, then Dijkstra's algo is much better for finding shortest distance. Just apply dijkstra
//to all nodes, 7 its TC will be VElogV, better than V^3 for Floyd Warshall algo.

int main(){
    return 0;
}