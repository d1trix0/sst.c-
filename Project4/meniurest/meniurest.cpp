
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
// Paraso cekio informacija
void writeCheck(ostream& o) {
    o << "Sveiki atvyke i restorana!" << endl << endl;

    double subtotal = 0;

    for (int i = 0; i < menuList.size(); i++) {
        if (portions[i] > 0) {
            double sum = portions[i] * menuList[i].menuPrice;
            subtotal += sum;

            o << portions[i] << "  " << left << setw(40) << menuList[i].menuItem
                << right << setw(7) << fixed << setprecision(2) << sum << " EUR" << endl;
        }
    }

    double vat = subtotal * 0.21;
    double total = subtotal + vat;

    o << endl;
    o << left << setw(43) << "Tarpine suma" << right << setw(7) << fixed << setprecision(2) << subtotal << " EUR" << endl;
    o << left << setw(43) << "Mokesciai (21%)" << right << setw(7) << vat << " EUR" << endl;
    o << left << setw(43) << "Galutine suma" << right << setw(7) << total << " EUR" << endl;
}
// Isveda cekį i ekrana ir issaugo i receipt.txt
void printCheck() {
    writeCheck(cout);

    ofstream out("receipt.txt");

    if (!out) {
        cout << "Nepavyko sukurti receipt.txt" << endl;
        return;
    }

    writeCheck(out);
    out.close();

    cout << "\nCekis issaugotas faile receipt.txt" << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    getData();

    if (menuList.empty()) {
        cout << "Nepavyko nuskaityti menu.txt" << endl;
        return 0;
    }

    showMenu();

    int n = menuList.size();
    bool ordered = false;

    while (true) {
        int choice, quantity;

        cout << "\nPatiekalo numeris (0 - baigti): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        if (choice == 0) {
            if (ordered) break;
            cout << "Pasirinkite bent viena patiekala." << endl;
        }
        else if (choice < 1 || choice > n) {
            cout << "Neteisingas numeris. Leistinas intervalas: 1-" << n << endl;
        }
        else {
            cout << "Porciju skaicius: ";
            cin >> quantity;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                quantity = -1;
            }

            if (quantity < 1 || quantity > 50) {
                cout << "Neteisingas kiekis. Leistinas intervalas: 1-50" << endl;
            }
            else {
                portions[choice - 1] += quantity;
                ordered = true;
            }
        }
    }

    cout << endl;
    printCheck();

    return 0;
}



