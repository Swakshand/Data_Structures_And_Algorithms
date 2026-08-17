#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/minimum-coins_2180776?leftPanelTab=0
int solvebyrec(deque<int> DAYS, vector<int> cost){
    if(DAYS.empty()) return 0;
    int first=DAYS[0];
    deque<int> temp1=DAYS;
    deque<int> temp2=DAYS;
    deque<int> temp3=DAYS;
    while((temp1[0]<=first) && (!temp1.empty())){
        temp1.pop_front();
    }
    int cost1=solvebyrec(temp1, cost) + cost[0];
    while((temp2[0]<=(first+6)) && (!temp2.empty())){
        temp2.pop_front();
    }
    int cost2=solvebyrec(temp2, cost) + cost[1];
    while((temp3[0]<=(first+29)) && (!temp3.empty())){
        temp3.pop_front();
    }
    int cost3=solvebyrec(temp3, cost) + cost[2];
    int ans=min(cost1, min(cost2, cost3));
    return ans;
} //TC: O(3^N)
int solvebymem(deque<int> DAYS, vector<int> cost, map<deque<int>, int> &dp){
    if(DAYS.empty()) return 0;
    if(dp[DAYS] > 0) return dp[DAYS];
    int first=DAYS[0];
    deque<int> temp1=DAYS;
    deque<int> temp2=DAYS;
    deque<int> temp3=DAYS;
    while((temp1[0]<=first) && (!temp1.empty())){
        temp1.pop_front();
    }
    int cost1=solvebymem(temp1, cost, dp) + cost[0];
    while((temp2[0]<=(first+6)) && (!temp2.empty())){
        temp2.pop_front();
    }
    int cost2=solvebymem(temp2, cost, dp) + cost[1];
    while((temp3[0]<=(first+29)) && (!temp3.empty())){
        temp3.pop_front();
    }
    int cost3=solvebymem(temp3, cost, dp) + cost[2];
    int ans=min(cost1, min(cost2, cost3));
    dp[DAYS]=ans;
    return dp[DAYS];
}
int minimumCoins(int n, vector<int> days, vector<int> cost){
    deque<int> DAYS;
    for(int i=0; i<n; i++) DAYS.push_back(days[i]);
    //int ans=solvebyrec(DAYS, cost);

    map<deque<int>, int> dp;
    int ans=solvebymem(DAYS, cost, dp);
    return ans;
}

//solutions explained in video(best approach):
int solvebyrec(int n, vector<int> days, vector<int> cost, int index){
    if(index >= n) return 0;
    int cost1=solvebyrec(n, days, cost, index+1)+cost[0];
    int current=days[index];
    int wanted=current+7;
    int i=index;
    while(days[i]<wanted){
        i++;
    }
    int cost2=solvebyrec(n, days, cost, i)+cost[1];
    wanted=current+30;
    i=index;
    while(days[i]<wanted){
        i++;
    }
    int cost3=solvebyrec(n, days, cost, i)+cost[2];
    return min(cost1, min(cost2, cost3));
} //TC: O(3^N) ie, exponential. SC: O(N)
int solvebymem(int n, vector<int> days, vector<int> cost, int index, vector<int> &dp){
    if(index >= n) return 0;
    if(dp[index]!=-1) return dp[index];
    int cost1=solvebymem(n, days, cost, index+1, dp)+cost[0];
    int current=days[index];
    int wanted=current+7;
    int i=index;
    while(days[i]<wanted){
        i++;
    }
    int cost2=solvebymem(n, days, cost, i, dp)+cost[1];
    wanted=current+30;
    i=index;
    while(days[i]<wanted){
        i++;
    }
    int cost3=solvebymem(n, days, cost, i, dp)+cost[2];
    dp[index]=min(cost1, min(cost2, cost3));
    return dp[index];
} //TC: O(N), but the max size of days array can be 365. So, this function is O(1) TC. SC: O(N)
int solvebytab(int n, vector<int> days, vector<int> cost){
    vector<int> dp(n+1, INT_MAX);
    dp[n]=0;
    for(int i=n-1; i>=0; i--){
        int cost1=dp[i+1]+cost[0];
        int current=days[i];
        int wanted=current+7;
        int j=i;
        while(days[j]<wanted){
            j++;
        }
        int cost2=dp[j]+cost[1];
        wanted=current+30;
        j=i;
        while(days[j]<wanted){
            j++;
        }
        int cost3=dp[j]+cost[2];
        dp[i]=min(cost1, min(cost2, cost3));
    }
    return dp[0];
} //same as above
int minimumCoins(int n, vector<int> days, vector<int> cost){
    //int ans=solvebyrec(n, days, cost, 0);

    //vector<int> dp(n+1, -1);
    //int ans=solvebymem(n, days, cost, 0, dp);

    int ans=solvebytab(n, days, cost);
    return ans;
}
//space optimization is possible here, it is as follows:
int minimumCoins(int n, vector<int> days, vector<int> cost){
    /*
    //int ans=solvebyrec(n, days, cost, 0);

    //vector<int> dp(n+1, -1);
    //int ans=solvebymem(n, days, cost, 0, dp);

    int ans=solvebytab(n, days, cost);
    */
    int ans=0;
    queue<pair<int, int>> month;
    queue<pair<int, int>> week;
    for(int day : days){
        //step 1: remove expired days
        while(!month.empty() && month.front().first+30 <= day){
            month.pop();
        }
        while(!week.empty() && week.front().first+7 <= day){
            week.pop();
        }
        //step 2: add cost for current day
        week.push(make_pair(day, ans+cost[1]));
        month.push(make_pair(day, ans+cost[2]));
        //step 3: update the answer:
        ans=min(ans+cost[0], min(week.front().second, month.front().second));
    }
    return ans;
} //gaand phad solution


int solverec(int n, vector<int> days, vector<int> cost, int index){
    if(index >= n) return 0;
    int ans1 = cost[0] + solverec(n, days, cost, index+1);
    int fut_index = n;
    for(int i=index+1; i<n; i++){
        if(days[i] >= days[index] + 7){
            fut_index = i;
            break;
        }
    }
    int ans2 = cost[1] + solverec(n, days, cost, fut_index);
    fut_index = n;
    for(int i=index+1; i<n; i++){
        if(days[i] >= days[index] + 30){
            fut_index = i;
            break;
        }
    }
    int ans3 = cost[2] + solverec(n, days, cost, fut_index);
    int ans = min(ans1, min(ans2, ans3));
    return ans;
}
int solvemem(int n, vector<int> days, vector<int> cost, int index, vector<int>& dp){
    if(index >= n) return 0;
    if(dp[index] != -1) return dp[index];
    int ans1 = cost[0] + solvemem(n, days, cost, index+1, dp);
    int fut_index = n;
    for(int i=index+1; i<n; i++){
        if(days[i] >= days[index] + 7){
            fut_index = i;
            break;
        }
    }
    int ans2 = cost[1] + solvemem(n, days, cost, fut_index, dp);
    fut_index = n;
    for(int i=index+1; i<n; i++){
        if(days[i] >= days[index] + 30){
            fut_index = i;
            break;
        }
    }
    int ans3 = cost[2] + solvemem(n, days, cost, fut_index, dp);
    dp[index] = min(ans1, min(ans2, ans3));
    return dp[index];
}
int minimumCoins(int n, vector<int> days, vector<int> cost){
    // return solverec(n, days, cost, 0);
    vector<int> dp(n, -1);
    return solvemem(n, days, cost, 0, dp);
} //similar approach written by me

int main(){
    return 0;
}