/*
#include<bits/stdc++.h>
using namespace std;
#define f(a,b,c) for(int i=a; i<b; i+=c)
int main(){
    int n;
    cin>>n;
    vector<int> v(n);
    cout<<"enter the elements of vector:"<<endl;
    f(0,n,1) cin>>v[i];
    int min=*min_element(v.begin()+3, v.end()); //min element of vector
    int max=*max_element(v.begin(), v.end()); //max element of vector
    cout<<min<<" "<<max<<"\n";
    int sum=accumulate(v.begin(), v.end(), 0); //to find the sum of a vector/array between 2 given ranges
    int sum4=accumulate(v.begin(), v.end(), 4);
    cout<<"sum is: "<<sum<<", and sum + 4 is: "<<sum4;
    int cnt=count(v.begin()+2, v.end(), 5); //returns the count of 5 in the entire array/vector
    cout<<"the count of 5 is: "<<cnt<<"\n";
    vector<int> :: iterator it = find(v.begin(), v.end(), 3); //returns an iterator to the number 3 if present, else returns an itarator to the end()
    if(it != v.end()){
        cout<<(*it)<<endl;
    }
    else{
        cout<<"the element doesnt exist"<<endl;
    }
    // int element = *find(v.begin(), v.end(), 3); //the above line can also be written like this
    cout<<(*it)<<"\n";
    reverse(v.begin(), v.end()); //syntax to reverse a vector/array/string, etc etc.
    // reverse(v.begin()+2, v.end()-1); //syntax to reverse a vector/array/string, etc etc.
    for(auto i : v){
        cout<<i<<endl;
    }

    //IN CASE OF ARRAYS, EVEYTHING WILL BE SAME, ONLY v.begin() will become v, and v.end() will become v+n. Rest everything will be same
    string s="abcdefghij";
    reverse(s.begin(), s.end()); //to reverse the string
    cout<<s<<endl;

    //syntax for writing a lambda function(a smaller way to write a function), eg: adding 2 to any integer x:
    cout<< [](int x){return x+2;}(5) <<endl;
    cout<< [](int x, int y){return x+y;}(4, 77) <<endl;
    auto sum = [](int x, int y){return x+y;}; //now, sum has become a function, and can be reused again and again
    cout<<sum(4,5)<<"\n";
    //https://www.youtube.com/watch?v=o-WpVoRgSj4&list=PLauivoElc3gh3RCiQA82MDI-gJfXQQVnn&index=18
    //watch the above video for best understanding of all_of, any_of, none_of functions in detail

    cout<<binary_search(v.begin(), v.end(), 5)<<endl; //binary search for finding 5 in vector v. Returns 1 if element is present in the vector, false otherwise
    cout<<"lower bound: "<<lower_bound(v.begin(), v.end(), 4) - v.begin()<<endl;
    cout<<"upper bound: "<<upper_bound(v.begin(), v.end(), 4) - v.begin()<<endl;
    int a=1, b=2;
    swap(a,b); //not only variables, we can swap anything like vectors, arrys, lists, maps, sets, stacks, queues, priority queues, etc. using this syntax
    rotate(v.begin(), v.begin()+3, v.end()); //to rotate first 3 elements of the vector v
    for(auto i:v) cout<<i<<'\n';
    return 0;
}
*/

//answer coded by me for Q)
//https://codeforces.com/contest/1855/problem/C1 The code gives correct outputs, but memory limit exceeds
/*
#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int> v(n);
        for(int i=0; i<n; i++) cin>>v[i];
        int k=0;
        vector<vector<int>> ans;
        for(int i=0; i<=(n-2); i++){
            if((v[i] >= 0) && (v[i+1] >= 0)){
                if(v[i] > v[i+1]){
                    v[i+1]=v[i+1]+v[i];
                    k++;
                    ans.push_back({i+2,i+1});
                }
            }
            if((v[i] >= 0) && (v[i+1] < 0)){
                while(v[i+1] < v[i]){
                    v[i+1]=v[i+1]+v[i];
                    k++;
                    ans.push_back({i+2,i+1});
                }  
            }
            if((v[i] < 0) && (v[i+1] < 0)){
                if(v[i] > v[i+1]){
                    v[i]=v[i]+v[i+1];
                    k++;
                    ans.push_back({i+1,i+2});
                    if((i >= 1) && (v[i-1] > v[i])){
                        for(int j=i-1; j>=0; j--){
                            v[j]=v[j]+v[i+1];
                            k++;
                            ans.push_back({j+1,i+2});
                        }
                    }
                }
            }
        }
        cout<<k<<endl;
        for(int k=0; k<ans.size(); k++){
            cout<<ans[k][0]<<" "<<ans[k][1]<<endl;
        }
    }
    return 0;
}
*/
/*
#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        int pcount=0, ncount=0;
        int maxn=1, maxp=-1, maxindex=-1, minindex=-1;
        vector<int> v(n);
        for(int i=0; i<n; i++){
            cin>>v[i];
            if(v[i]>=0){
                pcount++;
                if(v[i]>maxp){
                    maxp=v[i];
                    maxindex=i;
                }
            }
            else{
                ncount++;
                if(v[i]<maxn){
                    maxn=v[i];
                    minindex=i;
                }
            }
        }
        int k=0;
        vector<vector<int>> ans;
        if(ncount==0){
            for(int i=0; i<n-1; i++){
                if(v[i+1] < v[i]){
                    v[i+1]+=v[i];
                    k++;
                    ans.push_back({i+2,i+1});
                }
            }
        }
        else if(pcount==0){
            for(int i=n-1; i>0; i--){
                if(v[i-1] > v[i]){
                    v[i-1]+=v[i];
                    k++;
                    ans.push_back({i,i+1});
                }
            }
        }
        else{
            if(pcount>ncount){
                while(v[maxindex] < abs(maxn)){
                    v[maxindex]=2*v[maxindex];
                    k++;
                    ans.push_back({maxindex+1,maxindex+1});
                }
                for(int i=0; i<n; i++){
                    if(v[i]<0){
                        v[i]+=v[maxindex];
                        k++;
                        ans.push_back({i+1,maxindex+1});
                    }
                }
                for(int i=0; i<n-1; i++){
                    if(v[i+1] < v[i]){
                        v[i+1]+=v[i];
                        k++;
                        ans.push_back({i+2,i+1});
                    }
                }
            }
            else{
                while(abs(v[minindex]) < maxp){
                    v[minindex]=2*v[minindex];
                    k++;
                    ans.push_back({minindex+1,minindex+1});
                }
                for(int i=0; i<n; i++){
                    if(v[i]>0){
                        v[i]+=v[minindex];
                        k++;
                        ans.push_back({i+1,minindex+1});
                    }
                }
                for(int i=n-1; i>0; i--){
                    if(v[i-1] > v[i]){
                        v[i-1]+=v[i];
                        k++;
                        ans.push_back({i,i+1});
                    }
                }
            }
        }
        cout<<k<<endl;
        for(int h=0; h<ans.size(); h++){
            cout<<ans[h][0]<<" "<<ans[h][1]<<endl;
        }
    }
    return 0;
}
*/
/*
#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        int oddcount=0;
        vector<int> v;
        for(int i=0; i<n; i++){
            cin>>v[i];
            if(v[i]%2 == 1){
                oddcount+=1;
            }
        }
        if(oddcount%2 == 1){
            cout<<"NO"<<endl;
        }
        else{
            cout<<"YES"<<endl;
        }
    }
    return 0;
}
*/
/*
#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        unsigned long long int n;
        cin>>n;
        unsigned long long int p=1;
        while(p<n){
            unsigned long long rem=n % (10*p);
            if(rem >= 5*p){
                n=n+((10*p) - rem);
            }
            p*=10;
        }
        string s=to_string(n);
        if((s[0]-'0') >= 5){
            n=p;
        }
        // string st=to_string(n);
        cout<<n<<endl;
        // for(int i=0; i<st.length(); i++) cout<<st[i];
        // cout<<endl;
    }
    return 0;
}
*/