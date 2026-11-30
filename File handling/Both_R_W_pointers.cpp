#include <iostream>
#include <fstream>
using namespace std;

int main() {
    // Open the file for both reading and writing
    fstream file("test.txt", ios::in | ios::out | ios::trunc);

    // 1. Write the initial text (11 bytes)
    file << "Hello World"; 
    cout << "Cursor position after writing: " << file.tellp() << endl; // 11

    // 2. Move the cursor back to the 6th byte (where 'W' is located)
    file.seekp(6, ios::beg);
    file << "C++!!"; // Overwrites "World" with "C++!!"

    // 3. Skip 4 bytes forward from the current position (11th byte), then write
    file.seekp(4, ios::cur); // Moves to the 15th byte (11 + 4), leaving 4 empty bytes in between
    file << "OK";

    // Read and verify the result
    file.seekg(0, ios::beg); // Move the read cursor back to the very beginning
    string result;
    getline(file, result);
    cout << "Content inside the file: " << result << endl;

    file.close();
    return 0;
}