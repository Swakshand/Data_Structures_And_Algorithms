#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
int main(){
    int height;
    cin>>height;
    if(height==-1){
        cout<<"NULL";
    }
    else{
        int size=pow(2, height+1) - 1;
        vector<int> v(size);
        for(int i=0; i<size; i++) cin>>v[i];
        vector<int> ans;
        bool ltor=false;
        int done=0;
        int index;
        for(int i=0; i<height+1; i++){
            index=done;
            if(ltor){
                for(int j=0; j<pow(2, i); j++){
                    if(v[index+j] !=-1) ans.push_back(v[index+j]);
                }
            }
            else{
                for(int j=pow(2, i)-1; j>=0; j--){
                    if(v[index+j] !=-1) ans.push_back(v[index+j]);
                }
            }
            ltor=!ltor;
            done=done+pow(2, i);
        }
        for(int i=0; i<ans.size(); i++){
            cout<<ans[i]<<" ";
        }
    }
    cout<<endl;
    return 0;
}