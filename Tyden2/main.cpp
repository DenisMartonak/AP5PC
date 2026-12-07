#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>

using namespace std;
struct Zamestnanec {
    string FirstName;
    string LastName;
    int BirthYear;
    float Salary;
};

void createZamestnanci(vector<Zamestnanec>& zamestnanci) {
    int pocet;
    cout << "Zadejte pocet zamestnancu: ";
    cin >> pocet;

    for (int i = 0; i < pocet; ++i) {
        Zamestnanec z;
        cout << "\n--- Zamestnanec c. " << i + 1 << " ---\n";
        cout << "Jmeno: ";
        cin >> z.FirstName;
        cout << "Prijmeni: ";
        cin >> z.LastName;
        cout << "Rok narozeni: ";
        cin >> z.BirthYear;
        cout << "Vyse platu (CZK): ";
        cin >> z.Salary;
        zamestnanci.push_back(z);
    }
}

void changeSalary(vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.size() == 0) {
        return;
    }
    int index = 0;
    cout << "Vyberte cislo zamestnance od 1 po " << zamestnanci.size() << endl;
    cin >> index;
    if (index >= 1 && index <= zamestnanci.size()) {
        double newSalary;
        cout << "Zadejte novy plat v CZK: " << endl;
        cin >> newSalary;
        zamestnanci[index - 1].Salary = newSalary;
        cout << "Plat uspesne zmenen" << endl;
    }
    else {
        cout << "Zamestnanec nenalezen" << endl;
    }
}

void averageSalary(vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.size() == 0) {
        return;
    }
    int totalSalary = 0;
    for (int i = 0; i < zamestnanci.size(); ++i) {
        totalSalary += zamestnanci[i].Salary;
    }
    float averageSalary = totalSalary / zamestnanci.size();
    cout << "Prumerna mzda vsech zamestnancu je: " << averageSalary << endl;
}

void oldestName(vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.size() == 0) {
        return;
    }
    int maxAge = -1;
    int index;
    for (int i = 0; i < zamestnanci.size(); ++i) {
        if (2026 - zamestnanci[i].BirthYear > maxAge) {
            maxAge = 2026 - zamestnanci[i].BirthYear;
            index = i;
        }
    }
    cout << "Nejstarsi zamestnanec je: " << zamestnanci[index].FirstName << " " << zamestnanci[index].LastName << endl;
}

void youngestName(vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.size() == 0) {
        return;
    }
    int minAge = 9999;
    int index;
    for (int i = 0; i < zamestnanci.size(); ++i) {
        if (2026 - zamestnanci[i].BirthYear < minAge) {
            minAge = 2026 - zamestnanci[i].BirthYear;
            index = i;
        }
    }
    cout << "Nejmladsi zamestnanec je: " << zamestnanci[index].FirstName << " " << zamestnanci[index].LastName << endl;
}

void printAllEmployees(vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.size() == 0) {
        return;
    }
    ofstream ZapisSoubor("zapis.txt");
    for (int i = 0; i < zamestnanci.size(); ++i) {
        cout << "Zamestnanec cislo " << i + 1 << " je: " << zamestnanci[i].FirstName << " " << zamestnanci[i].LastName << endl;
        cout << "Narozen: " << zamestnanci[i].BirthYear << " S platem: " << zamestnanci[i].Salary << endl;

        ZapisSoubor << "Zamestnanec cislo " << i + 1 << " je: " << zamestnanci[i].FirstName << " " << zamestnanci[i].LastName << " Narozen: " << zamestnanci[i].BirthYear << " S platem: " << zamestnanci[i].Salary << endl;
    }
    ZapisSoubor.close();
}

int main() {
    vector<Zamestnanec> zamestnanci;
    createZamestnanci(zamestnanci);



    int choice;
    while (true) {
        cout << "Vyberte moznost programu: (1: zmenit plat zamestnancovi\n2: Vypocitat prumernou mzdu\n"
                "3: Vypsat nejstarsiho a nejmladsiho zamestnance\n4:Vypis vsech zamestnancu\n5: Ukoncit program" << endl;
        cin >> choice;
        switch (choice) {
            case 1:
                changeSalary(zamestnanci);
                break;
            case 2:
                averageSalary(zamestnanci);
                break;
            case 3:
                oldestName(zamestnanci);
                youngestName(zamestnanci);
                break;
            case 4:
                printAllEmployees(zamestnanci);
                break;
            case 5:
                return 0;
        }
        cout << "" << endl;
    }

    return 0;
}