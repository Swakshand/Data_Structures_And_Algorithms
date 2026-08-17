#include<iostream>
//ab object is an entity that has some property and some behaviour, and object is an instance of class
//#include "Hero.cpp"  //we type this to include a class named Hero that is defined in some other folder
using namespace std;
class hero{  // a class of type hero is made
    //some user defined properties of class are:
    public:
    // char name[100];
    char *name;  //both lines mean the same
    char level;
    private:
    int age;
    int health;

    hero(){  //we make our own constructor fn for class hero
        cout<<"simple constructor function called"<<endl;
        name=new char[100];
    }
    //parameterized constructor( a constructor with some parameters)
    hero(int health, char level){
        //health=health;  //we cant do this, because of variable scoping concept
        this->health=health;  //this is the correct way to store the value of input health into the health property of the object h1
        this->level=level;
    } //there can be multiple constructors present in the code, simple, parametricized, copy ,etc.
    //note-->current object ka address "this" keyword me store hota hai. so, "this" acts as a pointer to current object
    //so, &h1 and this will give the same value of address
    
    //we can also write our own copy constructor, as:
    hero(hero& temp){   //without writing & after hero, an error will be shown. reason is explaines @55 mins
        cout<<"copy constructor called"<<endl;
        this->health=temp.health;
        this->level=temp.level;   //there will be a dot and not an arrow, as temp is statistically allocated
    }
    void print(){
        cout<<"health: "<<this->health<<endl;  //health ko access kr sakte hain inside class only, as it is a private access mod.
        cout<<"level: "<<this->level<<endl;
    }
    //getter and setter functions:
    int gethealth(){
        return health;
    }  //so, this is a getter fn, as it returns health.
     int getlevel(){
        return level;
    }
    void sethealth(int h, char pswd){
        if(pswd){
            health=h;
        }
        else{
            health=h/2;
        }
    }  //this is a setter fn, as it sets the value of health to h. there can also be some conditions in the setter fns.
    void setlevel(int k){
        level=k;
    }
    void setname(char name[]){
        strcpy(this->name, name)
    }
};
int main(){
    //linked list is a type of linear data structure, formed by collection of nodes(see what are nodes)
    //what is OOP?
    //class is a user defined data type, and objects are instances of class, ie, entities that have some behaviour and properties.
    //now, we make an object h1 of class hero:
    cout<<"hello"<<endl;
    hero h1;  //<--this is static allocation of object
    cout<<"hello"<<endl;
    //cout<<"size of object: "<<sizeof(h1)<<endl;  //here the size of h1 will be 4, as class is of int data type, and its size is 4
    //now if the class was empty, then the size of the object would be 1 byte, just for the reasons to track it & identification, etc.
    h1.age=34;
    h1.level='b';  //we assign values to the diff. properties
    cout<<"age is: "<<h1.age<<endl;  // now, we want tp see the age of hero named h1.
    cout<<"level is: "<<h1.level<<endl;  // now, we want tp see the level of hero named h1.
    //now, if we try to print the above 2 lines, error will be shown. we talk about access modifiers. there are three types of it: 1)public, 2)private, 3)protected
    //by default, class ke andar access modifier private wala laga hota hai
    //public: ke niche jitne bhi data members ya properties hote hain, unhe hm kahi bhi access kr skte hain, class ke andar ya class ke bahar kahi bhi
    cout<<"level of hero h1 is: "<<h1.getlevel<<endl;  //we can access the level of h1(a private property) indirectly, by using the setter and getter fn defined above
    h1.sethealth(8);
    h1.setlevel('E');
    cout<<"health of hero h1 is: "<<h1.gethealth<<endl;  //we can access the health of h1(a private property) indirectly, by using the setter and getter fn defined above
    //carefully listen to the BTS explanation from video 46 @27 minutes
    cout<<"size of hero h1: "<<sizeof(h1)<<endl;  //carefully look at the result of this statement. quite surprising
    //HW: read about padding and greedy alignment
    h1.print();

    //we have also talked about dynamic allocation in stacks and heaps. now we dynamically make an object named b:
    hero *b=new hero(11, 'C');
    b->setlevel('A');
    b->sethealth(6);
    cout<<"level is: "<<(*b).level<<endl;
    cout<<"health is: "<<(*b).gethealth<<endl;   //this is how we print properties of a class object in dynamic allocation
    cout<<"level is: "<<b->level<<endl;
    cout<<"health is: "<<b->gethealth<<endl;  //this is another way
    b->print();
    //see the BTS part-2 for constructors from video 46 @36 minutes. read more about constructor fns. and default constructor
    //whether we call statically or dynamically, same constructor fn will get called, and only once
    //now, when we mke our own constructor fn, the default constructor automatically gets erased

    hero temp(22, 'B');
    temp.print();
    //now, the third type of constructor is copy constructor(at object creation time):
    hero suresh;
    suresh.sethealth(70);
    suresh.setlevel('C');
    suresh.print();
    //hero suresh(70, 'C');  //we can also write this directly in one line using parametric constructors.
    hero R(suresh);  //here, we copied all the properties of suresh to R. this is called copy constructor
    // R.health=suresh.health;
    // R.level=suresh.level;  these 2 lines are the meaning of hero R(suresh);
    R.print();

    //SHALLOW AND DEEP COPY: default copy constructor jo hota hai wo shallow copy karta hai
    hero hero1;
    hero1.sethealth(12);
    hero1.setlevel('D')
    char name[7]="babbar";
    hero.setname(name);
    hero1.print();   //a very imp concept of shallow copy will be displayed here.
    return 0; }

    //difference between encapsulation and abstraction best article:
    // https://stackoverflow.com/questions/742341/difference-between-abstraction-and-encapsulation
