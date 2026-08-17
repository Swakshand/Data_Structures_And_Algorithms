#include<iostream>
#include<vector>
#include<cmath>
using namespace std;
//leetcode Q)204: Given an integer n, return the number of prime numbers that are strictly less than n
int countPrimes(int n){
        int count=0;
        vector<int> v;
        for(int i=0; i<n; i++){
            v.push_back(i);
        }
        for(int i=2; i<n; i++){
            if(v[i] != 0){
                count+=1;
                if(i<sqrt(n)){
                    for(int j=i; (i*j)<n; j++){
                        v[i*j]=0;
                    }
                }
            }
        }
        return count;
    }  //this is the purest appliacation of sieve of eratosthenes, without any modification
    //thats why the run time of this algo is v. slow.

//a better code of the above Q is:
int countprimes(int n){
    int cnt=0;
    vector<bool> prime(n+1, true); //here, first we assume that all the no.s are prime, and the markd no.s are non-prime
    prime[0]=prime[1]=0;
    for(int i=2; i<n; i++){
        if(prime[i]){
            cnt++;
            for(int j=2*i; j<n; j=j+i){
                prime[j]=0;
            }
        }
    }
    return cnt;
} //this is a very fast algo, must check it out!
//TC: O(n * log(log n)).

//NOTE: gcd(a, b) = gcd(a-b, b). This is Euclid algorithm/formula. So, we get a sense that we have to keep applying this formula, until one of the argumrnts becomes 0
//NOTE: gcd(a,b)=gcd(a%b, b); for lesser no. of iterations and less time complexity.
int gcd(int a, int b){ //using iteration. more simpler code can be written using recursion 
    while((a!=0) and (b!=0)){
        if(a>b){
            a=a-b;
            if(a==0){
                return b;
            }
        }
        else{
            b=b-a;
            if(b==0){
                return a;
            }
        }
    }

    // if(a==0)
    // return b;
    // if(b==0)
    // return a;
    // while(a != b) {
    //     if(a>b){
    //         a = a-b;
    //     }
    //     else{
    //         b = b-a;
    //     }
    // }
    // return a;  //same concept, different way
}
//VVI: A MUST READ ALTICLE ON FASTER GCD ALGOS: https://www.codingninjas.com/codestudio/library/gcd-euclidean-algorithm

//Leetcode Q) Pascals Triangle: https://leetcode.com/problems/pascals-triangle/submissions/961569112/
void generate(int numRows){
    vector<vector<int>> ans;
    vector<int> v1;
    v1.push_back(1);
    vector<int> v2;
    v2.push_back(1);
    v2.push_back(1);
    ans.push_back(v1);
    if(numRows==1){
        cout<<"[[1]]";
    }
    ans.push_back(v2);
    if(numRows==2){
        cout<<"[[1],[1,1]]";
    }
    vector<int> v3;
    for(int n=3; n<=numRows; n++){
        v3.push_back(1);
        for(int i=1; i<n-1; i++){
            v3.push_back(ans[n-2][i-1] + ans[n-2][i]);
        }
        v3.push_back(1);
        ans.push_back(v3);
        v3.clear();
    }
    for(int i=0; i<numRows; i++){
        for(int j=0; j<ans[i].size(); j++){
            cout<<ans[i][j]<<" ";
        }
        cout<<endl;
    }
}

//FAST EXPONENTIATION:
//https://codeforces.com/blog/entry/72527 This article is vv. useful
//the TC of Fast exponentiation is O(logn)
// The correct code, as explained in the video is:
int modularExponentiation(int x, int n, int m){
    int result=1;
    while(n>0){
        if(n&1){ //means n is odd
            result=(1LL*result*(x)%m)%m;
        }
        x=(1LL* (x)%m *(x)%m)%m;
        n=n>>1;
    }
    return result;
}

//NOTE: one more formula: LCM(a, b) * GCD(a, b) = a*b; ********************
int main(){
    //Sieve concept: explained in above 2 codes
    cout<<"gcd is: "<<gcd(23, 42)<<endl;
    return 0;
}