//there is a thing inside a memory called symbol table (a symbol table is an imp. data str. created and maintained by the compiler in order to keep track of semantics variables ie, it stores info. about the scope & binding info. about names, info. about instances of various entities such as variable & function names, classes, objects, etc.)
#include<iostream>
using namespace std;
int main(){
    int num=5;
    cout<<num<<endl;
    //address of opeator --> '&'. tells the address at which value of any variable is stored 
    cout<<"address of num is: "<<&num<<endl;  //so, address is in hexadecimal format.
    //kabhi bhi kisi pointer to sirf declare krke nhi chorna hai, usko req. address assiggn kr do, nahi to us ptr ko 0 se initialize kr do. otherwise wo ptr koi garbage value de dega
    //so, both, the variable and the ptr points to the same value(vaue that is stored in the variable)
    int *p = &num;  //p is a ptr to int. alw remember, variable and ptr ka data type same hona chahiye. thats why here, num and p both are of int data type.
    cout<<p<<endl;  //this would give us the address of num.
    cout<<*p<<endl;  //"*" is called dereference operator.
    //'*p' means value at address pointed by p.
    //here, both num & *p points to same value(ie 5). so if we mofify num to 6, then the vaue of *p will also become 6.
    cout<<"size of integer is: "<<sizeof(num)<<endl;
    cout<<"size of pointer is: "<<sizeof(p)<<endl;   //in majority cases, we will get the sizeof ptr as 8 (depends from system to system)
    //note: pointer kisi bhi data type ke variable ko point kar raha ho(like int, char, bool, float, double, etc.), uska size same hoga hamesha(mostly 8 bytes), because end of the day ptr sirf address hi store kr rha hai.
    int i=10;
    // int *ptr=&i;
    int *ptr = 0;
    ptr=&i;  //now, the pointer points to the address of i, and not to the null value.

    int number = 20;
    int *q=&number;
    int a = *q;
    a=a+5;  //here also, the value of a becomes 25, but the value of number still remains 20, as the copy of the value stored at pointer q is passed to a.
    //but, if we do the following operation, then the value of number will change from 20 to 21:
    cout<<"before "<<number<<endl;
    (*q)++;
    cout<<*q<<endl;
    cout<<"after "<<number<<endl;

    //copying a pointer(ie, 2 pointers point to the same variable's value):
    int *r=q;  //a new ptr r also contains the same address as that of q, and now both point to number
    cout<<r<< " and "<<q<<endl;   //so, output of both will be same
    cout<<*r<< " and "<<*q<<endl;   //so, output of both will be same

    //imp concept
    int n=1;
    int *t=&n;
    cout<<(*t)++<<endl;  //even if we have written *t++, ie without brackets, we still would got 1.
    cout<<n<<" and "<<*t<<endl;  //now we get the output as 2
    //suppose that the address of n is 100. so, t=100. now, if we print t=t+1, then the value of t will not be 101, but the value will become 104, as the integer occupies 4 bites. so, the space between 100 and 103 is occupied by the integer 1.. similarly, if n was of double datatype, then the value of t would have become 108
    //so, in this case, on incrementing t by 1, it would go on to point the next integer available.
    cout<<"before value of t: "<<t<<endl;
    t=t+1;
    cout<<"after value of t: "<<t<<endl;
    return 0;
}