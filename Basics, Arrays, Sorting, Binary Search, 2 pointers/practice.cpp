#include<bits/stdc++.h>
using namespace std;
int firstocc(int *arr, int n, int start, int key){
    if(start==n){
        return -1;
    }
    if(arr[start]==key){
        return start;
    }
    return firstocc(arr, n, start+1, key);
}
int lastocc(int *arr, int n, int start, int key){
    if(start==-1){
        return -1;
    }
    if(arr[start]==key){
        return start;
    }
    return lastocc(arr, n, start-1, key);
}
/*
int get_different_bits(int a, int b){ //this function tells how many bits are different in int b, as compared to int a
    int ans=0, a_last, b_last;
    while(a!=0 and b!=0){
        a_last=a & 1;
        b_last=b & 1;
        if((a_last ^ b_last)==1){
            ans+=1;
        }
        a=a>>1;
        b=b>>1;
    }
    while(a!=0){
        ans+=1;
        a=a>>1;
    }
    while(b!=0){
        ans+=1;
        b=b>>1;
    }
    return ans;
}
*/
//total no. of bits in the binary representation of a number n = log2(n)+1.
//total no. of digits in the decimal representation of a number n = log10(n)+1.

//VVVVVI Note: n & (n-1) operator, sets the least signifiant set bit of a no. to 0
int get_different_bits(int a, int b){ //the fastest code of the same problem
    int mask=a^b;
    int ans=0;
    while(mask != 0){
        ans+=1;
        mask=(mask & (mask-1));
    }
    return ans;
} //almost constant TC
//some properties of XOR, for any int n: 1)n^n=0, 2)0^n=n

//Q1. Find the only non-repeating element in an array where every other element repeats twice:
int getnonrepeatingelementofarray(int *arr, int n){
    int res=0;
    for(int i=0; i<n; i++){
        res=res^arr[i];
    }
    return res;
} //TC: O(n), and SC:O(1)

//Q2. Find the two non-repeating elements in an array where every other element repeats twice:
/*
void get2nonrepeatingelementofarray(int *arr, int n){
    vector<int> v;
    int res=0;
    for(int i=0; i<n; i++){
        res=res^arr[i];
    }
    int temp=res;
    int count=0;
    while(true){
        if((res & 1)==1){
            break;
        }
        else{
            count++;
            res>>1;
        }
    }
    for(int i=0; i<n; i++){
        int t=arr[i];
        arr[i]>>count;
        if((arr[i] & 1)==1){
            v.push_back(t);
        }
    }
    int newtemp=temp;
    for(int i=0; i<v.size(); i++){
        temp=temp^v[i];
    }
    cout<<temp<<"\n";
    newtemp=newtemp^temp;
    cout<<newtemp<<"\n";
} //TC: O(n), and SC:O(1). Doesnt work
*/
void get2NonRepeatingNos(int arr[], int n, int* x, int* y){
    int Xor = arr[0];
    int set_bit_no, i;
    *x = 0;
    *y = 0;
    for(i=1; i<n; i++)
        Xor ^= arr[i];
    set_bit_no = Xor & ~(Xor - 1);
    for(i=0; i<n; i++){
        if(arr[i] & set_bit_no)
            *x = *x ^ arr[i];
        else{
            *y = *y ^ arr[i];
        }
    }
}

//Q3. Find the only non-repeating element in an array where every other element repeats thrice
int getnonrepeatingelement(int *arr, int n){
    int counter[32]={0};
    for(int i=0; i<n; i++){
        int index=0;
        while((arr[i] != 0) and (index<32)){
            int bit_value=arr[i] & 1;
            if(bit_value == 1){
                counter[index]+=1;
            }
            arr[i]=arr[i]>>1;
            index+=1;
        }
    }
    for(int i=0; i<32; i++){
        counter[i]=counter[i]%3;
    }
    int ans=0;
    for(int i=0; i<32; i++){
        ans+=counter[i] * pow(2,i);
    }
    return ans;
} //TC: O(n) and SC:O(1)
int main(){
    int n;
    cout<<"Enter the no. of workers: ";
    cin>>n;
    for(int i=1; i<=n; i++){
        int days;
        cout<<"Number of days the "<<i<<"th worker was present: ";
        cin>>days;
        cout<<"Enter the "<<i<<"th worker's month routine: ";
        int* arr=new int[days];
        for(int i=0; i<days; i++){
            cin>>arr[i];
        }
        delete []arr;
    }
    return 0;
}

//leetcode Q)39: combination sum:
class Solution{
public:
    /*
    vector<vector<int>> ans;
    void helper(vector<int>& candidates, int target,int i,int cursum, vector<int> temp){
        if(cursum>target){
            return;
        }
        if(i==candidates.size()){ //base condition
            if(cursum==target){
                ans.push_back(temp);
            }
            return;
        }
        cursum+=candidates[i]; //inclusion
        temp.push_back(candidates[i]);
        helper(candidates,target,i,cursum,temp);
        cursum-=candidates[i];
        temp.pop_back();
        helper(candidates,target,i+1,cursum,temp); //exclusion
    }
    */
    void backtrace(vector<int> candidates, int index, int target, vector<vector<int>> &ans, vector<int> output){
        if(target==0){
            ans.push_back(output);
            return;
        }
        if(index==candidates.size()){
            return;
        }
        if(candidates[index]>target){
            return;
        }
        output.push_back(candidates[index]);
        target-=candidates[index];
        backtrace(candidates, index, target, ans, output);
        output.pop_back();
        target+=candidates[index];
        backtrace(candidates, index+1, target, ans, output);
    }
    vector<vector<int>> combinationSum(vector<int>& candidates, int target){
        /*
        vector<int> temp;
        helper(candidates,target,0,0,temp);
        return ans;
        */
        vector<vector<int>> ans;
        sort(candidates.begin(), candidates.end());
        if(candidates.size()==1 && candidates[0]>target){
            return ans;
        }
        vector<int> output;
        backtrace(candidates, 0, target, ans, output);
        return ans;
    }
}; //there are 2 codes in this question, one that is highlighted and one that is not.
//Both codes are good and same concept is used in both

//Leetcode Q)40: combination sum-2
class Solution{
private:
    void subset(vector<int> candidates, int target, vector<vector<int>> &ans, vector<int> output, int index){
        if(index==candidates.size()){
            int count=0;
            for(int i=0; i<output.size(); i++){
                count+=output[i];
            }
            if(count==target){
                ans.push_back(output);
            }
            return;
        }
        subset(candidates, target, ans, output, index+1);
        output.push_back(candidates[index]);
        subset(candidates, target, ans, output, index+1);
    }
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target){
        vector<vector<int>> ans;
        if(candidates.size()==1 && target!=candidates[0]){
            return ans;
        }
        sort(candidates.begin(), candidates.end());
        vector<int> output;
        subset(candidates, target, ans, output, 0);
        sort(ans.begin(), ans.end());
        if(ans.size()!=0){
            for(int i=0; i<ans.size()-1; i++){
                if(ans[i]==ans[i+1]){
                    ans.erase(ans.begin()+i+1);
                    i-=1;
                }
            }
        }
        return ans;
    }
}; //the solution is logically absolutely correct, but gave tle and mle(memory limit exceeded)!

class Solution{
private:
    void backtrace(vector<int> candidates, int target, vector<vector<int>> &ans, vector<int> output, int index){
        if(target==0){
            sort(output.begin(), output.end());
            ans.push_back(output);
            return;
        }
        if(index==candidates.size()){
            return;
        }
        if(candidates[index]>target || target<0){
            return;
        }
        for(int i=index; i<candidates.size(); i++){
            output.push_back(candidates[i]);
            target-=candidates[i];
            backtrace(candidates, target, ans, output, i+1);
            output.pop_back();
            target+=candidates[i];
        }
    }
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target){
        vector<vector<int>> ans;
        int count=0;
        for(int i=0; i<candidates.size(); i++){
            count+=candidates[i];
        }
        if(target>count){
            return ans;
        }
        if(candidates.size()==1 && target!=candidates[0]){
            return ans;
        }
        sort(candidates.begin(), candidates.end());
        vector<int> output;
        backtrace(candidates, target, ans, output, 0);
        if(ans.size()!=0){
            sort(ans.begin(), ans.end());
            for(int i=0; i<ans.size()-1; i++){
                if(ans[i]==ans[i+1]){
                    ans.erase(ans.begin()+i+1);
                    i-=1;
                }
            }
        }
        return ans;
    }
}; //this code was written by me, and 100% logically correct, for the above problem, but gave TLE