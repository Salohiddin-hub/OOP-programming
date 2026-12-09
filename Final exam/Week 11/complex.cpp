/*
Problem (Complex Number Operator Overloading):
Create a class named Complex (real and imag — double, private):
- Write Default and Parameterized constructors.
- Overload the + operator: (a + bi) + (c + di) = (a + c) + (b + d)i.
- Overload the == operator (bool operator==(const Complex &c) const): return true if the two complex numbers are equal, otherwise return false.
- Write the void display() const method.
*/
#include <iostream>
using namespace std;
class Complex
{
    private:
    double real, imaginary;
    public:
    Complex()
    {
        real=0;
        imaginary=0;
    };
    Complex(double re, double im)
    {
        real=re;
        imaginary=im;
    }
    Complex operator+(const Complex &obj) const
    {
        Complex result;

        result.real=this->real + obj.real;
        result.imaginary=this->imaginary+obj.imaginary;
        return result;
    }
    bool operator ==(const Complex &c) const
    {
        return (this-> real == c.real && this -> imaginary == c.imaginary);

    }
    void display() const
    {
        cout<<real<<"+"<<imaginary<<"i"<<endl;
    }
};
int main()
{   
    Complex s1(5,6), s2(5,6);
    Complex r;
    r=s1+s2;
    
    cout<<"Result: ";
    r.display();
    if (s1==s2)
    {
        cout<<"s1 and s2 are equal"<<endl;
    }
    else
    {
        cout<<"s1 and s2 are not equal"<<endl;
    }
}