
#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

vector<menuItemType> menuList;
vector<int> portions;

// Nuskaito meniu is failo
void getData() {
    ifstream f("menu.txt");
    string line;

    getline(f, line); // praleidziame antraste

    while (getline(f, line)) {
        int pos = line.find_last_of(',');

        menuItemType item;
        item.menuItem = line.substr(0, pos);// pries
        item.menuPrice = stod(line.substr(pos + 1)); //po   stod(is teksto i skaiciu)

        menuList.push_back(item);
    }

	portions.assign(menuList.size(), 0); // asign portions vector with zeros
}
// Parodo meniu
void showMenu() {
    cout << "Sveiki atvyke i restorana!" << endl << endl;

    for (int i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". " << menuList[i].menuItem << "  "
            << fixed << setprecision(2) << menuList[i].menuPrice << " EUR" << endl;
    }

    cout << endl;
    cout << "Iveskite patiekalo numeri (1-" << menuList.size() << "), tada porciju skaiciu." << endl;
    cout << "Norint baigti, iveskite 0." << endl;
}


