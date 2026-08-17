#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.naukri.com/code360/problems/design-a-stack-that-supports-getmin-in-o-1-time-and-o-1-extra-space_842465?topList=love-babbar-dsa-sheet-problems%3Fsource%3Dyoutube&campaign=Codestudio_Lovebabbar&leftPanelTabValue=SUBMISSION
//approach 1: we can use another stack to store the min value corresponding to each element. We will push and pop from both the stacks simultaneously.
//TC of getMin: O(1), SC:O(N)

//approach 2(my approach, same more or less): created a stack of type pair<int, int> , that pushes in itself values in the form of <value to be pushed, min. value till that time>
//check while pushing, if data < mini, and check while popping, whether we are popping the min element, or if the stack becomes empty, then again assign, mini = INT_MAX.
//Almost same TC and SC.
#include<bits/stdc++.h>
class SpecialStack{
    public:
    pair<int, int> *arr;
    int peak;
    int mini;

    SpecialStack(){
        arr = new pair<int, int>[1000];
        peak = -1;
        mini = INT_MAX;
    }
        
    void push(int data){
        if(data < mini) mini = data;
        peak++;
        arr[peak] = make_pair(data, mini);
    }

    void pop(){
        if(peak >= 0){
            if(mini == arr[peak].first){
                if((peak-1) >= 0) mini = arr[peak-1].second;
            }
            peak--;
        }
        if(peak == -1) mini = INT_MAX;
    }

    int top(){
        if(peak >= 0) return arr[peak].first;
    }

    int getMin(){
        if(peak >= 0) return arr[peak].second;
    }  
};

//approach 3: as explained in the video. Try to come up with the next min., using the current element. Must see the video for more clarification.
class SpecialStack{
	stack<int> s;
    int mini = INT_MAX;

    public:    
    void push(int data){
        if(s.empty()){ //for first element
            s.push(data);
            mini = data;
        }
        else{
         	if(data < mini){
                s.push(2*data - mini);
                mini = data;
            }   
            else s.push(data);
        }
    }

    int pop(){
        if(s.empty()) return -1;
        int curr = s.top();
        s.pop();
        if(curr > mini) return curr;
        else{
            int prevMin = mini;
            int val = 2*mini - curr;
            mini = val;
            return prevMin;
        }
    }

    int top(){
        if(s.empty()) return -1;
        int curr = s.top();
        if(curr < mini) return mini;
        else return curr;
    }

    bool isEmpty(){
        return s.empty();
    }

    int getMin(){
        if(s.empty()) return -1;
        return mini;
    }  
};

int main(){
    return 0;
}