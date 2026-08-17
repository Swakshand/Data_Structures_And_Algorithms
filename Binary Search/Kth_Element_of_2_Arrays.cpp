#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/k-th-element-of-two-sorted-array1317/1
//approach 1: https://takeuforward.org/data-structure/k-th-element-of-two-sorted-arrays/

//approach 2: https://takeuforward.org/data-structure/k-th-element-of-two-sorted-arrays/

//approach 3: Binary Search
class Solution{
    public:
    int kthElement(int k, vector<int>& arr1, vector<int>& arr2){
        int n1 = arr1.size(), n2 = arr2.size();
        if(n2 < n1) return kthElement(k, arr2, arr1);
        int s = max(0, k - n2), e = min(k, n1); //very imp. to understand why s = max(0, k - n2), and not 0.
        while(s <= e){
            int mid1 = (s + e)/2;
            int mid2 = k - mid1;
            int l1 = INT_MIN, l2 = INT_MIN, r1 = INT_MAX, r2 = INT_MAX;
            if(mid1 >= 1 and mid1 <= n1 + 1) l1 = arr1[mid1 - 1];
            if(mid2 >= 1 and mid2 <= n2 + 1) l2 = arr2[mid2 - 1];
            if(mid1 >= 0 and mid1 < n1) r1 = arr1[mid1];
            if(mid2 >= 0 and mid2 < n2) r2 = arr2[mid2];
            if(l1 <= r2 and l2 <= r1) return max(l1, l2);
            else if(l1 > r2) e = mid1 - 1;
            else s = mid1 + 1;
        }
        return 0;
    }
};
/*
The minimum possible value of x: Let’s understand this using an example, given arr1[] size i.e. m = 6, and arr2[] size,
i.e. n = 5 and k = 7. Now, the lowest value of x(i.e. The no. of elements we should take from arr1[]) should be 2. If we have
to build an array of size, 7, and the maximum element we can take from arr2[] is 5, so, we have to take a minimum of 2 elements
from arr1[].
So, the minimum possible value should be k-n2, where n2 = the size of the not-considered array i.e. the bigger array.
But if k < n2, the k-n2, will be negative. So, to handle this case, we will consider the minimum value as max(0, k-n2),
where n2 = the size of the bigger array, and here, n2 = max(m, n).
The new range of x will be [max(0, k-n2), min(k, n1)], where n1 = the size of the smaller array, and n2 = the size of the
bigger array. Here n1 = min(m, n) as we want to optimize the time complexity we will consider the array with a smaller length.
And we will apply binary search in this new range.
*/
int main(){
    return 0;
}