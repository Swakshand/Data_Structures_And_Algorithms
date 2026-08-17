#include<iostream>
using namespace std;
void update(int **p2){
    //p2=p2+1;
    //kuch change hoga kya as compared to the single pointer case?--> NO
    
    //*p2=*p2+1;
    //kuch change hoga kya as compared to the single pointer case?-->YES, the value of p will change
    
    //**p2=**p2+1;
    //kuch change hoga kya as compared to the single pointer case?-->YES, the value of i will change
}
int main(){
    //why the data type of ptr is same as that of the variable? why there is no general data type of pointer?
    //ans-> firtsly, it tells us ki kis type ka data ko point kiya ja raha hai. Second, hume ye pta chal jaiga ki memory level pe kitni bytes ko consider karna hai
    //DOUBLE POINTER:
    int i=5;
    int *p=&i;
    int **p2=&p;  //this is double pointer
    int ***p3=&p2;  //this is a triple pointer
    cout<<endl<<"sab sahi chal raha hai!"<<endl<<endl;
    cout<<"value stored at p: "<<p<<endl;
    cout<<"address of p: "<<&p<<" and "<<&i<<endl;
    cout<<"value stored at *p2, that is address of i: "<<*p2<<endl;
    cout<<"value of i is: "<<*p<<" and "<<**p2<<endl;
    //Functions in double pointer:
    cout<<"before "<<i<<endl;
    cout<<"before "<<p<<endl;
    cout<<"before "<<p2<<endl;
    update(p2);
    cout<<"after "<<i<<endl;
    cout<<"after "<<p<<endl;
    cout<<"after "<<p2<<endl;

    //question:
    int first=8;
    int second=11;
    int *third=&second;
    first=*third;
    *third=*third+2;
    cout<<first<<" "<<second<<endl;
    //question
    int arr[6]={11,21,31};
    int *ptr=arr;
    cout<<ptr[2]<<endl;   //here, the ans will come and it will be 3rd element of array, as ptr[2]=*(ptr+2), as ptr and arr are pointing to the same address
    //question
    // int a[]={11,21,31,41};
    // int *ptr2=a++;
    // cout<<*ptr2<<endl;  //yes you are correct, as we are trying to modify the starting address of the array, which is not possible, as we are trying to modify the entries of the symbol table, so there will be error in this Q)
    //question
    char ch='c';
    char* pointer=&ch;
    ch++;
    cout<<*pointer<<endl;  //v simple, ans will be b.

    char str[]="manisingh";
    char *ptrr=str;
    cout<<str[0]<<" "<<ptrr[0]; //here the output will be 'm m'. interesting Q. ptrr[0]=*(str + 0), ie., m
    return 0;
}
//segmentation fault simply mean that we are reading or writing into an illegal/non-existing memory location.
//more on null pointers: https://www.youtube.com/watch?v=oPScHNQDCkc
//more on void pointers: https://www.youtube.com/watch?v=ij2jrsUmwCI
//more on dangling pointers: https://www.youtube.com/watch?v=qNgV7oAHElk
//more on wild pointers: https://www.youtube.com/watch?v=NMxqA8OG2gE
//https://www.codingninjas.com/codestudio/guided-paths/pointers/content/235645/offering/3168908 more notes