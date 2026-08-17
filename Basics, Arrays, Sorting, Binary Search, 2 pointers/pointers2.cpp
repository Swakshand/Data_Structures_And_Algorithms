#include<iostream>
using namespace std;
//now we talk about functions including pointers
void print(int *pointer){
    cout<<pointer<<endl;
    cout<<*pointer<<endl;
}
void update(int *pointer){
    pointer = pointer + 1;
    cout<<"inside update fn, address stored in pointer is: "<<pointer<<endl;
}
void value_update(int *pointer){
    *pointer=*pointer+4;
}
int getsum(int array[], int n){
    cout<<endl<<"size of array: "<<sizeof(array)<<endl;  //here, we will see that size of array printed here, will be either 4 or 8, but here size of array is 4*5=20. why has it happened??
    //ans-->bcz, in the getsum fn, actual array is not passed, but a pointer to the array is passed. so here, int array[] is not an array, but is a ptr to the actual array. so, the size of pointer is printed, and not the size of array
    //even if we use int *array in place of int array[], we'll get the same output for the above statement. so, entire array is not created in update fn, just a ptr to the array is created. it is explained in more detail in video from 57 mins.

    int sum=0;
    for(int i=0; i<n; i++){
        sum=sum+array[i];
    }
    return sum;
}

int main(){
    int arr[10]={3,6,4,98};  //we declare an array of size 10. so, 40 byte memory has been allocated. also, array ka naam array ke 1st element ke address ko dikhata hai
    cout<<"address of 1st memory block is: "<<arr<<endl;
    cout<<"address of 1st memory block is: "<<&arr[0]<<endl;
    cout<<"address of 2nd memory block is: "<<&arr[1]<<endl;
    cout<<*arr<<endl;  //as arr is the address of 1st element of array, so *arr gives the stored value at that address
    cout<<(*arr)+1<<endl;   //output will be 4(very simple)
    cout<<*(arr+1)<<endl;  //as arr is the address of 1st element of array, so *(arr+1) gives the stored value at the next address, ie,the next integer of the array
    //how the computer evaluates arr[i]? ans: computer evaluates it as *(arr + i)
    //inverse is also true: i[arr]=*(i+arr)  note:this would be perfectly executed and wont give any error.
    int i=3;
    cout<<i[arr]<<endl;   //output will be 98 (very simple). this is same as arr[i]

    //difference b/w pointers and arrays:
    //-->when we use the sizeof() operator on an array of length i and a pointer, we'll see that the size of array is 4i bytes(for an int array), & will be 8 for a ptr.
    int temp[20]={1,2,3,4,5};
    cout<<sizeof(temp)<<endl;
    cout<<sizeof(*temp)<<endl;  //this would
    cout<<sizeof(&temp)<<endl;  //some devices show the size of address as 8 and some show as 4
    int *p=&temp[0];
    cout<<sizeof(p)<<endl;   //some devices show the size of pointer as 8 and some show as 4
    cout<<sizeof(*p)<<endl;
    cout<<sizeof(&p)<<endl;  //we check what is the size of address of pointer p
    //if the size of address is 8, then the size of ptr will also be 8, as ptr stores the value of address in a memory block
    //note, cout<<&arr[0]; cout<<&arr; cout<<arr; all these are one and the same. all these show the same addresses.
    //-->2nd diff is that both array and its ptr will have different addresses
    cout<<p<<endl;
    cout<<temp<<endl;  //these 2(line 29 and 30) will give the same output. 
    cout<<&p<<endl;

    //we can't change the values stored in the symbol table. name of the array & its address is already mapped in the ST and we cant change it. so, if an array is already created, we cant reassign its address, ie, we cant modify the entries of the symbol table.
    // temp=temp+1; //this would give error due to above reason 
    p=p+1;
    cout<<p<<endl;

    //character arrays:
    //the last element of any char array is always a null character
    int array[5]={1,2,3,4,5};
    char ch[6]="abcde";
    cout<<array<<endl;  //in an int array, when we cout the name of the array, address of 1st element of that array is printed
    cout<<ch<<endl;  //but in a char array, when we cout the name of the array, then the entire array is printed. so, cout behaves differently here
    char *c=&ch[0];
    cout<<*c<<endl;
    cout<<&c<<endl; 
    cout<<c<<endl;
    cout<<&ch[0]<<endl;  //the above 2 statements, ie, cout of pointer c and cout &ch[0], will not give the address of char array, rathar, it will print the entire array, as cout is differently implemented for char arrays.
    cout<<&ch[2]<<endl;  //see the output of this, quite interesting.
    //as soon as the complier finds the null char at the end of the array, it stops printing the array and exits. what will happen if a null char is not found at the end of the array? eg:
    char ar = 'z';
    char *pt=&ar;
    cout<<pt<<endl;  //funny output here, must check
    //after printing z in the above case, the compiler got a few more chars after z, and it printed them also(as size of array was not specified), and then it got a null char, and then only it stopped printing
    // char *c="abcd"; //never ever do this thing anytime anywhere. reason is explained in the video @45 mins

    //functions
    int value=6;
    int *pointer=&value;
    //print(pointer);
    
    cout<<"before "<<pointer<<endl;
    update(pointer);
    cout<<"after "<<pointer<<endl;  //we saw here that the address of pointer remined the same, and didn't get updated. the ans is hidden in pass by value concept. explained in video @50 min
    
    cout<<"before value "<<*pointer<<endl;
    value_update(pointer);
    cout<<"after value "<<*pointer<<endl;  //we saw here that the address of pointer remined the same, and didn't get updated. the ans is hidden in pass by value concept. explained in video @50 min
    //we saw here that the value stored in the ptr got updated. almost same reason, which is explained in the video @53 min

    int aray[6]={1,2,3,4,5,6};
    cout<<"their sum is: "<<getsum(aray,6)<<endl;
    //what are the benefits of passing just a ptr to the array in a function and not the entire array?
    //ans: 1st, space is reduced
    //also, it enables us to pass a part of the array, and not the complete array in the fn, for eg:
    cout<<"partial sum is: "<<getsum(arr+3,6)<<endl;  //so, by using this array & ptr in a fn concept, we can pass a specific part as a parameter, which wouldn't have been possible if we passed entire array in the fn.
    return 0;
}