#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// 1. CLASS AND OBJECT: MenuItem
class MenuItem {
private:
    int id;
    string name;
    double price;
public:
    MenuItem(int itemId = 0, string itemName = "", double itemPrice = 0.0) {
        id = itemId;
        name = itemName;
        price = itemPrice;
    }
    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }

    void setName(string newName) { name = newName; }
    void setPrice(double newPrice) { price = newPrice; }

    void display() const {
        cout << "[" << setw(2) << id << "] " << left << setw(24) << name
             << " $" << fixed << setprecision(2) << price << endl;
    }
};

// 2. CLASS AND OBJECT: Table & Reservation
class Table {
private:
    int tableNumber;
    int capacity;
    bool reserved;
public:
    Table(int num = 0, int cap = 2, bool isRes = false) {
        tableNumber = num;
        capacity = cap;
        reserved = isRes;
    }
    int getTableNumber() const { return tableNumber; }
    int getCapacity() const { return capacity; }
    bool isReserved() const { return reserved; }
    void setReserved(bool status) { reserved = status; }

    void display() const {
        cout << "Table #" << tableNumber << " (" << capacity << " seats) - "
             << (reserved ? "Reserved" : "Available") << endl;
    }
};

class Reservation {
private:
    string customerName;
    int tableNumber;
    string timeSlot;
public:
    Reservation(string name = "", int tableNum = 0, string time = "") {
        customerName = name;
        tableNumber = tableNum;
        timeSlot = time;
    }
    string getCustomerName() const { return customerName; }
    int getTableNumber() const { return tableNumber; }
    string getTimeSlot() const { return timeSlot; }

    void display() const {
        cout << "Customer: " << customerName
             << " | Table #" << tableNumber
             << " | Time: " << timeSlot << endl;
    }
};

// 3. CLASS AND OBJECT: Order
class Order {
private:
    string customerName;
    double finalAmount;

public:
    Order(string name = "", double amount = 0.0) {
        customerName = name;
        finalAmount = amount;
    }
    string getCustomerName() const { return customerName; }
    double getFinalAmount() const { return finalAmount; }
    void display() const {
        cout << "Customer: " << customerName
             << " | Paid: $" << fixed << setprecision(2) << finalAmount << endl;
    }
};

// 4. DATA MANAGEMENT & FILE HANDLING: RestaurantManager
class RestaurantManager {
private:
    vector<MenuItem> menu;
    vector<Table> tables;
    vector<Reservation> reservations;
    vector<Order> orders;
    double totalRevenue;

    int getValidInt() {
        int val;
        while (!(cin >> val)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter a number: ";
        }
        return val;
    }

    double getValidDouble() {
        double val;
        while (!(cin >> val)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter a valid amount: ";
        }
        return val;
    }
public:
    RestaurantManager() {
        totalRevenue = 0.0;
        // Initialize 5 restaurant tables
        tables.push_back(Table(1, 2, false));
        tables.push_back(Table(2, 2, false));
        tables.push_back(Table(3, 4, false));
        tables.push_back(Table(4, 4, false));
        tables.push_back(Table(5, 6, false));

        loadAllData();
    }

    ~RestaurantManager() {
        saveAllData();
    }

    // --- FILE OPERATIONS (Requirement 1) ---
    void loadAllData() {
        // 1. Load Menu
        ifstream menuFile("menu.txt");
        if (!menuFile) {
            // Main Dishes
            menu.push_back(MenuItem(1, "Tashkent Plov", 4.50));
            menu.push_back(MenuItem(2, "Beef Shashlik", 3.20));
            menu.push_back(MenuItem(3, "Chicken Shashlik", 2.80));
            menu.push_back(MenuItem(4, "Lagman Soup", 4.00));
            menu.push_back(MenuItem(5, "Manti (5 pcs)", 3.80));
            menu.push_back(MenuItem(6, "Samsa with Meat", 1.50));
            menu.push_back(MenuItem(7, "Cheeseburger", 4.20));
            // Salads
            menu.push_back(MenuItem(8, "Achichuk Salad", 1.80));
            menu.push_back(MenuItem(9, "Caesar Salad", 3.50));
            // Drinks
            menu.push_back(MenuItem(10, "Green Tea (Pot)", 1.00));
            menu.push_back(MenuItem(11, "Coca-Cola (0.5L)", 1.20));
            menu.push_back(MenuItem(12, "Fresh Orange Juice", 2.50));
            menu.push_back(MenuItem(13, "Cappuccino", 2.20));
            menu.push_back(MenuItem(14, "Mineral Water", 0.80));
        } else {
            int id;
            string name;
            double price;
            while (menuFile >> id >> ws && getline(menuFile, name, '|') && menuFile >> price) {
                menu.push_back(MenuItem(id, name, price));
            }
            menuFile.close();
        }

        // 2. Load Reservations
        ifstream resFile("reservations.txt");
        if (resFile) {
            string name, time;
            int tableNum;
            while (getline(resFile, name, '|') && (resFile >> tableNum >> ws) && getline(resFile, time)) {
                reservations.push_back(Reservation(name, tableNum, time));
                for (size_t i = 0; i < tables.size(); i++) {
                    if (tables[i].getTableNumber() == tableNum) {
                        tables[i].setReserved(true);
                    }
                }
            }
            resFile.close();
        }

        // 3. Load Orders & Revenue
        ifstream orderFile("orders.txt");
        if (orderFile) {
            string name;
            double amount;
            while (getline(orderFile, name, '|') && (orderFile >> amount >> ws)) {
                orders.push_back(Order(name, amount));
                totalRevenue += amount;
            }
            orderFile.close();
        }
    }
    void saveAllData() {
        // 1. Save Menu
        ofstream menuFile("menu.txt");
        for (size_t i = 0; i < menu.size(); i++) {
            menuFile << menu[i].getId() << " "
                     << menu[i].getName() << "|"
                     << menu[i].getPrice() << "\n";
        }
        menuFile.close();

        // 2. Save Reservations
        ofstream resFile("reservations.txt");
        for (size_t i = 0; i < reservations.size(); i++) {
            resFile << reservations[i].getCustomerName() << "|"
                    << reservations[i].getTableNumber() << " "
                    << reservations[i].getTimeSlot() << "\n";
        }
        resFile.close();

        // 3. Save Orders
        ofstream orderFile("orders.txt");
        for (size_t i = 0; i < orders.size(); i++) {
            orderFile << orders[i].getCustomerName() << "|"
                      << orders[i].getFinalAmount() << "\n";
        }
        orderFile.close();
    }
    // FUNCTIONS & DATA MANAGEMENT (
    void showMenu() const {
        cout << "\n---------- RESTAURANT MENU ----------\n";
        if (menu.empty()) {
            cout << "Menu is currently empty.\n";
            return;
        }
        for (size_t i = 0; i < menu.size(); i++) {
            menu[i].display();
        }
        cout << "-------------------------------------\n";
    }
    void showTables() const {
        cout << "\n--- TABLE STATUS ---\n";
        for (size_t i = 0; i < tables.size(); i++) {
            tables[i].display();
        }
    }
    void reserveTable() {
        showTables();
        cout << "\nEnter table number to reserve (0 to go back): ";
        int tNum = getValidInt();
        if (tNum == 0) return;
        int foundIdx = -1;
        for (size_t i = 0; i < tables.size(); i++) {
            if (tables[i].getTableNumber() == tNum) {
                foundIdx = static_cast<int>(i);
                break;
            }
        }
        if (foundIdx == -1) {
            cout << "Table not found!\n";
            return;
        }
        if (tables[foundIdx].isReserved()) {
            cout << "Sorry, Table #" << tNum << " is already reserved.\n";
            return;
        }
        string name, time;
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter time (e.g., 19:00): ";
        getline(cin, time);

        tables[foundIdx].setReserved(true);
        reservations.push_back(Reservation(name, tNum, time));
        saveAllData();

        cout << "Table #" << tNum << " reserved successfully for " << name << "!\n";
    }
    void placeOrder() {
        if (menu.empty()) {
            cout << "Menu is empty. Cannot place order.\n";
            return;
        }
        showMenu();
        double subtotal = 0.0;
        while (true) {
            cout << "\nEnter item ID to order (0 to finish): ";
            int id = getValidInt();
            if (id == 0) break;
            int foundIdx = -1;
            for (size_t i = 0; i < menu.size(); i++) {
                if (menu[i].getId() == id) {
                    foundIdx = static_cast<int>(i);
                    break;
                }
            }
            if (foundIdx == -1) {
                cout << "Item ID not found!\n";
                continue;
            }
            cout << "Enter quantity: ";
            int qty = getValidInt();
            if (qty <= 0) {
                cout << "Quantity must be at least 1.\n";
                continue;
            }
            double itemCost = menu[foundIdx].getPrice() * qty;
            subtotal += itemCost;
            cout << "Added " << qty << "x " << menu[foundIdx].getName()
                 << " ($" << fixed << setprecision(2) << itemCost << ")\n";
        }

        if (subtotal == 0.0) {
            cout << "Order cancelled.\n";
            return;
        }
        string custName;
        cout << "Enter customer name: ";
        cin.ignore();
        getline(cin, custName);
        // Coupon discount check
        cout << "Enter coupon code (STUDENT10 / INHA5, or NONE): ";
        string code;
        cin >> code;
        double discount = 0.0;
        if (code == "STUDENT10") {
            discount = 0.10;
            cout << "10% discount applied!\n";
        } else if (code == "INHA5") {
            discount = 0.05;
            cout << "5% discount applied!\n";
        } else if (code != "NONE" && code != "none") {
            cout << "Invalid coupon code. No discount applied.\n";
        }

        double finalTotal = subtotal * (1.0 - discount);
        totalRevenue += finalTotal;
        orders.push_back(Order(custName, finalTotal));
        saveAllData();

        cout << "\nOrder completed! Final Total: $"
             << fixed << setprecision(2) << finalTotal << endl;
    }
    // --- ADMIN CRUD OPERATIONS ---
    void addMenuItem() {
        cout << "Enter new item ID: ";
        int id = getValidInt();

        for (size_t i = 0; i < menu.size(); i++) {
            if (menu[i].getId() == id) {
                cout << "An item with this ID already exists!\n";
                return;
            }
        }
        string name;
        cout << "Enter dish/drink name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter price ($): ";
        double price = getValidDouble();
        menu.push_back(MenuItem(id, name, price));
        saveAllData();
        cout << "Item added successfully!\n";
    }
    void updateMenuItem() {
        showMenu();
        cout << "Enter item ID to update (0 to go back): ";
        int id = getValidInt();
        if (id == 0) return;

        for (size_t i = 0; i < menu.size(); i++) {
            if (menu[i].getId() == id) {
                string newName;
                cout << "Enter new name: ";
                cin.ignore();
                getline(cin, newName);
                cout << "Enter new price ($): ";
                double newPrice = getValidDouble();
                menu[i].setName(newName);
                menu[i].setPrice(newPrice);
                saveAllData();
                cout << "Item updated successfully!\n";
                return;
            }
        }
        cout << "Item ID not found!\n";
    }
    void deleteMenuItem() {
        showMenu();
        cout << "Enter item ID to delete (0 to go back): ";
        int id = getValidInt();
        if (id == 0) return;

        for (size_t i = 0; i < menu.size(); i++) {
            if (menu[i].getId() == id) {
                menu.erase(menu.begin() + i);
                saveAllData();
                cout << "Item deleted successfully!\n";
                return;
            }
        }
        cout << "Item ID not found!\n";
    }
    // --- REPORT GENERATION (Requirement 5) ---
    void generateReport() const {
        cout << "\n========================================\n";
        cout << "       SALES & RESERVATION REPORT       \n";
        cout << "========================================\n";
        cout << "Total Orders:       " << orders.size() << endl;
        cout << "Total Reservations: " << reservations.size() << endl;
        cout << "Total Revenue:      $" << fixed << setprecision(2) << totalRevenue << endl;
        cout << "\n--- Reservation List ---\n";
        if (reservations.empty()) {
            cout << "No reservations recorded.\n";
        } else {
            for (size_t i = 0; i < reservations.size(); i++) {
                reservations[i].display();
            }
        }
        cout << "\n--- Order History ---\n";
        if (orders.empty()) {
            cout << "No orders recorded.\n";
        } else {
            for (size_t i = 0; i < orders.size(); i++) {
                orders[i].display();
            }
        }
        cout << "========================================\n";
        // Save report to report.txt
        ofstream reportFile("report.txt");
        if (reportFile) {
            reportFile << "========================================\n";
            reportFile << "       SALES & RESERVATION REPORT       \n";
            reportFile << "========================================\n";
            reportFile << "Total Orders:       " << orders.size() << "\n";
            reportFile << "Total Reservations: " << reservations.size() << "\n";
            reportFile << "Total Revenue:      $" << fixed << setprecision(2) << totalRevenue << "\n\n";

            reportFile << "--- Reservation List ---\n";
            if (reservations.empty()) {
                reportFile << "No reservations recorded.\n";
            } else {
                for (size_t i = 0; i < reservations.size(); i++) {
                    reportFile << "Customer: " << reservations[i].getCustomerName()
                               << " | Table #" << reservations[i].getTableNumber()
                               << " | Time: " << reservations[i].getTimeSlot() << "\n";
                }
            }

            reportFile << "\n--- Order History ---\n";
            if (orders.empty()) {
                reportFile << "No orders recorded.\n";
            } else {
                for (size_t i = 0; i < orders.size(); i++) {
                    reportFile << "Customer: " << orders[i].getCustomerName()
                               << " | Paid: $" << fixed << setprecision(2) << orders[i].getFinalAmount() << "\n";
                }
            }
            reportFile << "========================================\n";
            reportFile.close();
            cout << "[Report saved to report.txt]\n";
        }
    }
    // --- USER MODES ---
    void customerMenu() {
        int choice = -1;
        while (choice != 0) {
            cout << "\n=== CUSTOMER MODE ===\n"
                 << "1. View Menu\n"
                 << "2. Reserve a Table\n"
                 << "3. Place Food Order\n"
                 << "0. Back\n"
                 << "Choice: ";
            choice = getValidInt();
            switch (choice) {
                case 1: showMenu(); break;
                case 2: reserveTable(); break;
                case 3: placeOrder(); break;
                case 0: break;
                default: cout << "Invalid choice!\n";
            }
        }
    }
    void adminMenu() {
        string password;
        cout << "Enter Admin Password (default: 1234): ";
        cin >> password;

        if (password != "1234") {
            cout << "Incorrect password! Access denied.\n";
            return;
        }
        int choice = -1;
        while (choice != 0) {
            cout << "\n=== ADMIN MODE ===\n"
                 << "1. View Menu\n"
                 << "2. Add Item\n"
                 << "3. Update Item\n"
                 << "4. Delete Item\n"
                 << "5. View Sales & Reservation Report\n"
                 << "0. Back\n"
                 << "Choice: ";
            choice = getValidInt();
            switch (choice) {
                case 1: showMenu(); break;
                case 2: addMenuItem(); break;
                case 3: updateMenuItem(); break;
                case 4: deleteMenuItem(); break;
                case 5: generateReport(); break;
                case 0: break;
                default: cout << "Invalid choice!\n";
            }
        }
    }
};
// 5. MAIN FUNCTION
int main() {
    RestaurantManager app;
    int role = -1;
    while (role != 0) {
        cout << "\n========================================\n"
             << "   RESTAURANT & SEAT RESERVATION SYSTEM \n"
             << "========================================\n"
             << "1. Customer Mode\n"
             << "2. Admin Mode\n"
             << "0. Exit\n"
             << "Select mode: ";
        if (!(cin >> role)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter 1, 2, or 0.\n";
            continue;
        }
        switch (role) {
            case 1: app.customerMenu(); break;
            case 2: app.adminMenu(); break;
            case 0: cout << "Exiting program. Goodbye!\n"; break;
            default: cout << "Invalid option!\n";
        }
    }
    return 0;
}