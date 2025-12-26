#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;


struct MenuItem {
    int id;
    string name;
    double price;
};

struct Booking {
    string customerName;
    int tableNumber;
    string date;
};

struct OrderItem {
    int id;
    string name;
    double price;
    int quantity;
};

const int MAX_MENU = 50;                
MenuItem menuArray[MAX_MENU];
int menuCount = 0;

vector<MenuItem> menu;                  
vector<OrderItem> currentOrder;
vector<Booking> bookings;

void displayMenu();                    
void displayMenu(int highlightId);      

void loadMenu();
void saveMenu();
void addMenuItem();                    
void editMenuItem();                   
void deleteMenuItem();                 

void takeOrder();
void displayBill();
void bookTable();
void viewBookings();
void saveBookings();
void loadBookings();

void addToTotal(double &total, double amount);  

int main() {
    loadMenu();
    loadBookings();

    int choice;
    do {
        cout << "\n=== Restaurant Management System ===\n";
        cout << "1. Display Menu\n";
        cout << "2. Add New Menu Item (Admin)\n";
        cout << "3. Edit Menu Item (Admin)\n";     
        cout << "4. Delete Menu Item (Admin)\n";    
        cout << "5. Take Customer Order\n";
        cout << "6. Generate Bill\n";
        cout << "7. Book Table\n";
        cout << "8. View All Bookings\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                displayMenu();                  
                break;
            case 2:
                addMenuItem();
                saveMenu();
                break;
            case 3:
                editMenuItem();
                saveMenu();
                break;
            case 4:
                deleteMenuItem();
                saveMenu();
                break;
            case 5:
                takeOrder();
                break;
            case 6:
                displayBill();
                break;
            case 7:
                bookTable();
                saveBookings();
                break;
            case 8:
                viewBookings();
                break;
            case 9:
                cout << "Thank you for using the system!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 9);

    return 0;
}

void displayMenu() {
    if (menu.empty()) {
        cout << "Menu is empty!\n";
        return;
    }
    cout << "\n--- Restaurant Menu ---\n";
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(10) << "Price" << endl;
    for (int i = 0; i < menu.size(); i++) {
        cout << setw(5) << menu[i].id
             << setw(20) << menu[i].name
             << setw(10) << menu[i].price << endl;
    }
}

void displayMenu(int highlightId) {
    if (menu.empty()) {
        cout << "Menu is empty!\n";
        return;
    }
    cout << "\n--- Restaurant Menu ---\n";
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(10) << "Price" << endl;
    for (int i = 0; i < menu.size(); i++) {
        if (menu[i].id == highlightId) cout << ">> ";
        else cout << "   ";
        cout << setw(5) << menu[i].id
             << setw(20) << menu[i].name
             << setw(10) << menu[i].price << endl;
    }
}

void loadMenu() {
    ifstream inFile("menu.txt");
    if (inFile.is_open()) {
        MenuItem item;
        while (inFile >> item.id >> item.price) {
            inFile.ignore();
            getline(inFile, item.name);
            menu.push_back(item);

            if (menuCount < MAX_MENU) {
                menuArray[menuCount] = item;
                menuCount++;
            }
        }
        inFile.close();
    } else {
        // Default items
        menu.push_back({1, "Burger", 150.00});
        menu.push_back({2, "Pizza", 300.00});
        menu.push_back({3, "Pasta", 200.00});
        menu.push_back({4, "Salad", 100.00});
        menu.push_back({5, "Coffee", 50.00});
        menu.push_back({6, "Tea", 30.00});

        menuCount = 6;
        for (int i = 0; i < menuCount; i++) {
            menuArray[i] = menu[i];
        }
    }
}

void saveMenu() {
    ofstream outFile("menu.txt");
    for (int i = 0; i < menu.size(); i++) {
        outFile << menu[i].id << " " << menu[i].price << " " << menu[i].name << endl;
    }
    outFile.close();
}

// CREATE - Add item
void addMenuItem() {
    MenuItem newItem;
    cout << "Enter Item ID: ";
    cin >> newItem.id;
    
    for (int i = 0; i < menu.size(); i++) {
        if (menu[i].id == newItem.id) {
            cout << "Item ID already exists! Try another.\n";
            return;
        }
    }
    
    cin.ignore();
    cout << "Enter Item Name: ";
    getline(cin, newItem.name);
    cout << "Enter Item Price: ";
    cin >> newItem.price;

    menu.push_back(newItem);
    if (menuCount < MAX_MENU) {
        menuArray[menuCount] = newItem;
        menuCount++;
    }
    cout << "Item added successfully!\n";
}

// UPDATE - Edit item
void editMenuItem() {
    if (menu.empty()) {
        cout << "No items in menu to edit!\n";
        return;
    }
    
    displayMenu();
    int id;
    cout << "\nEnter Item ID to edit: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < menu.size(); i++) {
        if (menu[i].id == id) {
            found = true;
            cout << "Current Name: " << menu[i].name << endl;
            cout << "Current Price: " << menu[i].price << endl;

            cin.ignore();
            cout << "Enter new name (or press Enter to keep): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) {
                menu[i].name = newName;
            }

            cout << "Enter new price (or enter 0 to keep): ";
            double newPrice;
            cin >> newPrice;
            if (newPrice > 0) {
                menu[i].price = newPrice;
            }

            if (i < menuCount) {
                menuArray[i] = menu[i];
            }

            cout << "Item updated successfully!\n";
            break;
        }
    }
    if (!found) {
        cout << "Item not found!\n";
    }
}

// DELETE - Remove item
void deleteMenuItem() {
    if (menu.empty()) {
        cout << "No items in menu to delete!\n";
        return;
    }
    
    displayMenu();
    int id;
    cout << "\nEnter Item ID to delete: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < menu.size(); i++) {
        if (menu[i].id == id) {
            found = true;
            cout << "Deleting: " << menu[i].name << endl;
            menu.erase(menu.begin() + i);  // Remove from vector
            
            menuCount--;
            for (int j = i; j < menuCount; j++) {
                menuArray[j] = menuArray[j + 1];
            }
            cout << "Item deleted successfully!\n";
            break;
        }
    }
    if (!found) {
        cout << "Item not found!\n";
    }
}

void takeOrder() {
    currentOrder.clear();
    displayMenu();

    char more = 'y';
    while (more == 'y' || more == 'Y') {
        int id, qty;
        cout << "\nEnter Item ID: ";
        cin >> id;

        bool found = false;
        MenuItem selected;
        for (int i = 0; i < menu.size(); i++) {
            if (menu[i].id == id) {
                selected = menu[i];
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Item not found!\n";
            continue;
        }

        cout << "Enter quantity: ";
        cin >> qty;

        OrderItem ord = {selected.id, selected.name, selected.price, qty};
        currentOrder.push_back(ord);

        cout << "Add more items? (y/n): ";
        cin >> more;
    }
    cout << "Order taken successfully!\n";
}

void addToTotal(double &total, double amount) {
    total += amount;
}

void displayBill() {
    if (currentOrder.empty()) {
        cout << "No order placed yet!\n";
        return;
    }

    double total = 0.0;
    cout << "\n========== BILL ==========\n";
    cout << setw(20) << "Item" << setw(8) << "Qty" << setw(10) << "Price" << setw(12) << "Amount" << endl;

    for (int i = 0; i < currentOrder.size(); i++) {
        double amount = currentOrder[i].price * currentOrder[i].quantity;
        addToTotal(total, amount);

        cout << setw(20) << currentOrder[i].name
             << setw(8) << currentOrder[i].quantity
             << setw(10) << currentOrder[i].price
             << setw(12) << amount << endl;
    }

    cout << "----------------------------\n";
    cout << setw(40) << "Total: " << total << " Rs\n";
    cout << "==========================\n";
    cout << "Thank you! Visit again.\n";

    currentOrder.clear();
}

void bookTable() {
    Booking b;
    cout << "Enter Customer Name: ";
    getline(cin, b.customerName);
    cout << "Enter Table Number (1-20): ";
    cin >> b.tableNumber;
    cin.ignore();
    cout << "Enter Date (DD/MM/YYYY): ";
    getline(cin, b.date);

    bookings.push_back(b);
    cout << "Table booked successfully!\n";
}

void viewBookings() {
    if (bookings.empty()) {
        cout << "No bookings yet.\n";
        return;
    }
    cout << "\n--- Table Bookings ---\n";
    cout << setw(20) << "Customer" << setw(12) << "Table No" << setw(15) << "Date" << endl;
    for (int i = 0; i < bookings.size(); i++) {
        cout << setw(20) << bookings[i].customerName
             << setw(12) << bookings[i].tableNumber
             << setw(15) << bookings[i].date << endl;
    }
}

void saveBookings() {
    ofstream out("bookings.txt");
    for (int i = 0; i < bookings.size(); i++) {
        out << bookings[i].customerName << endl;
        out << bookings[i].tableNumber << endl;
        out << bookings[i].date << endl;
    }
    out.close();
}

void loadBookings() {
    ifstream in("bookings.txt");
    if (in.is_open()) {
        Booking b;
        while (getline(in, b.customerName)) {
            in >> b.tableNumber;
            in.ignore();
            getline(in, b.date);
            bookings.push_back(b);
        }
        in.close();
    }
}