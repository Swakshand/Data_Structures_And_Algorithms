#include<iostream>
using namespace std;
int main(){
    //and->'&; , or-> '|' , not-> '~' , XOR-> '^' ; all these 4 are primary operations and work only on bit level
    //every integer occupies 32 bits. so, 2 is written as 0000....0010. so, ~2 will be 1111....1101.
    //to find out not of any binary no., first we need to know how to find the 1s & 2s complement of a binary no.
    //if 1st number of the 1s complement of a binary representation is 1, then not of that no. is a -ve number
    //1s complement: simply replace 0 with 1 and 1 with 0. 2s complement: add 1 to 1s complement.
    //eg: no. is: 101011. its 1s complement is 010100. and its 2s complement is 010101.
    //to find ~ of a number, see video https://www.youtube.com/watch?v=__-OEo6CHQ8 .eg: ~2 is -3.
    //Bitwise Complement(ie, not) of Any Number N is -(N+1)
 
    //left shift(x << y): means x ko y times left shift kr do, and right shift(x >> y)
    // hum kisi bhi +ve no. ko left shift ya right shift kr rahe hain, to padding hamesha 0 se hota hai, means naya no. jo add hoga wo hamesha 0 hi hoga
    //but in -ve numbers, padding is compiler dependent, ie, we cant tell
    
    //note, i=i+1 can also be written as i++. i++ is post increment operator, and ++i is pre-increment operator. Similarly, i-- is post decrement & --i is pre decrement operator.
    //we use continue statement in for loop to skip iterations or part of iterations. Mtlb, continue ke neeche wala part execute nhi hoga in code
    
    //now we discuss about switch statement: switch statement is used to eliminate multiple if-else statements. it makes the code more efficient. eg:
    int num=1;
    //int num=4;
    char ch = '1';
    cout<<endl;
    switch(num){  //we can only use int and char as an argument of switch fn, we cant use float, bool, string here
        case 1: cout<<"first"<<endl;
                cout<<"first again"<<endl;
                // continue;  //not valid
                //break;  //writing break after every case is not compulsory. But if we'll not write break, then everything after that will be executed, unless we get out of the fn, or till there is an another break written
        case 2: cout<<"second"<<endl;
                break;
        case 3: cout<<"third"<<endl;
                break;
        default: cout<<"default case"<<endl;  //note: writing default case is not mandatory. if default case is not written, nothing(just a blank) will be printed
    }
    //we can also use multiple switch statements inside another. eg:
    switch(ch){
        case 1: cout<<"hello"<<endl;
                break;
        case '1': switch (num){
                      case 1: cout<<"the value of num is: "<<num<<endl;
                      break;
                  }
                  break;
        default: cout<<"tmkoc rocks!"<<endl;
    }
    //hence, switch and if-else ladder are interconvertible to each other
    
    //use of continue inside switch statements is not valid. but why??
    // Q) there is a switch statement inside an infinite while loop, and we have to get out of the entire loop. what will we use? ans--> we have to use the exit() fn. inside the switch case
    //more on exit() fn: https://www.youtube.com/redirect?event=video_description&redir_token=QUFFLUhqbWRWRzg5cVQwaVRCTzYwZjRtSXltU293ZVVMQXxBQ3Jtc0tuc0ZNTFhEdGRjYV8wSE5tQVJpejVfUVhHR2IzckxZdm5HdTIxRHNONFVDd19EYVdFRnVTVzFBbm5ZejdSajBCTVBRYlVEcnA4WkVxOFZfak5kSFFHY3NDM191bVE1R1hzWjlvZXk2VUdocHlud05wTQ&q=https%3A%2F%2Fwww.cplusplus.com%2Freference%2Fcstdlib%2Fexit%2F&v=s7gUg-aAbEY  see code in this video
    //exit() fn. terminates the program immediately; can be called from anywhere; requires #include<cstdlib>; use EXIT_SUCCESS constant to indicate success, and EXIT_FAILURE for vice versa
    //we have to pass an int from 0-255 in exit(), to pass an info back to the caliing environment
    //if we want to terminate our program at any pt.,we have to use exit() fn only, as return will not terminate the program unless it is called in main() fn
    
    //Q) how many note of 100, 50, 20, 1 will be there in Rs. 1330?
    int number=1330;
    switch(number){
        case 1330: cout<<number/100<<endl;
            number=number-((number/100)*100);
        case 133: cout<<number/50<<endl;
            number=number-((number/50)*50);
        case 13: cout<<number/20<<endl;
            number=number-((number/20)*20);
        case 1: cout<<number/1<<endl;
            number=number-((number/1)*1);
    }
    return 0;
}