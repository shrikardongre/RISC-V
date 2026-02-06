#include<iostream>
#include<cmath>
#include<string>
#include<vector> 

//Global variables .
const double pi = std::acos(-1.00) ;

// Abstract Base class .
class Object {
    public :
    virtual ~Object()=default;
    // Pure virtual functions
    virtual void objectinfo() = 0; 
    virtual void compute()=0;
};

// Object specific classes .

class Circle : public Object {
    double radius ;

    public :
    Circle (double _radius){
        this->radius=_radius;
    }
    void objectinfo() {
        std::cout<< "A circle has a radius."<<std::endl;
    }
    void compute(){
        std::cout<<"Circumference : "<<2*pi*radius<<std::endl;
        std::cout<<"Area : "<<pi*radius*radius<<std::endl;
    }
};

class Square : public Object {
    double length;

    public :
        Square (double _length){
        this->length= _length;
    }
    void objectinfo() {
        std:: cout<< "A square has four sides that are of equal length."<<std::endl;
    }
    void compute(){
        std::cout<<"Area : "<<length*length<<std::endl;
        std::cout<<"Perimeter : " << 4*length<<std::endl;
    }
};

class Rectangle : public Object {
    double length,breadth;

    public :
        Rectangle (double _length, double _breadth){
        this->length= _length;
        this->breadth= _breadth;
    }
    void objectinfo() {
        std:: cout<< "A rectangle has 4 sides broken into 2 side pairs of equal length and are parallel."<<std::endl;
    }    
        void compute(){
        std::cout<<"Area : "<<length*breadth<<std::endl;
        std::cout<<"Perimeter : " << 2*(length+breadth)<<std::endl;
    }
};

// More objects can be added as follows 

/*
class Triangle : public Object {
    double side1,side2,side3 ...
}
*/

Object* createobject(std::string& type, std::vector<double> &values){
    if(type=="Circle" || type=="circle"){
        if(values.size()>1){
            return nullptr;
        }
        else if(values.size()==1){
          return new Circle(values[0]);
        }
        return new Circle(0);
    }

    if(type=="Rectangle" || type=="rectangle"){
       if(values.size()> 2 || (!values.empty()&& values.size()<2)){
            return nullptr;
       }
       else if (values.size()==2) {
            return new Rectangle(values[0],values[1]);
       }
       return new Rectangle(0,0);
    }

    if(type=="Square" || type=="square"){
       if(values.size()>1){
            return nullptr;
        }
       else if(values.size()==1){
          return new Square(values[0]);
        }
        return new Square(0);
    }   

    return nullptr;
}

int main (int argc, char* argv[]){

    //Usage Condition.
    if(argc<2){
        std::cerr<<" Usage: ./describe_object <object> [dimensions] " <<std::endl;
        return 1;
    }

    std::string type = argv[1] ;
    std::vector<double> values ;
     
    if (argc >2){
        for(int i=2;i<argc;i++){
            values.push_back(std::stod(argv[i]));
        }
    }
    
    Object* obj= createobject(type,values) ;
    
    // To check if the object was successfully created . 
    if(obj==nullptr){
        std::cerr<<"Invalid Type or Number of dimensions"<<std::endl;
        return 1;
    }

    obj->objectinfo();
    if(!values.empty()){
        obj->compute();
    }

    delete obj ;
    return 0;
}


