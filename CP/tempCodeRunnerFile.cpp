#include<bits/stdc++.h>
using namespace std;
#define f(a,b,c) for(int i=a; i<b; i+=c)
#define fr(a,b,c) for(int i=a; i>=b; i-=c)
#define mini(v) *min_element(v.begin(), v.end())
#define maxi(v) *max_element(v.begin(), v.end())
#define a(v) accumulate(v.begin(), v.end(), 0)
#define r(v) reverse(v.begin(), v.end())
#define bs(v,z) binary_search(v.begin(), v.end(), z)
#define c(v,p) count(v.begin(), v.end(), p)
#define s(v) sort(v.begin(), v.end())
#define FIO ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define mod 1000000007
#define ll long long
#define ull unsigned long long int
#define pi pair<int, int>
#define di deque<int>
#define dl deque<long long>
#define mi map<int, int>
#define ui unordered_map<int, int>
#define vi vector<int> 
#define vl vector<long long> 
#define vc vector<char> 
#define vb vector<bool> 
#define vvi vector<vector<int>>
#define mp make_pair
#define pf push_front
#define pb push_back
#define pqmax priority_queue<int>
#define pqmin priority_queue<int, vector<int>, greater<int>>
#define e endl

int main(){
    FIO;
    int t;
    cin>>t;
    while(t--){
        int n, k;
        cin>>n>>k;
        vvi vec;
        f(0, n, 1){
            vi v(n);
            f(0, n, 1) cin>>v[i];
            vec.pb(v);
        }
        vi ans;
        f(0, n, k){
            for(int j=0; i<n; j+=k) ans.pb(vec[i][j]);
        }
        f(0, ans.size(), 1) cout<<ans[i]<<" ";
        cout<<e;
    }
    return 0;
}