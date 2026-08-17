#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/median-of-two-sorted-arrays/
//approach 1: Brute-Force: https://takeuforward.org/data-structure/median-of-two-sorted-arrays-of-different-sizes/

//approach 2: Code written by me earlier
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m=nums1.size(), n=nums2.size();
        int p1=0, p2=0, index=0, size=n+m;
        vector<int> v(size, 0);
        while(p1<m and p2<n){
            if(nums1[p1] < nums2[p2]){
                v[index]=nums1[p1];
                p1++;
            }
            else{
                v[index]=nums2[p2];
                p2++;
            }
            index++;
        }
        while(p1<m){
            v[index]=nums1[p1];
            p1++;
            index++;
        }
        while(p2<n){
            v[index]=nums2[p2];
            p2++;
            index++;
        }
        double ans=0, temp=0;
        if(size%2 == 0){
            temp=v[size/2] + v[(size/2)-1];
            ans=(v[size/2] + v[(size/2)-1])/2;
            if(ans*2 == temp) return ans;
            else return (ans+0.5);
        }
        return v[size/2];
    }
}; //better than 5% in TC.

//approach 3: https://takeuforward.org/data-structure/median-of-two-sorted-arrays-of-different-sizes/

//approach 4: Binary Search:
double median(vector<int>& a, vector<int>& b) {
    int n1 = a.size(), n2 = b.size();
    //if n1 is bigger swap the arrays:
    if (n1 > n2) return median(b, a);
    int left = (n1 + n2 + 1) / 2; //length of left half
    //apply binary search:
    int low = 0, high = n1;
    while (low <= high) {
        int mid1 = (low + high)/2;
        int mid2 = left - mid1;
        //calculate l1, l2, r1 and r2;
        int l1 = INT_MIN, l2 = INT_MIN, r1 = INT_MAX, r2 = INT_MAX;
        if (mid1 < n1) r1 = a[mid1];
        if (mid2 < n2) r2 = b[mid2];
        if (mid1 - 1 >= 0) l1 = a[mid1 - 1];
        if (mid2 - 1 >= 0) l2 = b[mid2 - 1];

        if (l1 <= r2 && l2 <= r1) {
            if ((n1 + n2) % 2 == 1) return max(l1, l2);
            else return ((double)(max(l1, l2) + min(r1, r2))) / 2.0;
        }
        //eliminate the halves:
        else if (l1 > r2) high = mid1 - 1;
        else low = mid1 + 1;
    }
    return 0; //dummy statement
}

int main(){
    return 0;
}