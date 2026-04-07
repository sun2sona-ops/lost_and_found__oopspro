#include<iostream>
#include<vector>
#include<fstream>
using namespace std;


// BASE CLASS

class User {
protected:
    string name;
    string regNo;

public:
    User(string n, string r) : name(n), regNo(r) {}

    virtual void displayUser() {
        cout << "Name: " << name << endl;
        cout << "Register No: " << regNo << endl;
    }

    virtual ~User() {}
};

// DERIVED CLASS : STUDENT
class Student : public User {
public:
    Student(string n, string r) : User(n, r) {}

    void displayUser() override {
        cout << "\n--- Student Details ---\n";
        User::displayUser();
    }
};

// LOST ITEM CLASS

class LostItem {
private:
    string studentName, regNo;
    string itemName, category, location, description, photoPath;
    string lostDate;   // ⭐ NEW FIELD

public:
    // Constructor (UPDATED)
    LostItem(string sName, string rNo, string iName,
             string cat, string loc, string desc,
             string photo, string date)
    {
        studentName = sName;
        regNo = rNo;
        itemName = iName;
        category = cat;
        location = loc;
        description = desc;
        photoPath = photo;
        lostDate = date;   // ⭐ store date
    }

    // Save item to file
    void saveToFile() {
        ofstream file("lost_items.txt", ios::app);
        file << studentName << "|"
             << regNo << "|"
             << itemName << "|"
             << category << "|"
             << location << "|"
             << description << "|"
             << lostDate << "|"     // ⭐ save date
             << photoPath << endl;
        file.close();
    }

    void displayItem() {
        cout << "\nItem Saved Successfully!\n";
        cout << "Item: " << itemName << " (" << category << ")\n";
        cout << "Date Lost: " << lostDate << endl;   // ⭐ show date
        cout << "Location Lost: " << location << endl;
    }
};

// DATABASE CLASS
class LostItemDatabase {
private:
    vector<LostItem> lostItems;

public:
    void addLostItem(LostItem item) {
        lostItems.push_back(item);
        lostItems.back().saveToFile();
    }
};


// REPORT SERVICE
class ReportService {
public:
    static void reportLostItem(LostItemDatabase &db) {
        string name, regNo, itemName, category, location, description, photo, date;

        cout << "\n===== REPORT LOST ITEM =====\n";

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Register Number: ";
        getline(cin, regNo);

        cout << "\nSelect Category:\n";
        cout << "1. Electronics\n2. Stationery\n3. Accessories\n4. Documents\n";
        int choice;
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1: category = "Electronics"; break;
            case 2: category = "Stationery"; break;
            case 3: category = "Accessories"; break;
            case 4: category = "Documents"; break;
            default: category = "Others";
        }

        cout << "Enter Item Name: ";
        getline(cin, itemName);

        cout << "Enter Date Lost (DD/MM/YYYY): ";   // ⭐ NEW INPUT
        getline(cin, date);

        cout << "Enter Lost Location: ";
        getline(cin, location);

        cout << "Enter Description: ";
        getline(cin, description);

        cout << "Enter Photo Path: ";
        getline(cin, photo);

        Student s(name, regNo);
        s.displayUser();

        // ⭐ Pass date to constructor
        LostItem item(name, regNo, itemName, category, location, description, photo, date);
        db.addLostItem(item);

        item.displayItem();
    }
};


// MAIN FUNCTION

int main() {
    LostItemDatabase db;
    int choice;

    do {
        cout << "\n====== LOST & FOUND SYSTEM ======\n";
        cout << "1. Report Lost Item\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1)
            ReportService::reportLostItem(db);

    } while(choice != 0);

    return 0;
}