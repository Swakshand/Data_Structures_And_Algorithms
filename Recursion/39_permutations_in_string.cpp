#include<bits/stdc++.h>
using namespace std;
//***************************interesting***************************

//Leetcode Q)46: https://leetcode.com/problems/permutations/description/
void permutations(vector<int> nums, vector<vector<int>> &ans, int s, int e){ //NI
    if(s>=e){
        ans.push_back({nums[e]});
        return;
    }
    permutations(nums, ans, s+1, e);
    vector<vector<int>> copy;
    for(int i=0; i<ans.size(); i++){
        copy.push_back(ans[i]);
    }
    // copy=ans;
    ans.clear();
    for(int i=0; i<copy.size(); i++){
        int size=copy[i].size();
        vector<int>::iterator it;
        it=copy[i].begin();
        for(int j=0; j<=size; j++){
            copy[i].insert(it + j, 1, nums[s]);
            ans.push_back(copy[i]);
            copy[i].erase(it + j);
        }
    }
} //this code seems logically absolutely correct, but it doesn't work. It gives no output

bool ispresent(int num, vector<int> v2){
    bool check=1;
    for(int i=0; i<v2.size(); i++){
        if(v2[i] == num){
            check=0;
            break;
        }
    }
    return check;
}
void backtrace(vector<int> nums, vector<vector<int>> &ans, vector<int> curr){
    if(curr.size() == nums.size()){
        ans.push_back(curr);
        return;
    }
    for(int i=0; i<nums.size(); i++){
        if(ispresent(nums[i], curr)){
            curr.push_back(nums[i]);
            backtrace(nums, ans, curr);
            curr.pop_back();
        }
    }
} //this code, written by me, works perfectly alright, but is too slow

void backtrace(vector<int> nums, vector<vector<int>> &ans, int index){
    if(index>=nums.size()-1){
        ans.push_back(nums);
    return;
    }
    for(int i=index; i<nums.size(); i++){
        swap(nums[index], nums[i]);
        backtrace(nums, ans, index+1);
        swap(nums[index], nums[i]);
    }
} //100% faster solution, nice logic

//Q) https://www.codingninjas.com/codestudio/problems/permutations-of-a-string_985254?leftPanelTab=1
bool ispresent(char ch, string v2){
    bool check=1;
    for(int i=0; i<v2.length(); i++){
        if(v2[i] == ch){
            check=0;
            break;
        }
    }
    return check;
}
void backtrace(string s, vector<string> &ans, string output){
    if(output.length() == s.length()){
        ans.push_back(output);
        return;
    }
    for(int i=0; i<s.length(); i++){
        if(ispresent(s[i], output)){
            output.push_back(s[i]);
            backtrace(s, ans, output);
            output.pop_back();
        }
    }
}
vector<string> generatePermutations(string &str){
    vector<string> ans;
    if(str.length() == 1){
        ans.push_back(str);
        return ans;
    }
    sort(str.begin(), str.end());
    string output="";
    backtrace(str, ans, output);
    return ans;
} //This is exact same Q as above, and this code written by me works perfectly alright, but is too slow
//but the best code is written on the link given above, with the exact same logic as previous question

int main(){
    // vector<int> v;
    // vector<int>::iterator it;
    // v.push_back(1);
    // v.push_back(2);
    // it=v.begin();
    // v.insert(it+2, 1, 3);
    // for(int i=0; i<3; i++){
    //     cout<<v[i]<<" ";
    // }
    vector<string> ans;
    string s="abc";
    permutations(ans, s, 0, 2);
    for(int i=0; i<ans.size(); i++){
        cout<<ans[i]<<" ";
    }
    cout<<endl;
    return 0;
}