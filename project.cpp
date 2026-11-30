#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <iomanip>

using namespace std;

// ==========================================
// 1. TEMPLATE FUNCTION (13-hafta: Templates)
// Istalgan klass (MenuItem, Table) ro'yxatidan ID bo'yicha qidirish
// ==========================================
template <typename T>
int findIndexById(const vector<T>& items, int targetId) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].getId() == targetId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ==========================================
// 2. MENU ITEM CLASS (6-7-9-haftalar)
// ==========================================
class MenuItem {
private:
    int id;
    string name;
    double price;

public:
    MenuItem(int id = 0, string name = "", double price = 0.0)
        : id(id), name(name), price(price) {}

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    void setPrice(double newPrice) { price = newPrice; }

    // Operator Overloading (<<) - 9-hafta
    friend ostream& operator<<(ostream& os, const MenuItem& item) {
        os << "[" << item.id << "] " << left << setw(20) << item.name
           << " - $" << fixed << setprecision(2) << item.price;
        return os;
    }
};

// ==========================================
// 3. TABLE & RESERVATION CLASSES (6-hafta)
// ==========================================
class Table {
private:
    int tableNumber;
    int capacity;
    bool isReserved;

public:
    Table(int num = 0, int cap = 2, bool reserved = false)
        : tableNumber(num), capacity(cap), isReserved(reserved) {}

    int getId() const { return tableNumber; }
    int getCapacity() const { return capacity; }
    bool getStatus() const { return isReserved; }
    void setReserved(bool status) { isReserved = status; }
};

class Reservation {
private:
    int reservationId;
    string customerName;
    int tableNumber;
    string timeSlot;

public:
    Reservation(int id, string name, int tableNum, string time)
        : reservationId(id), customerName(name), tableNumber(tableNum), timeSlot(time) {}

    void display() const {
        cout << "Res #" << reservationId << " | Mijoz: " << customerName
             << " | Stol #" << tableNumber << " | Vaqt: " << timeSlot << endl;
    }
};

// ==========================================
// 4. ORDER CLASS (9-hafta: Operator + va kuponlar)
// ==========================================
class Order {
private:
    int orderId;
    int tableNumber;
    vector<MenuItem> orderedItems;
    double totalAmount;
    double discountRate;

public:
    Order(int id = 0, int tableNum = 0)
        : orderId(id), tableNumber(tableNum), totalAmount(0.0), discountRate(0.0) {}

    void addItem(const MenuItem& item) {
        orderedItems.push_back(item);
        totalAmount += item.getPrice();
    }

    // Kuponlarni tekshirish va Exception tashlash (13-hafta)
    void applyCoupon(const string& code) {
        if (code == "STUDENT10") {
            discountRate = 0.10;
        } else if (code == "INHA5") {
            discountRate = 0.05;
        } else {
            throw invalid_argument("Xato kupon kodi kiritildi!");
        }
    }

    double getFinalTotal() const {
        return totalAmount * (1.0 - discountRate);
    }

    // Binary Operator Overloading (+) - Ikki buyurtmani birlashtirish (9-hafta)
    Order operator+(const Order& other) const {
        Order combined(this->orderId, this->tableNumber);
        combined.orderedItems = this->orderedItems;
        combined.orderedItems.insert(combined.orderedItems.end(),
                                       other.orderedItems.begin(),
                                       other.orderedItems.end());
        combined.totalAmount = this->totalAmount + other.totalAmount;
        return combined;
    }
};

// ==========================================
// 5. RESTAURANT MANAGER (7-12-haftalar: Constructor/Destructor & fstream)
// ==========================================
class RestaurantManager {
private:
    vector<MenuItem> menu;
    vector<Table> tables;
    vector<Reservation> reservations;
    double totalRevenue;

public:
    // Constructor: Dastur ochilganda fayldan ma'lumot yuklaydi
    RestaurantManager() : totalRevenue(0.0) {
        loadMenuFromFile();
        if (tables.empty()) {
            tables.push_back(Table(1, 2, false));
            tables.push_back(Table(2, 4, false));
            tables.push_back(Table(3, 6, false));
        }
    }

    // Destructor: Dastur yopilganda ma'lumotlarni faylga saqlaydi
    ~RestaurantManager() {
        saveMenuToFile();
    }

    void loadMenuFromFile() {
        ifstream inFile("menu.txt");
        if (!inFile) {
            // Boshlang'ich standart menyu
            menu.push_back(MenuItem(1, "Osh (Plov)", 4.50));
            menu.push_back(MenuItem(2, "Shashlik", 3.00));
            menu.push_back(MenuItem(3, "Choy (Green Tea)", 1.00));
            return;
        }
        int id;
        string name;
        double price;
        while (inFile >> id >> ws && getline(inFile, name, '|') && inFile >> price) {
            menu.push_back(MenuItem(id, name, price));
        }
        inFile.close();
    }

    void saveMenuToFile() const {
        ofstream outFile("menu.txt");
        for (const auto& item : menu) {
            outFile << item.getId() << " " << item.getName() << "|" << item.getPrice() << "\n";
        }
        outFile.close();
    }

    void displayMenu() const {
        cout << "\n--- RESTORAN MENYUSI ---\n";
        for (const auto& item : menu) {
            cout << item << endl; // Operator << ishlaydi
        }
    }

    void addMenuItem(int id, string name, double price) {
        menu.push_back(MenuItem(id, name, price));
        cout << "Taom muvaffaqiyatli qo'shildi!\n";
    }

    void bookTable(int tableNum, string custName, string timeSlot) {
        int idx = findIndexById(tables, tableNum); // Template funksiya
        if (idx == -1) {
            throw runtime_error("Bunday raqamli stol mavjud emas!");
        }
        if (tables[idx].getStatus()) {
            throw runtime_error("Bu stol allaqachon band qilingan!");
        }
        tables[idx].setReserved(true);
        reservations.push_back(Reservation(reservations.size() + 1, custName, tableNum, timeSlot));
        cout << "Stol #" << tableNum << " muvaffaqiyatli band qilindi!\n";
    }

    void recordRevenue(double amount) { totalRevenue += amount; }
    double getTotalRevenue() const { return totalRevenue; }
};

// ==========================================
// 6. ABSTRACT BASE CLASS & POLYMORPHISM (10-11-haftalar)
// ==========================================
class User {
protected:
    RestaurantManager& manager;

public:
    User(RestaurantManager& mgr) : manager(mgr) {}
    virtual ~User() {}
    virtual void showDashboard() = 0; // Pure virtual function
};

class Customer : public User {
public:
    Customer(RestaurantManager& mgr) : User(mgr) {}

    void showDashboard() override {
        int choice = -1;
        while (choice != 0) {
            cout << "\n=== CUSTOMER MODE ===\n"
                 << "1. Menyuni ko'rish\n"
                 << "2. Stol band qilish\n"
                 << "0. Orqaga (Back)\nTanlov: ";
            cin >> choice;

            try {
                if (choice == 1) {
                    manager.displayMenu();
                } else if (choice == 2) {
                    int tNum;
                    string name, time;
                    cout << "Stol raqami (1-3): "; cin >> tNum;
                    cout << "Ismingiz: "; cin >> name;
                    cout << "Vaqt (masalan 19:00): "; cin >> time;
                    manager.bookTable(tNum, name, time);
                }
            } catch (const exception& e) {
                cout << "[XATO]: " << e.what() << endl;
            }
        }
    }
};

class Admin : public User {
public:
    Admin(RestaurantManager& mgr) : User(mgr) {}

    void showDashboard() override {
        string pass;
        cout << "Admin parolini kiriting (1234): ";
        cin >> pass;
        if (pass != "1234") {
            cout << "Noto'g'ri parol!\n";
            return;
        }

        int choice = -1;
        while (choice != 0) {
            cout << "\n=== ADMIN MODE ===\n"
                 << "1. Menyuni ko'rish\n"
                 << "2. Yangi taom qo'shish\n"
                 << "3. Umumiy tushum hisoboti\n"
                 << "0. Orqaga (Back)\nTanlov: ";
            cin >> choice;

            if (choice == 1) {
                manager.displayMenu();
            } else if (choice == 2) {
                int id;
                string name;
                double price;
                cout << "Taom ID: "; cin >> id;
                cout << "Taom nomi: "; cin.ignore(); getline(cin, name);
                cout << "Narxi ($): "; cin >> price;
                manager.addMenuItem(id, name, price);
            } else if (choice == 3) {
                cout << "Jami tushum: $" << manager.getTotalRevenue() << endl;
            }
        }
    }
};

// ==========================================
// 7. MAIN FUNCTION (Runtime Polymorphism)
// ==========================================
int main() {
    RestaurantManager manager;
    int role = -1;

    while (role != 0) {
        cout << "\n==============================\n"
             << " RESTAURANT MANAGEMENT SYSTEM\n"
             << "==============================\n"
             << "1. Customer Mode\n"
             << "2. Admin Mode\n"
             << "0. Chiqish (Exit)\nTanlov: ";
        if (!(cin >> role)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        User* currentUser = nullptr;
        if (role == 1) {
            currentUser = new Customer(manager);
        } else if (role == 2) {
            currentUser = new Admin(manager);
        }

        if (currentUser != nullptr) {
            currentUser->showDashboard(); // Polymorphism chaqiruvi
            delete currentUser;
        }
    }
    return 0;
}