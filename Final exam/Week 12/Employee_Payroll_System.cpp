/* Employee (Abstract Base Class):
- protected: string name;
- Parameterized constructor: Employee(string n)
- Pure virtual function: virtual double calculateSalary() const = 0;
- Virtual function: virtual void display() const — displays the employee's name.

FullTimeEmployee (Publicly inherits from Employee):
- private: double monthlySalary;
- Constructor FullTimeEmployee(string n, double sal) — calls Employee(n) using 
an initializer list.
- Override calculateSalary() to return monthlySalary.
- Override display() to display the name and monthly salary.

PartTimeEmployee (Publicly inherits from Employee):
- private: double hourlyRate; int hoursWorked;
- Constructor PartTimeEmployee(string n, double rate, int hours) — calls 
Employee(n).
- Override calculateSalary() to return hourlyRate * hoursWorked.
- Override display() to display the name and total wages.

In the main() function:
- Create an Employee *emp; pointer.
- Create FullTimeEmployee and PartTimeEmployee objects and call the display()
 method of both via the emp pointer (Late Binding).*/

#include <iostream>
#include <string>
using namespace std;

class Employee
{
    protected: 
    string name;
    public:
    Employee(string n) : name(n) {}
    virtual double calculateSalary() const=0;
    virtual void display() const
    {
        cout<<"Name: "<<name<<endl;
    }
    virtual ~Employee() {}
};

class FullTimeEmployee : public Employee
{
    private: 
    double monthlySalary; 
    public:
    FullTimeEmployee(string n, double sal):Employee(n)
    {
        monthlySalary= sal;
    }
    double calculateSalary() const
    {
        return monthlySalary;
    }
    void display() const
    {
        cout<<"Name: "<<name<<endl<<"Salary: "<<monthlySalary<<endl;
    }
};

class PartTimeEmployee : public Employee
{
    private:
    double hourlyRate;
    int hoursWorked;
    public:
    PartTimeEmployee(string n, double rate, int hours): Employee(n)
    {
        hourlyRate=rate;
        hoursWorked=hours;
    }
    double calculateSalary() const
    {
        return hourlyRate * hoursWorked;
    }
    void display() const
    {
        cout<<"Name: "<<name<<endl<<"Total wages: "<<calculateSalary()<<endl;
    }

};

int main()
{
    Employee *emp;
    FullTimeEmployee f1("Salohiddin", 2500);
    PartTimeEmployee p1("Abdulloh", 4, 15);
    emp=&f1;
    emp->display();

    emp=&p1;
    emp->display();
}