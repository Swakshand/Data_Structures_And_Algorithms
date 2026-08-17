// //STANDARD TEMPLATE LIBRARY:
// #include<iostream>
// #include<array>
// #include<vector>
// #include<deque>
// #include<algorithm>
// using namespace std;
// int main(){
//     //for arrays in STL:
//     array<int, 5> a = {1, 2, 3, 4, 5}; //its implementation is same as that of normal array that we create. so, its also a static array
//     int size=a.size();

//     for(int i=0; i<size; i++){
//         cout<<a[i]<<endl;
//     }
//     cout<<"element at 3rd index: "<<a.at(3)<<endl;
//     cout<<"is the array empty: "<<a.empty()<<endl;
//     cout<<"first element: "<<a.front()<<endl;
//     cout<<"last element: "<<a.back()<<endl;
//     swap(a[1], a[3]);

//     //for vectors in STL:
//     //vectors are dymanic arrays, if we try to fill more elements in vectors, than its capacity permits, then the vector will double its capacity
//     //basically, it will create an another vector of double the capacity of the prev. vector, copy all the values from the prev. vec., and delete the prev. vector
//     //by using shrink to fit operation, we can also reduce the size/cap. of the vector. read more about this

//     vector<int> v; //when we create a new vec, by default its size is 0.
//     cout<<v.size()<<endl;
//     //if we want to create a vec of a particular size, then:
//     vector<int> vec(5, 1);  //here, size of vector vec is 5, and all 5 elements are initialized by 1. by default wo sab 0 se initialize hote
//     vector<int> last(vec); //here we created a vector last, in which all elements of vec are copied
//     cout<<"The elements of vector 'last' are: "<<endl;
//     for(int i:last){
//         cout<<i<<" ";
//     }
//     cout<<v.capacity()<<endl;
//     v.push_back(1);
//     v.push_back(2);
//     v.push_back(3);
//     for(int i:v){
//         cout<<i<<" ";
//     }
//     cout<<"size: "<<v.size()<<endl;
//     cout<<"capacity: "<<v.capacity()<<endl;

//     cout<<v[1]<<endl;
//     cout<<"element at 2nd index: "<<v.at(2)<<endl;
//     cout<<"first element: "<<v.front()<<endl;
//     cout<<"last element: "<<v.back()<<endl;
//     v.pop_back();
//     cout<<v.empty()<<endl;
//     v.clear();  //we clear the entire vector. in this case, the size of the vec becomes 0, but its capacity remains the same
//     v.begin();  //to get the starting iterator of the vector.
//     //sort(v.begin(), v.end()), //to sort the vec in inceasing order

//     //for deque(doubly ended queue) in STL:
//     //in deque, we can perform insertion & deletion from both ends, ie, from starting as well as from ending
//     //in deque, data is not stored in contiguous memory locations like in the case of array/vec. In deque, there are many static arrays of small sizes, stored in different mem. locations, and track of the data stored in them is maintained
//     //we can implement a deque easily using an array. deque is dynamic, ie, its size can be increased/decreased, and random access is possible
//     deque<int> d;
//     d.push_back(1);
//     d.push_front(2);
//     for(int i:d){
//         cout<<i<<" ";
//     }
//     // d.pop_back();
//     // d.pop_front();
//     cout<<"print 1st index element: "<<d.at(1)<<endl;
//     cout<<"1st element: "<<d.front()<<endl;
//     cout<<"last element: "<<d.back()<<endl;
//     cout<<"empty or not: "<<d.empty()<<endl;
//     //if we want starting iterator of deque d, then d.begin(), & if we want end ka iteratoe, then d.end()

//     cout<<"before erasing size: "<<d.size()<<endl;
//     d.erase(d.begin(), d.begin()+1);  //to delete the deque between 2 paticular indexes
//     cout<<"after erasing size: "<<d.size()<<endl;
//     for(int i:d){
//         cout<<i<<" ";
//     }
//     cout<<endl;
//     //size means no. of elements in the deque. after erase, the size of deque becomes 0, but the maximum size remains same, ie, the max. mem. allocated to the deque during runtime remains same
    
//     //for list in STL:
    

//     //USEFUL & TIMESAVING STL ALGORITHMS:
//     vector<int> b;
//     b.push_back(1);
//     b.push_back(3);
//     b.push_back(6);
//     b.push_back(7);  //as for using binary search, vec has to be sorted
//     cout<<binary_search(b.begin(), b.end(), 5)<<endl;
//     cout<<binary_search(b.begin(), b.end(), 6)<<endl;
//     cout<<"lower bound: "<<lower_bound(b.begin(), b.end(), 6) - b.begin()<<endl;
//     cout<<"upper bound: "<<upper_bound(b.begin(), b.end(), 6) - b.begin()<<endl;
//     rotate(b.begin(), b.begin()+1, b.end());
//     cout<<"after rotating:"<<endl;
//     for(int i:b){
//         cout<<i<<" ";
//     }
//     sort(b.begin(),b.end());  //this STL sorting algo is based on intro sort, which is a sorting algo based on 3 sorting algos, quick sort, heap sort and insertion sort
    
//     int m=5, n=8;
//     cout<<"max: "<<max(m,n)<<" and min: "<<min(m,n)<<endl;
//     swap(m,n);  //we can also swap 2 vectors, heaps, stacks,etc.
//     cout<<"m: "<<m<<" and n: "<<n<<endl;

//     string s= "abcdef";
//     reverse(s.begin(), s.end());
//     cout<<"reversed string: "<<s<<endl;
//     return 0;
// }

#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        long long n, a, b;
        cin>>n>>a>>b;
        long long ans = 0, index = 0;
        if(b <= a) ans = (n*a);
        else if((b - n + 1) >= a) ans = (b*n) - ((n*n)/2) + (n/2);
        else{
            index = b - a + 1;
            ans = (b*index) - ((index*index)/2) + (index/2) + ((n - index)*a);
        }
        cout<<ans<<endl;
    }
    return 0;
}