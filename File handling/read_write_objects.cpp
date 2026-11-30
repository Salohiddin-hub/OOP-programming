#include <iostream>
#include <fstream>
using namespace std;
class Student
{
    private:
    int id;
    int score;
    public:
    void Input_d()
    {
        cout << "Enter your ID & Score: " << endl;
        cin >> id >> score;
    }
    void Output_d()
    {
        cout << "ID: " << id << "Score: " << score << endl;
    }

};
int main()
{
    Student student;
    ofstream out("student.dat", ios :: binary);
    for (int i=1; i<=3; i++)
    {
        student.Input_d();
        out.write((char*)&student, sizeof(student));
    }
    out.close();

    cout << "Results read from files" << endl;

    ifstream in("student.dat", ios::binary);
    while(in.read((char *)&student, sizeof(student)))
    {
        student.Output_d();
    }
    in.close();

    return 0;
}