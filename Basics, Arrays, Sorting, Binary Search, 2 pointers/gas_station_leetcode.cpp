#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/gas-station/?envType=study-plan-v2&envId=top-interview-150
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = gas.size(), store = 0;
        if(n==1 and (gas[0] >= cost[0])) return 0;
        if(n==1) return -1;
        vector<int> visited(n, false);
        vector<int> ref(n, false);
        for(int i=0; i<n; i++){
            if(store < 0){
                visited = ref;
                store = 0;
            }
            store = store + (gas[i] - cost[i]);
            visited[i] = true;
        }
        for(int i=0; i<n; i++){
            if(store < 0){
                visited = ref;
                store = 0;
            }
            if(visited[i] == true) return i;
            store = store + (gas[i] - cost[i]);
            visited[i] = true;
        }
        return -1;
    }
}; //code written by me and accepted with 42% better TC and 5% better SC

// Here two cases are possible
// if our total_gas is less than our total cost in that case we can't complete our journey ,so return -1
// Now we have a unique solution that means single starting_point exists
// To find that point we will keep track of my current_gas+=gas[i]-cost[i]
// lets suppose at any index our current gas became negative so we can clearly say that till that index,
// all the gas station between ith and starting point are bad, starting point as well.
// So, this means we can start trying at next gas_station on the i+1 station
// Complexity
// Time complexity:O(N)
// Space complexity:O(1)
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n=gas.size();
        int total_gas=0,total_cost=0;
        int curr_gas=0, starting_point=0;
        for(int i=0;i<n;i++)
        {
            //these two variable are to check if no case is possible
            total_gas+=gas[i];
            total_cost+=cost[i];
            //for checking the total present gas at index i
            curr_gas+=gas[i]-cost[i];
            if(curr_gas<0)
            {
               //there is a breakdown....so we will start from next point or index
                starting_point=i+1;
                //reset our fuel 
                curr_gas=0;
            }
        }
        return (total_gas<total_cost)?-1:starting_point;     
    }
}; //one of the solutions (98% better)

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = gas.size();
        int tot =0, mid =0,in=0;
        for(int i =0 ;i < n ; i++){
            tot += gas[i]-cost[i];
            mid += gas[i]-cost[i];
            if(mid<0){
                mid = 0;
                in = i+1;
            }
        } 
        if(tot<0) return -1;
        else return in;
    }
};

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n=gas.size();
        int sum=0;
        for(int i=0;i<n;i++){
            gas[i]-=cost[i];
            sum+=gas[i];
        }
        if(sum<0) return -1;
        int g=0,ans=0;
        for(int i=0;i<n;i++){
            g+=gas[i];
            if(g<0){
                g=0;
                ans=i+1;
            }
        }
        return ans;
    }
};
int main(){
    return 0;
}