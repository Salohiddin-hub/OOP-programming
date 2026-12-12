#include <iostream>
#include <fstream>
using namespace std;

class Student {
private:
    int regdno;
    int marks;
public:
    Student() {} 
    Student(int no, int m) : regdno(no), marks(m) {}

    void show() const {
        cout << "Regd.No: " << regdno << " | Marks: " << marks << endl;
    }
};

int main() {
    Student s1(501, 100);


    ofstream opfile("student.dat", ios::binary);
    opfile.write((char *)&s1, sizeof(s1));
    opfile.close();

    Student s2;
    ifstream ipfile("student.dat", ios::binary);
    ipfile.read((char *)&s2, sizeof(s2));
    ipfile.close();

    s2.show(); 
    return 0;
}