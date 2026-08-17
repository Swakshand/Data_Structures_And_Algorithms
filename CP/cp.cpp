#include<bits/stdc++.h>
using namespace std;
#define f(i,a,b,c) for(long long i=a; i<b; i+=c)
#define fr(i,a,b,c) for(int i=a; i>=b; i-=c)
#define mini(v) *min_element(v.begin(), v.end())
#define maxi(v) *max_element(v.begin(), v.end())
#define a(v) accumulate(v.begin(), v.end(), 0)
#define r(v) reverse(v.begin(), v.end())
#define bs(v,z) binary_search(v.begin(), v.end(), z)
#define c(v,p) count(v.begin(), v.end(), p)
#define s(v) sort(v.begin(), v.end())
#define sr(v) sort(v.begin(), v.end(), greater<int>())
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
#define vvi vector<vector<int>>
#define vvl vector<vector<long long>>
#define mp make_pair
#define pf push_front
#define pb push_back
#define pqmax priority_queue<int>
#define pqmin priority_queue<int, vector<int>, greater<int>>
#define e '\n'
ll gcd(ll a, ll b){return b ? gcd(b, a % b) : a;}
ll lcm(ll a, ll b){return (a * b) / gcd(a, b);}
ll mod_pow(ll base, ll exp, ll MOD){
    ll ans = 1;
    base = base % MOD;
    while(exp > 0){
        if(exp % 2 == 1) ans = (ans * base) % MOD;
        base = (base * base) % MOD; exp /= 2;
    }
    return ans;
}

int main(){
    FIO;
    int t;
    cin>>t;
    while(t--){
    }
    return 0;
}