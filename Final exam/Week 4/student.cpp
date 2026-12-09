#include <iostream>
using namespace std;
#include <string>

/*Create a class named Student:
1. private data members: name (string), id (int), score1, score2, score3 (double).

2. public member functions:
  - setDetails(string n, int i, double s1, double s2, double s3) — assigns all 
        the data (define inside the class).
  - calculateAverage() — returns the average of the 3 scores (double) 
        (define outside the class using ::).
  - displayGrade() — if the average score is 90 or above, prints "Grade: A+",
        if 80-89, prints "Grade: A", otherwise prints "Grade: B or lower" along
        with the student's name, ID, and average score 
        (define outside the class using ::).

3. In the main() function, create 2 Student objects, assign values to them, 
and display the results on the screen.*/
class Student
{
    private: 
    string name;
    int id;
    double score1, score2, score3;
    public:
    void setDetails(string n, int i, double s1, double s2, double s3)
    {
        name=n;
        id=i;
        score1=s1;
        score2=s2;
        score3=s3;
    };
    double calculateAverage();
    void displayGrade();
};
double Student :: calculateAverage()
{
    double average;
    average=(score1+score2+score3)/3;
    return average;
}
void Student :: displayGrade()
{
    
    double avg=calculateAverage();
    if (avg>=90)
    {
        cout<<"Grade: A+"<<endl;;
    }
    else if (avg>=80)
    {
        cout<<"Grade: A"<<endl;
    }
    else
    {
        cout<<"Grade: B or lower"<<endl;
    }
    cout<<"Name: "<<name<<endl;
    cout<<"ID: "<<id<<endl;
    cout<<"Average: "<<avg<<endl;
}
int main()
{
    Student n1, n2;
    n1.setDetails("Salohiddin", 12275, 92, 95, 99);
    n1.displayGrade();
    
    n2.setDetails("Abdulloh", 12260, 95, 91, 97);
    n2.displayGrade();    
}
   