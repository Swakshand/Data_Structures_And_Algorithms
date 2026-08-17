#include <iostream>
#include <array>
#include <vector>
#include <algorithm>
using namespace std;
void merge(vector<int> &nums1, int m, vector<int> &nums2, int n)
{
    int i = 0, j = 0;
    vector<int> v;
    while (i < m and j < n)
    {
        if (nums1[i] <= nums2[j])
        {
            v.push_back(nums1[i]);
            i += 1;
        }
        else
        {
            v.push_back(nums2[j]);
            j += 1;
        }
    }
    if (i == m and j < n)
    {
        for (int k = j; k < n; k++)
        {
            v.push_back(nums2[k]);
        }
    }
    if (j == n and i < m)
    {
        for (int k = i; k < m; k++)
        {
            v.push_back(nums1[k]);
        }
    }
    for (int i = 0; i < v.size(); i++)
    {
        nums1[i] = v[i];
    }  //code written by me, faster than 100% solutions
}
void movezeroes(int array[], int n)
{
    // int i=0;
    // for(int m=0; m<n-1; m++){
    //     if(array[i]==0){
    //         for(int j=i; j<n-1; j++){
    //             array[j]=array[j+1];
    //         }
    //         array[n-1]=0;
    //     }
    //     else{
    //         i+=1;
    //     }
    // }

    // another code using 2 pointer approach, which is just a bit faster:
    int i = 0;
    int j = n - 1;
    while (i < j)
    {
        if (array[i] != 0)
        {
            i += 1;
        }
        else
        {
            for (int k = i; k < j; k++)
            {
                array[k] = array[k + 1];
            }
            array[j] = 0;
            j -= 1;
        }
    }

    // but the fastest code using 2-pointer approach:
    int i = 0;
    int j = 0;
    while (j < n)
    {
        if (array[j] == 0)
        {
            j += 1;
        }
        else
        {
            array[i] = array[j];
            i += 1;
            j += 1;
        }
    }
    for (int k = i; k < n; k++)
    {
        array[k] = 0;
    }
    // but, the fastest of fastest code is, this shifts all non-0 elements to left:
    int i = 0;
    for (int j = 0; j < n; j++)
    {
        if (array[j] != 0)
        {
            swap(array[i], array[j]);
            i++;
        }
    }
}
int main()
{
    // int n, m;
    // cin>>m;
    // cout<<endl;
    // int a;
    // vector<int> nums1;
    // for(int i=0; i<m; i++){
    //     cin>>a;
    //     nums1.push_back(a);
    // }
    // cout<<endl;
    // int b;
    // cin>>n;
    // cout<<endl;
    // vector<int> nums2;
    // for(int i=0; i<n; i++){
    //     cin>>b;
    //     nums2.push_back(b);
    // }
    // cout<<endl;
    // cout<<"merged array is: ";
    // merge(nums1, m, nums2, n);
    // for(int i:nums1){
    //     cout<<i<<" ";
    // }
    int size;
    cin >> size;
    int arr[size];
    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }
    cout << endl;
    movezeroes(arr, size);
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
    return 0;
}