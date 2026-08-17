#include<bits/stdc++.h>
#include<algorithm>
using namespace std;

int getans(int parts, int len){
    int part=parts/2, ans;
    if(part%2==0){
        ans=getans(part,len)+2;
    }
    else{
        ans=part;
    }
    return ans;
}
int solve(string A){
    long long ans=0;
    int n=A.size();
    string same="";
    string s=A.substr(0,1);
    while((s.length() * 2) <= n){
        string check=A.substr(s.length(), s.length());
        if(s==check){
            same=s;
            s=s+check;
        }
        else{
            s=s+A[s.length()];
        }
    }
    int len=same.length();
    if(len==n) return n;
    int parts=n/len;
    if(parts%2 == 1) return len+parts;
    ans=getans(parts,len);
    return ans;
} //question asked in media.net. this is my code, dont know if it is right or wrong

int main(){
    return 0;
}