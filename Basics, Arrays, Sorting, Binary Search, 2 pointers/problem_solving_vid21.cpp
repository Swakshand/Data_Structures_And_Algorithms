#include<iostream>
#include<vector>
using namespace std;
//Q)Leetcode 189-> Rotate array:
// void rotate(int nums[], int n, int k){
//     // for(int m=0; m<k; m++){
//     //     int i=n-1;
//     //     int temp=nums[i];
//     //     for(int j=n-2; j>=0; j--){
//     //         nums[j+1]=nums[j];
//     //     }
//     //     nums[0]=temp;
//     //     i-=1;
//     // }
//     //but TC of above code is v. high, and it gave TLE

//     int arr[k];
//     int j=0;
//     for(int i=n-k; i<n; i++){
//         arr[j]=nums[i];
//         j+=1;
//     }
//     for(int i=n-k-1; i>=0; i--){
//         nums[i+k]=nums[i];
//     }
//     for(int i=0; i<k; i++){
//         nums[i]=arr[i];
//     }
//     cout<<"the rotated array is: "<<endl;
//     for(int i=0; i<n; i++){
//         cout<<nums[i]<<" ";
//     }
//     //absolutely correct code, with decent TC
// }
// void rotate(vector<int>& nums, int k){
//     int n=nums.size();
//     vector<int> temp(n);
//     for(int i=0; i<n; i++){
//         temp[(i+k)%n]=nums[i];
//     }
//     nums=temp;
// }//the best possible code:

//leetcode Q) 1752. Check if Array Is Sorted and Rotated
// bool checkif(vector<int>& nums){
//     int count=0;
//     int index=0;
//     int n=nums.size();
//     int min=nums[0];
//     int min_index=0;
//     for(int i=1; i<n; i++){
//         if(nums[i]<min){
//             min=nums[i];
//             index=i;
//         }
//     }
//     for(int i=0; i<n; i++){
//         if(nums[i]==min){
//             count+=1;
//         }
//     }
//     if(count==1){
//         min_index=index;
//     }
//     if(count>1){
//         for(int i=1; i<n; i++){
//             if(nums[i]==min and nums[i-1]>nums[i]){
//                 min_index=i;
//                 break;
//             }
//         }
//     }
//     if(min_index!=0){
//         if(nums[0]<nums[n-1]){
//             return false;
//         }
//     }
//     for(int i=min_index; i<n-1; i++){
//         if(nums[i]>nums[i+1]){
//             return false;
//         }
//     }
//     for(int i=0; i<min_index-1; i++){
//         if(nums[i]>nums[i+1]){
//             return false;
//         }
//     }
//     return true;
// }//accepted on leetcode, but absolutely bogus code

//     bool check(vector<int>& nums){
//         int min=nums[0];
//         int min_index=0;
//         int n=nums.size();
//         int i=0;
//         int j=n-1;
//         for(int k=1; k<n; k++){
//             if(nums[k]<min){
//                 min=nums[k];
//                 min_index=k;
//             }
//         }
//         if(min_index!=0){
//             if(nums[0]<nums[n-1]){
//                 return false;
//             }
//         }
//         while(i<n-1){
//             if(nums[i+1]>=nums[i]){
//                 i+=1;
//             }
//             else{
//                 break;
//             }
//         }
//         while(j>i){
//             if(nums[j-1]<=nums[j]){
//                 j-=1;
//             }
//             else{
//                 break;
//             }
//         }
//         if((j-i)==0 or (j-i)==1){
//             return true;
//         }
//         else{
//             return false;
//         }
//     }//this is also a good 2pointer approach, but this code gives wrong outputs if the min element is repeated

//but the best optimized code is:
// bool check(vector<int>& nums) {
//     int cnt = 0;
//     for(int i=1;i<nums.size();i++) 
//     {
//         if(nums[i] < nums[i-1])
//             cnt++;
//     }
//     if(nums[nums.size()-1] > nums[0])
//         cnt++;  
//     return cnt<=1;
// }


//add 2 arrays: https://www.codingninjas.com/codestudio/problems/sum-of-two-arrays_893186
void findArraySum(vector<int>&a, int n, vector<int>&b, int m){
	vector<int> ans;
	if(m==n){
		int value=0;
		vector<int> v1;
		for(int i=n-1; i>0; i--){
			value=a[i]+b[i];
			if(value<10){
				v1.push_back(value);
			}
			else{
				v1.push_back(value % 10);
				// a[i-1]=a[i-1];
			}
		}
		int last1=a[0]+b[0];
		if(last1<10){
			v1.push_back(last1);
		}
		else{
			v1.push_back(last1 % 10);
			v1.push_back(1);
		}
		// int n1=v1.size();
		// for(int i=0; i<n1; i++){
		// 	ans.push_back(v1[n1-1-i]);
		// }
        // for(int i:ans){
        //     cout<<i<<" ";
        // }
	}
	if(n>m){
		int val=0;
		vector<int> v2;
		for(int i=m-1; i>=0; i--){
			val=a[i+(n-m)]+b[i];
			if(val<10){
				v2.push_back(val);
			}
			else{
				v2.push_back(val % 10);
				a[i+(n-m)-1]=a[i+(n-m)-1]+1;
			}
		}
		for(int i=m-n-1; i>=0; i--){
			v2.push_back(a[i]);
		}
		int n2=v2.size();
		for(int i=0; i<n2; i++){
			ans.push_back(v2[n2-1-i]);
		}
        for(int i:ans){
            cout<<i<<" ";
        }
	}
	else{
		int val2=0;
		vector<int> v3;
		for(int i=n-1; i>=0; i--){
			val2=a[i+(m-n)]+b[i];
			if(val2<10){
				v3.push_back(val2);
			}
			else{
				v3.push_back(val2 % 10);
				a[i+(m-n)-1]=a[i+(m-n)-1]+1;
			}
		}
		for(int i=n-m-1; i>=0; i--){
			v3.push_back(a[i]);
		}
		int n3=v3.size();
		for(int i=0; i<n3; i++){
			ans.push_back(v3[n3-1-i]);
		}
        for(int i:ans){
            cout<<i<<" ";
        }
	}
} //absoltely correct approach
int main(){
    int n, m, ai, bi;
    cout<<"size of array A: ";
    cin>>n;
    cout<<"size of array B: ";
    cin>>m;
    vector<int> a;
    cout<<"enter array A:"<<endl;
    for(int i=0; i<n; i++){
        cin>>ai;
        a.push_back(ai);
    }
    vector<int> b;
    cout<<"enter array B:"<<endl;
    for(int i=0; i<m; i++){
        cin>>bi;
        b.push_back(bi);
    }
    findArraySum(a, n, b, m);
    cout<<endl;
    return 0;
}

//see the code of merge sorted arrays directly from leetcode which I have written.