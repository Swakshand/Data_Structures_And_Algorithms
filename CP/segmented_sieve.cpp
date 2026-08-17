//constraints in normal array: array of size around more than 10^8 cant be created. so, we use segmented sieve
//SEGMENTED SIEVE(we dont use entire sieve, we just used a segment of it) (VVI CONCEPT): The no. of test cases will be v. less, and in all test cases the range will be L-R
//Our task is to print all primes in that range. Constraints on (L, R): it can be as large as 10^12, but the difference bw the points, ie value of R-L must be less than, equal to 10^6
//1st step: generate all the primes that are responsible to mark this range, ie, all primes < sqrt(R).
//2nd step: Create a dummy array of size (R-L+1) and mark every element of that with 1(ie,true)
//3rd step: mark all multiples of primes obtained in 1st step, in range (L to R) in dummy array, and then output all unmarked no.s
#include<bits/stdc++.h>
using namespace std;
int N=1000000;
bool sieve[N+1];
void createSieve(){
    for(int i=2; i<=N; i++){
        sieve[i]=true;
    }
    for(int i=2; i*i<=N; i++){
        if(sieve[i]==true){
            for(int j=i*i; j<=N; j++){
                sieve[j]=false;
            }
        }
    }
}

vector<int> generatePrimes(int N){
    vector<int> ds;
    for(int i=2; i<=N; i++){
        if(sieve[i]==true){
            ds.push_back(i);
        }
    }
    return ds;
}
int main(){
    //TC: O(10^6)
    createSieve();
    int t; //the no. of testcases
    cin>>t;
    while(t--){
        int l,r;
        cin>> l >>r;
        //step 1: generate all prime no.s till sqrt(R)
        vector<int> primes=generatePrimes(sqrt(r));

        //step 2: create a dummy array of size r-l+1, and make everyone as 1:
        int dummy[r-l+1];
        for(int i=0; i<r-l+1; i++){
            dummy[i]=1;
        }
        
        //step 3: for all prime no., mark all its multiples in range as false
        for(auto pr: primes){
            int firstMultiple=(l/pr)*pr;
            if(firstMultiple < l){
                firstMultiple+=pr;
            }
            for(int j=max(firstMultiple, pr*pr); j<=r; j+=pr){
                dummy[j-1]=0;
            }
        }
        //step4: get all the primes
        for(int i=l; i<=r; i++){
            if(dummy[i-l]==1){
                cout<<i<<" ";
            }
        }
        cout<<endl;
    } //code of segmented sieve
    return 0;
}

//https://www.youtube.com/watch?v=Hlr3CLVhvGg must watch this video on pigeonhole principle for competetive programming
//https://www.youtube.com/watch?v=eUw9A1wsFg8 and https://www.youtube.com/watch?v=1ZAotQGnbi4: videos on catalan no.s and its appliacation
//https://www.youtube.com/watch?v=ugnIxPYLXUk inclusion exclusion principle in cp