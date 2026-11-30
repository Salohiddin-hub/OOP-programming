#include <iostream>
#include <fstream>
using namespace std;

int main() {
    
    ofstream out("letters.txt");
    out << "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    out.close();

    ifstream in("letters.txt");
    char ch;

    cout << "Initial pointer position: " << in.tellg() << endl; // 0-bayt

    in.seekg(5, ios::beg); 
    cout << "Current position: " << in.tellg() << endl; // 5
    in.get(ch); // Reads letter in 5th position (pointer automatically moves on 5th position)
    cout << "Letter in 5th byte: " << ch << endl; // F

    in.seekg(4, ios::cur); 
    in.get(ch);
    cout << "Letter in 10th position: " << ch << endl; // K

    in.seekg(-3, ios::end); // 26 - 3 = 23
    in.get(ch);
    cout << "Letter 3rd from end: " << ch << endl; // X

    in.close();
    return 0;
}