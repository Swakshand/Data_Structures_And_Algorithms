#include<iostream>
#include<vector>
#include<string>
using namespace std;
//here, there is no need to pass the length of char array
int get_length(char name[]){ //a fn to get the length of a string
    int count=0;
    for(int i=0; name[i] != '\0'; i++){
        count++;
    }
    return count;
}

void reverse(char array[]){ //a fn to reverse a string.
    int n=get_length(array);
    int i=0, j=n-1;
    while(i<j){
        swap(array[i], array[j]);
        i++;
        j--;
    }
    cout<<array<<endl;
}

bool checkpalindrome(string s){ //this fn. is case sensitive
    int n=s.size();
    int i=0;
    int j=n-1;
    while(i<j){
        if(s[i]!=s[j]){
            return false;
        }
        else{
            i+=1;
            j-=1;
        }
    }
    return true;
}
int main(){
    string s="malayalam rocks!";
    cout<<s.size()<<endl; //to calc the size of a string.
    cout<<s.length()<<endl; //to calc the size of a string.
    cout<<s[1]<<endl;  //to obtain the random access of an element of a string
    cout<<checkpalindrome(s)<<endl;
    //strings in c++ are like 1D char arrays.
    char name[20]; //this is a character array of size 10
    // null character('\0') is a character whose ascii val. is 0. It is used as a terminator of char arrays. so, the last element of a char array is a null char
    //how to take i/p in a char array:
    cout<<"enter your name: ";
    cin>>name;
    //name[3]='\0'; //in this case, only 1st 3 elements of the array will be printed
    //How to output? o/p mein, tab tak arr ke values print honge, jab tak null char nhi aa jata
    cout<<"your name is: "<<endl;
    cout<<name<<endl;
    //VVI note: cin stops execution when it sees space(" "), tab("\t"), newline char/enter("\n"). so, in the above code, if i give input 'mani singh', the output will only be 'mani'
    //so, if we want that cin does not stop execution in the above condition, then we will use cin.getline() function:
    string str = "my name is khan";
    int length = str.length();
    // cin.getline(str, length);
    cout<<"length of name: "<<get_length(name)<<endl;
    reverse(name);

    //std::string stores its data internally in form of a null-terminated C-string, but in normal usage, doesn't allow you to access the null terminator
    string str="ma\0ni";  //it will consider only ma.
    cout<<str<<endl;
    str.push_back('s');  //pushing and pop into string
    cout<<str<<endl;
    str.pop_back();
    cout<<str<<endl;
    //more about strings: https://cplusplus.com/reference/string/string/
    
    //more inbuilt functions of char array:
    //int len = strlen(name of char array); //to find the length of char array.
    //strcmp(s1, s2); //if we want to compare whether 2 strings s1 and s2 are equal or not. this will give =0 when both are equal, and !=0 when both are not equal;
    //strcpy(dest, src) //if we want to copy from src string to dest string.
    return 0;
}



//this is ans of Q) https://www.codingninjas.com/codestudio/problems/check-if-the-string-is-a-palindrome_1062633 , written by me;
//i think code is perfectly alright acc to me on doing dry run, but doesnt give the correct output
bool issymbol(char ch){
    if((ch>=' ' and ch<='/') or (ch>=':' and ch<='@')){
        return true;
    }
    else{
        return false;
    }
}
char tolower(char ch){
    if(ch>='a' and ch<='z'){
        return ch;
    }
    if(ch>='A' and ch<='Z'){
        return (ch+32);
    }
    return ch;
}
bool checkPalindrome(string s){
    int i=0;
    int j=s.size()-1;
    while(i<j){
        if(issymbol(s[i])){
            i+=1;
        }
        if(issymbol(s[j])){
            j-=1;
        }
        if(tolower(s[i])!=tolower(s[j])){
            return false;
        }
        else{
            i+=1;
            j-=1;
        }
    }
    return true;
}

//leetcode question 186: works perfectly alright
#include<iostream>
using namespace std;
int main(){
    char array[100] = {'m','y',' ','n','a','m','e',' ','i','s',' ','m','a','n','i'};
    int n=15; //we assume that the size of array is n
    for(int i=n-1; i>=0; i--){
        if(array[i]==' '){
            array[i]='\0';
            for(int j=i+1; (j<n and array[j]!='\0'); j++){
                cout<<array[j];
            }
            cout<<" ";
        }
    }
    for(int i=0; array[i]!='\0'; i++){
        cout<<array[i];
    }
    return 0; }


//**********************tough**************************
//solution to question: Given a string str. The task is to find the maximum occurring character in the string str. If more than one character occurs the maximum number of time then print the lexicographically smaller character
class Solution{
    private:
    bool islower(char ch){
        if(ch>='a' and ch<='z'){
            return 1;
        }
        return 0;
    }
    bool isupper(char ch){
        if(ch>='A' and ch<='Z'){
            return 1;
        }
        return 0;
    }
    
    public:
    char getMaxOccuringChar(string str){
        int arr[26];
        for(int i=0; i<26; i++){
            arr[i]=0;
        }
        int num=0, n=str.size();
        for(int i=0; i<n; i++){
            if(islower(str[i])){
                num=str[i]-'a';
                arr[num]+=1;
            }
            if(isupper(str[i])){
                num=str[i]-'A';
                arr[num]+=1;
            }
        }
        int max=arr[0];
        int min_index=0;
        for(int i=0; i<26; i++){
            if(arr[i]>max){
                max=arr[i];
                min_index=i;
            }
        }
        char maxelement=min_index + 'a';
        return maxelement;
    }
};

//ans of Q) https://leetcode.com/problems/remove-all-occurrences-of-a-substring/submissions/958117467/ ,
//Given two strings s and part, perform the following operation on s until all occurrences of the substring part are removed
string removeOccurrences(string s, string part){
    int n=s.length();
    int m=part.length();
    while(n!=0 and (s.find(part)>=0 and s.find(part)<n)){
        int index=s.find(part);
        s.erase(index, m);
        n=s.length();
    }
    return s;
}  //easy

//my code of Q)Given two strings s1 and s2, return true if s2 contains a permutation of s1, or false otherwise.
    bool checkInclusion(string s1, string s2){
        int n=s1.size();
        int m=s2.size();
        if(n>m){
            return false;
        }
        for(int i=0; i<=m-n; i++){
            int cccc=0;
            for(int j=i; j<i+n; j++){
                if((s2.find(s1[cccc]) >= i) and (s2.find(s1[cccc]) < i+n)){
                    cccc+=1;
                    if(cccc==n){
                        return true;
                    }
                }
                else{
                    break;
                }
            }
        }
        return false; } //this is a logically correct code, but it passed only 83/108 test cases

bool isequal(int arr1[], int arr2[]){
	for(int i=0; i<26; i++){
		if(arr1[i] != arr2[i]){
			return 0;
		}
	}
	return 1;
}
bool checkInclusion(string s1, string s2){
    int n=s1.size();
    int m=s2.size();
	int index=0, num=0;
    if(n>m){
        return false;
    }
    int arr1[26];
	for(int i=0; i<26; i++){
		arr1[i]=0;
	}
    for(int i=0; i<n; i++){ 
        index=s1[i]-'a';
        arr1[index]=arr1[index]+1;
    }
    int arr2[26];
	for(int i=0; i<26; i++){
		arr2[i]=0;
	}
    for(int i=0; i<n; i++){
        num=s2[i]-'a';
        arr2[num]=arr2[num]+1;
    }
    if(isequal(arr1, arr2)){
        return 1;
    }
    for(int i=1; i<=(m-n); i++){
		arr2[(s2[i-1] - 'a')]-=1;
        arr2[(s2[i-1+n] - 'a')]+=1;
        if(isequal(arr1, arr2)){
            return 1;
        }
    }
    return 0;
}  //but this code was accepted and better than 92% of solutions.
//note --> In order to generate all the possible pairings, we make use of a function permute(string_1, string_2, current_index). This function creates all the possible permutations of the short string s1

//Q) https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/ , remove all adjescent duplicates from a string
    string removeDuplicates(string s){
        int n=s.size();
        bool check=0;
        while(n>1){
            check=0;
            for(int i=0; i<n-1; i++){
                if(s[i]==s[i+1]){
                    s.erase(i, 2);
                    n=s.size();
                    i=i/2; //a little bit of optimization
                    check=1;
                    break;
                }
            }
            if(check==0){
                return s;
            }
        }
        return s;
    }  //this code gives absolutely correct output, but gives TLE on running

//Leetcode Q) 443. String Compression: https://leetcode.com/problems/string-compression/description/
    int compress(vector<char> chars){
        int n=chars.size();
        string s="";
        int count=0;
        int num=0;
        chars.push_back('!');
        for(int i=0; i<n; i++){
            if(chars[i]==chars[i+1]){
                count+=1;
            }
            else{
                if(count==0){
                    s.push_back(chars[i]);
                }
                else{
                    s.push_back(chars[i]);
                    num=count+1;
                    string str = to_string(num);
                    s.append(str);
                    count=0;
                }
            }
        }
        chars.clear();
        for(int i=0; i<s.size(); i++){
            chars.push_back(s[i]);
        }
        return chars.size();
    } //code written by me, accepted and beats 92% of submissions

//the code that was provided in the video, was faster than 100% of solutions
int compress(vector<char> chars){
    int i=0, ansindex=0;
    int n=chars.size();
    while(i<n){
        int j=i+1;
        while(j<n and chars[i]==chars[j]){
            j++;
        }
        chars[ansindex++] = chars[i];
        int count=j-i;
        if(count>1){
            string cnt = to_string(count);
            for(char ch:cnt){
                chars[ansindex++]=ch;
            }
        }
        i=j;
    }
    return ansindex;
}

//leetcode Q) 1047: Remove All Adjacent Duplicates In String. https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/
string removeDuplicates(string s){
    int i=0, j=0, n=s.size();
    for(int k=0; k<n-1; k++){
        if(s[k]==s[k+1]){
            i=k;
            j=k+1;
            while(n>1 and (i>=0 and i<n) and (j>=0 and j<n)){
                if(s[i]==s[j]){
                    s.erase(i, 2);
                    i-=1;
                    j-=1;
                    n=s.size();
                }
            }
            k=j;
        }
    }
    return s;
} //this code gives correct outputs, but gives TLE(crying emoji here)