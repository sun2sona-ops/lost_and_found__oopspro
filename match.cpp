#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;

class Item {
public:
    string name, regNo, itemName, category, location, desc, date, image;
};

vector<Item> loadFile(string filename) {
    vector<Item> list;
    ifstream file(filename);
    string line;
    while(getline(file, line)) {
        if(line.empty()) continue;
        stringstream ss(line);
        Item i;
        getline(ss, i.name, '|');
        getline(ss, i.regNo, '|');
        getline(ss, i.itemName, '|');
        getline(ss, i.category, '|');
        getline(ss, i.location, '|');
        getline(ss, i.desc, '|');
        getline(ss, i.date, '|');
        getline(ss, i.image, '|'); // 8th Column
        list.push_back(i);
    }
    return list;
}

void saveLost(vector<Item> lost) {
    ofstream file("lost.txt");
    for(auto &i : lost)
        file << i.name << "|" << i.regNo << "|" << i.itemName << "|" << i.category << "|"
             << i.location << "|" << i.desc << "|" << i.date << "|" << i.image << endl;
}

int main() {
    auto lost = loadFile("lost.txt");
    auto found = loadFile("found.txt");
    ofstream matchFile("matches.txt", ios::app);
    vector<Item> remainingLost;

    for(auto &l : lost) {
        bool matched = false;
        for(auto &f : found) {
            if(l.itemName == f.itemName && l.category == f.category) {
                matchFile << l.itemName << " returned to " << l.name << endl;
                matched = true;
                break;
            }
        }
        if(!matched) remainingLost.push_back(l);
    }
    saveLost(remainingLost);
    cout << "Matching complete!" << endl;
    return 0;
}