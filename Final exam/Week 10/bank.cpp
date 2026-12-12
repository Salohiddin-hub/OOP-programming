/*
Create a class named BankAccount:
1. private members:
  - accountHolder (string)
  - balance (double)
  - static int totalAccounts (counts the total number of created accounts).
2. public constructors & destructor:
  - Default constructor: sets accountHolder = "Unknown", balance = 0.0, and increments totalAccounts by 1.
  - Parameterized constructor (string name, double initialBalance): assigns the values and increments totalAccounts by 1.
  - Copy constructor (const BankAccount &other): copies accountHolder and balance, and increments totalAccounts by 1.
  - Destructor ~BankAccount(): prints "Account closed for " << accountHolder to the screen and decrements totalAccounts by 1.
3. public static & friend functions:
  - static void showTotalAccounts() — displays the current totalAccounts count.
  - friend void transferBonus(BankAccount &acc, double bonus) — a friend function that adds bonus to acc's private balance value.
  - void display() — displays the account holder and balance.
4. In the main() function:
  - Create 2 accounts (acc1 using the parameterized constructor, and acc2 copied from acc1 using the copy constructor).
  - Call BankAccount::showTotalAccounts().
  - Add a bonus using transferBonus(acc1, 500.0) and display the details of both accounts on the screen.
*/
#include <iostream>
#include <string>
using namespace std;
class BankAccount{
    private:
    string accountHolder;
    double balance;
    static int totalAccounts;
    public:
    BankAccount(string h, double b){
        accountHolder=h;
        balance=b;
        totalAccounts++;
    }
    static int gettotalAccounts(){
        return totalAccounts;
    }
    void deposit(double amount){
        balance += amount;
        
    }
    void withdraw(double amount){
        balance -=amount;
    }
    static void showTotalAccounts(){
        cout<<totalAccounts;
    }
    void Display() const{
        cout << accountHolder << "'s balance: $" << balance << endl;
    }
    
    friend void transferMoney(BankAccount& sender, BankAccount& receiver, double amount);

};
int BankAccount :: totalAccounts = 0;

void transferMoney(BankAccount& sender, BankAccount& receiver, double amount){
    if (sender.balance >= amount) {
        sender.balance -= amount;   
        receiver.balance += amount; 
        cout << amount << "$ " <<" is sent from "<< sender.accountHolder << "to "<< receiver.accountHolder <<endl;
    } 
    else {
        cout << " Money is not sufficient to transfer " << endl;
    }
}
int main() {
    
    BankAccount acc1("Ali", 1000.0);
    BankAccount acc2("Vali", 500.0);

    BankAccount::showTotalAccounts();
    transferMoney(acc1, acc2, 300.0);
    return 0;
}