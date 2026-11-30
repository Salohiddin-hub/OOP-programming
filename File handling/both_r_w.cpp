#include <iostream>
#include <fstream>
using namespace std;

int main(){
    string name;
    int salary;

    ofstream opfile("Data.text");
    for (int i=1; i<=3; i++)
    {
        cout << "Enter name and salary of employee" << i << ": " << endl;;
        cin >> name >> salary;
        opfile << name << "\t" << salary <<"$";
    }
    opfile.close();
    cout << "Data is stored into file." << endl;

    cout << "Reading data from file..." << endl;
    ifstream ipfile("Data.text");
    while(!ipfile.eof())
    {
        ipfile >> name >> salary;
        if(ipfile)
        {
            cout << "Name is: " << name << "\t" <<"Salary is: " << salary << endl;
        }

    }
    ipfile.close();
}