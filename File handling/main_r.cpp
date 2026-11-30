#include <iostream>
#include <fstream>
using namespace std;
int main(){
    string name;
    int salary;
    int birthday;

    ifstream ipfile("Data.text");
    ipfile >> name >> salary >> birthday;

    cout << "Name is: " << name;
    cout << "\nSalary is: " << salary;
    cout << "\nBirthday is: " << birthday;

    ipfile.close();
    return 0;
}