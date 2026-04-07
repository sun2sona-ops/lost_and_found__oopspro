#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

//////////////////////////////////////////////////////
// ABSTRACT BASE CLASS (Abstraction)
//////////////////////////////////////////////////////
class Item {
protected:
    string itemName, category, location, description, date, image;
    string reporterName, reporterReg;

public:
    Item(string rName, string rReg, string iName, string cat, string loc, string desc, string dt, string img)
        : reporterName(rName), reporterReg(rReg), itemName(iName), 
          category(cat), location(loc), description(desc), date(dt), image(img) {}

    // Pure virtual function makes this an abstract class
    virtual void saveToDatabase() = 0; 
    virtual ~Item() {}
};

//////////////////////////////////////////////////////
// DERIVED CLASS: FoundItem (Inheritance)
//////////////////////////////////////////////////////
class FoundItem : public Item {
public:
    FoundItem(string iName, string cat, string loc, string desc, string dt)
        : Item("OFFICE", "ADMIN", iName, cat, loc, desc, dt, "no-image") {}

    // Implementation of the save function (Polymorphism)
    void saveToDatabase() override {
        ofstream file("found.txt", ios::app);
        if (file.is_open()) {
            // Maintains the 8-column format for match.cpp compatibility
            file << reporterName << "|"
                 << reporterReg << "|"
                 << itemName << "|"
                 << category << "|"
                 << location << "|"
                 << description << "|"
                 << date << "|"
                 << image << endl;
            file.close();
            cout << "\n[Success] Item logged to found.txt" << endl;
        } else {
            cout << "\n[Error] Could not open found.txt" << endl;
        }
    }
};

//////////////////////////////////////////////////////
// OFFICE MANAGER CLASS (Encapsulation)
//////////////////////////////////////////////////////
class OfficeManager {
public:
    void showMenu() {
        cout << "\n--- I FOUND: OFFICE ADMIN TERMINAL ---" << endl;
        cout << "1. Log a Found Item" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
    }

    void processInput() {
        string item, cat, loc, desc, date;
        cout << "\nItem Name: "; getline(cin >> ws, item);
        cout << "Category: "; getline(cin, cat);
        cout << "Location: "; getline(cin, loc);
        cout << "Description: "; getline(cin, desc);
        cout << "Date (DD/MM/YYYY): "; getline(cin, date);

        // Object Creation
        FoundItem newItem(item, cat, loc, desc, date);
        newItem.saveToDatabase();
    }
};

int main() {
    OfficeManager admin;
    int choice;

    do {
        admin.showMenu();
        cin >> choice;

        if (choice == 1) {
            admin.processInput();
        }
    } while (choice != 0);

    return 0;
}