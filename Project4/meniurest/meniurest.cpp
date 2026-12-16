
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;


class MenuItem {
private:
    string menuItem;
    double menuPrice;

public:
    MenuItem() {
        menuItem = "";
        menuPrice = 0;
    }

    MenuItem(string name, double price) {
        menuItem = name;
        menuPrice = price;
    }

    string getName() const {
        return menuItem;
    }

    double getPrice() const {
        return menuPrice;
    }

    void setName(string name) {
        menuItem = name;
    }

    void setPrice(double price) {
        if (price > 0) {
            menuPrice = price;
        }
    }
};


MenuItem* menuList = nullptr;
int* portions = nullptr;

int menuCount = 0;

// Nuskaito meniu is failo
void getData() {
    ifstream f("menu.txt");
    string line;

    if (!f) {
        return;
    }

    getline(f, line); // praleidziame antraste

    while (getline(f, line)) {
        menuCount++;
    }

    f.close();

    menuList = new MenuItem[menuCount];
    portions = new int[menuCount]();

    f.open("menu.txt");
    getline(f, line); // praleidziame antraste

    for (int i = 0; i < menuCount; i++) {
        getline(f, line);

        int pos = line.find_last_of(',');

        string name = line.substr(0, pos);
        double price = stod(line.substr(pos + 1));

        menuList[i] = MenuItem(name, price);
    }

    f.close();
}
// Parodo meniu
void showMenu() {
    cout << "Sveiki atvyke i restorana!" << endl << endl;

    for (int i = 0; i < menuCount; i++) {
        cout << i + 1 << ". " << menuList[i].getName() << "  "
            << fixed << setprecision(2) << menuList[i].getPrice() << " EUR" << endl;
    }

    cout << endl;
    cout << "Iveskite patiekalo numeri (1-" << menuCount << "), tada porciju skaiciu." << endl;
    cout << "Norint baigti, iveskite 0." << endl;
}
// Paraso cekio informacija
void writeCheck(ostream& o) {
    o << "Sveiki atvyke i restorana!" << endl << endl;

    double subtotal = 0;

    for (int i = 0; i < menuCount; i++) {
        if (portions[i] > 0) {
            double sum = portions[i] * menuList[i].getPrice();
            subtotal += sum;

            o << portions[i] << "  " << left << setw(40) << menuList[i].getName()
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

    if (menuList == nullptr || menuCount == 0) {
        cout << "Nepavyko nuskaityti menu.txt" << endl;
        return 0;
    }

    showMenu();

    int n = menuCount;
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
    delete[] menuList;
    delete[] portions;

    return 0;
}



