#include<bits/stdc++.h>
using namespace std;

//Q)delete middle element from stack:
//https://www.codingninjas.com/studio/problems/delete-middle-element-from-stack_985246?leftPanelTab=1&campaign=Lovebabbarcodestudio
//approach 1: using extra space like stack or vector.
void deleteMiddle(stack<int> &inputStack, int N){
   stack<int> s;
   if((N+1)&1 == 1){
      for(int i=0; i<=((N+1)/2); i++){
         s.push(inputStack.top());
         inputStack.pop();
      }
      s.pop();
      for(int i=0; i<((N+1)/2); i++){
         inputStack.push(s.top());
         s.pop();
      }
   }
   else{
      for(int i=0; i<((N+1)/2); i++){
         s.push(inputStack.top());
         inputStack.pop();
      }
      s.pop();
      for(int i=0; i<((N+1)/2)-1; i++){
         inputStack.push(s.top());
         s.pop();
      }
   }
} //code written by me, better than 12%, not optimal approach

//approach 2: using recursion:
void solve(stack<int>&inputStack, int count, int size){
    if(count == size/2){ //base case
        inputStack.pop();
        return ;
    }
    int num = inputStack.top();
    inputStack.pop();
	//RECURSIVE CALL
    solve(inputStack, count+1, size);
    inputStack.push(num);
}
void deleteMiddle(stack<int>&inputStack, int N){
  	int count = 0;
    solve(inputStack, count, N);
} //solution provided in video

//*******************interesting**********************
//Q) valid parentheses
//https://www.codingninjas.com/studio/problems/valid-parenthesis_795104?topList=love-babbar-dsa-sheet-problems&leftPanelTab=1&campaign=Lovebabbarcodestudio
//approach 1:
bool isValidParenthesis(string expression){
    stack<char> s;
    for(int i=0; i<expression.length(); i++){
        char ch=expression[i];
        if(ch=='(' || ch=='{' || ch=='[') s.push(ch);
        else{
            if(!s.empty()){
                char top=s.top();
                if((ch==')' && top=='(') || (ch=='}' && top=='{') || (ch==']' && top=='[') ) s.pop();
                else return false;
            }
            else return false;
        }  
    }
    if(s.empty()) return true;
    else return false;
} //solution provided in video. TC: O(N) and SC: O(N)

//approach 2: almost same approach
bool isValidParenthesis(string s){
    stack<char> st;
    int len = s.length();
    for(int i=0; i<len; i++){
        if(s[i]=='(' or s[i]=='[' or s[i]=='{') st.push(s[i]);
        else{
            if(s[i] == ')'){
                if(st.empty() or st.top() != '(') return false;
                st.pop();
            }
            else if(s[i] == ']'){
                if(st.empty() or st.top() != '[') return false;
                st.pop();
            }
            else{
                if(st.empty() or st.top() != '{') return false;
                st.pop();
            }
        }
    }
    return true;
}

//********************must try*********************
//Q) reverse stack using recursion(coding ninjas):
void insertatbottom(stack<int>& myStack, int x){
    if(myStack.empty()){
        myStack.push(x);
        return;
    }
    int top=myStack.top();
    myStack.pop();
    insertatbottom(myStack, x);
    myStack.push(top);
}
void reverseStack(stack<int> &stack){
    if(stack.empty()){
        return;
    }
    int top=stack.top();
    stack.pop();
    reverseStack(stack);
    insertatbottom(stack, top);
} //Tc: O(N^2) and SC: homework

//********************must solve**********************
//Q) sort a stack in descending order:
//https://www.codingninjas.com/studio/problems/sort-a-stack_985275?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0%3Fsource%3Dyoutube&campaign=Lovebabbarcodestudio
void insert_at_correct_position(stack<int> &stack, int x){
	if(stack.empty()){
		stack.push(x);
		return;
	}
	if(x >= stack.top()){
		stack.push(x);
		return;
	}
	vector<int> v;
	while((x < stack.top()) and (stack.empty()==false)){
		v.push_back(stack.top());
		stack.pop();
	}
	stack.push(x);
	for(int i=v.size()-1; i>=0; i--){
		stack.push(v[i]);
	}
}
void sortStack(stack<int> &stack){
	if(stack.empty()){
		return;
	}
	int top=stack.top();
	stack.pop();
	sortStack(stack);
	insert_at_correct_position(stack, top);
} //this code is logically acc. to me, but gave runtime error

void insert_at_correct_position(stack<int> &stack, int x){
	if((stack.empty()) || (x > stack.top())){
		stack.push(x);
		return;
	}
	int num=stack.top();
	stack.pop();
	insert_at_correct_position(stack, x);
	stack.push(num);
}
void sortStack(stack<int> &stack){
	if(stack.empty()){
		return;
	}
	int top=stack.top();
	stack.pop();
	sortStack(stack);
	insert_at_correct_position(stack, top);
} //solution provided in the video, v. simple
//TC of above solution: O(N^2), where N is the number of elements in the stack. 
//In the worst case for every sortStack(), sortedInsert() is called for ‘N’ times recursively for putting element to the right place
//Space Complexity: O(N), where N is the number of elements in the stack.


//Redundant Brackets:
//https://www.naukri.com/code360/problems/redundant-brackets_975473?leftPanelTab=0%3Fsource%3Dyoutube&campaign=Lovebabbarcodestudio
//approach 1:
bool findRedundantBrackets(string &s){
    stack<char> st;
    int len = s.length();
    for(int i=0; i<len; i++){
        if(s[i]=='(' or s[i]=='+' or s[i]=='-' or s[i]=='*' or s[i]=='/') st.push(s[i]);
        else{
            if(s[i]==')'){
                if(st.top()=='(') return true;
                else{
                    while(st.top()=='+' or st.top()=='-' or st.top()=='*' or st.top()=='/') st.pop();
                    // simply while(st.top() != '(') st.pop();
                    st.pop();
                }
            }
        }
    }
    return false;
}

vector<int> nextPermutation(vector<int> &permutation, int n){
    bool check=0;
    int index=0, i=-1, smallest_max=INT32_MAX;
    for(i=n-1; i>=1; i--){
        if(permutation[i-1] < permutation[i]){
            check=1;
            break;
        }
    }
    if(check==0){
        reverse(permutation.begin(), permutation.end());
        return permutation;
    }
    for(int j=i; j<n; j++){
        if(permutation[j] > permutation[i-1]){
            smallest_max=permutation[j];
            index=j;
        }
    }
    swap(permutation[i-1], permutation[index]);
    sort(permutation.begin()+i, permutation.end());
    return permutation;
}

//Q)Min no. of brackets reversal
//https://www.codingninjas.com/studio/problems/minimum-cost-to-make-string-valid_1115770?leftPanelTab=0%3Fsource%3Dyoutube&campaign=Lovebabbarcodestudio
#include<bits/stdc++.h>
int findMinimumCost(string str){
  int len = str.length();
  if(len==0 or (len%2)==1) return -1;
  stack<char> s;
  for(int i=0; i<len; i++){
    if(str[i]=='{') s.push(str[i]);
    else{
      if(!s.empty() and s.top()=='{') s.pop();
      else s.push(str[i]);
    }
  }
  int opencount=0, closecount=0;
  while(!s.empty()){
    if(s.top()=='{') opencount++;
    else closecount++;
    s.pop();
  }
  if(opencount%2==0) return ((opencount+closecount)/2);
  return (((opencount-1)/2) + ((closecount-1)/2) + 2);
} //Better than 100%

int main(){
   return 0;
}