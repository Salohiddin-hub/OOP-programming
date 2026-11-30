#include <iostream>
#include <fstream>
using namespace std;

int main(){
    string name;
    int salary;
    int birthday;

    cout << "Enter your name & salary: ";
    cin >> name >> salary;
    ofstream opfile("Data.text");
    opfile << name << "\t" << salary <<"$";
    opfile.close();

    cout << "\nEnter your name & birthday(YY.MM.DD): ";
    cin >> name >> birthday;
    ofstream obj1;
    obj1.open("Data_2.text");
    obj1 << name << "\t" << birthday;
    obj1.close();
}