#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/maximum-frequency-number_920319?leftPanelTab=0
int maximumFrequency(vector<int> &arr, int n){
    map<int, int> m;
    for(int i=0; i<n; i++){
        if(m[arr[i]]==0) m[arr[i]]=1;
        else m[arr[i]]+=1;
    }
    map<int, int> :: iterator it;
    int maxi=INT_MIN, ans=0;
    for(it=m.begin(); it!=m.end(); it++){
        if(it->second > maxi){
            maxi=it->second;
            ans=it->first;
        }
    }
    return ans;
} //dont know why it gives wrong ans!

int maximumFrequency(vector<int> &arr, int n){
    unordered_map<int,int> m;
    int maxfreq=INT_MIN;
    for(int i=0; i<n; i++){
        m[arr[i]]++;
        if(m[arr[i]] > maxfreq) maxfreq=m[arr[i]];
    }
    int i=0;
    for(i; i<n; i++){
        if(m[arr[i]]==maxfreq) break;
    }
    return arr[i];
} //logically correct soln.

int main(){
    //hashmap is a very widely used DS, with very less TC of insertion, deleteion and searching(in O(1) time)
    //we can create our own class, eg: class Node, and create a map of that class, eg: map<node, int>
    //Implementation of a map:
    //note: we cant implement a map using linked list, bcz then, all operations of map will be in O(n) TC
    //We can use BST for implementing maps, as then TC of all operations would be in O(logN)(in ordered map)
    //unordered map is implemented on hash table, and complexity of all operations in O(1)
    //creation
    unordered_map<string, int> m;
    //insertion
    //1
    pair<string, int> p1 = make_pair("babbar", 3);
    m.insert(p1);
    //2
    pair<string, int> p2("love", 2);
    m.insert (p2);
    //3
    m["mera"] = 1;
    m["mera"] = 2; //1 got updated to 2
    //all keys are unique, and only 1 entry corresponding to 1 key
    
    //Search
    cout << m["mera"] << endl;
    cout << m.at("babbar") << endl;
    //cout << m.at("unknownKey") << endl; //this will give an error of out of range
    cout << m["unknownKey"] << endl; //but this will give answer as 0. This is because a new key namely "unknownkey" is created and its value is assigned to 0
    cout << m.at("unknownKey") << endl; //now this will return 0, as unknownKey is already present in map with value 0
    
    //size:
    cout<<m.size()<<endl;

    //to check presence
    cout << m.count("hi") << endl;
    cout << m.count("love") << endl;

    //erase function
    m.erase("love");
    cout<<m.size()<<endl;

    //iterating in a map:
    for(auto i:m){
        cout<<i.first<<" "<<i.second;
    }

    unordered_map<string, int> :: iterator it=m.begin();
    while(it != m.end()){
        cout<<it->first<<" "<<it->second<<endl;
        it++;
    }
    //in unordered map, ordering is not maintained, like a map
    
    //BUCKET ARRAY: it is a simple array in which we store our values, and its indexes act as keys. Just like maps. we will match the actual keys with indexes, using hash functions
    //hash functions are a combo of 2 things: hash code + compression function
    //Hash codes: Identical function: it gives the same output as input
    //One possible hash fn. for converting string to int. is to sum all the characters of the string
    //purpose of hashing: conversion to int. and uniform distribution. If 2 strings give the same int. after hashing, it is called collision.
    //So, we do collision handling to avoid collision: i)open hashing(separate chaining), ii)open addressing,  iii)closed addressing
    //Too much theory in this video, must watch the complete video from 35:00 min till last
    return 0;
}