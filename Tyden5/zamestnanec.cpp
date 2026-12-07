#include <cstring>
#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>

using namespace std;

class Zamestnanec {
private:
    char* FirstName;
    string LastName;
    int BirthYear;
    float Salary;

public:
    Zamestnanec(const string& jm = "", const string& pr = "", int rok = 0, float plat = 0.0f) {
        FirstName = new char[jm.length() + 1];
        strcpy(FirstName, jm.c_str());
        LastName = pr;
        BirthYear = rok;
        Salary = plat;
    }

    Zamestnanec(const Zamestnanec& zdroj) {
        FirstName = new char[strlen(zdroj.FirstName) + 1];
        strcpy(FirstName, zdroj.FirstName);
        LastName = zdroj.LastName;
        BirthYear = zdroj.BirthYear;
        Salary = zdroj.Salary;
    }

    ~Zamestnanec() {
        delete[] FirstName;
        FirstName = 0;
    }

    string getJmeno() const {return FirstName;}
    string getPrijmeni() const {return LastName;}
    int getBirthYear() const {return BirthYear;}
    float getSalary() const {return Salary;}

    void vypisInfo() const {
        cout << "Jmeno: " << FirstName << " " << LastName << "\nRok narozeni: " << BirthYear << "\n Plat: " << Salary << endl;
    }
};

void createZamestnanci(vector<Zamestnanec>& zamestnanci) {
    int volba;
    if (!zamestnanci.empty()) {
        cout << "\nChcete:\n1. Zadat noveho zamestnance rucne\n2. Zkopirovat stavajiciho zamestnance\nVolba: ";
        cin >> volba;
    }

    if (volba == 2 && !zamestnanci.empty()) {
        cout << "\nVyberte cislo zamestnance ke kopirovani (1 az " << zamestnanci.size() << "): ";
        int idx;
        cin >> idx;

        if (idx >= 1 && idx <= zamestnanci.size()) {
            Zamestnanec kopie(zamestnanci[idx - 1]);
            zamestnanci.push_back(kopie);
            cout << "Zamestnanec byl uspesne zkopirovan.\n";
        } else {
            cout << "Neplatny index!\n";
        }
    } else {
        string jm, pr;
        int rok;
        float pl;

        cout << "\nZadejte jmeno: ";
        cin >> jm;
        cout << "Zadejte prijmeni: ";
        cin >> pr;
        cout << "Zadejte rok narozeni: ";
        cin >> rok;
        cout << "Zadejte plat: ";
        cin >> pl;

        zamestnanci.push_back(Zamestnanec(jm, pr, rok, pl));
    }
}

void prumernaMzda(const vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.empty()) {
        cout << "Seznam zamestnancu je prazdny.\n";
        return;
    }

    double soucetMzdy = 0.0;
    for (const Zamestnanec& z : zamestnanci) {
        soucetMzdy += z.getSalary();
    }

    cout << "Prumerny plat vsech zamestnancu je: " << (soucetMzdy / zamestnanci.size()) << endl;
}

void vypisNejstarsiANejmladsi(const vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.empty()) {
        cout << "Seznam zamestnancu je prazdny.\n";
        return;
    }

    int idxNejstarsi = 0;
    int idxNejmladsi = 0;

    for (int i = 1; i < zamestnanci.size(); ++i) {
        if (zamestnanci[i].getBirthYear() < zamestnanci[idxNejstarsi].getBirthYear()) {
            idxNejstarsi = i;
        }
        if (zamestnanci[i].getBirthYear() > zamestnanci[idxNejmladsi].getBirthYear()) {
            idxNejmladsi = i;
        }
    }

    cout << "Nejstarsi zamestnanec: " << zamestnanci[idxNejstarsi].getJmeno() << " " << zamestnanci[idxNejstarsi].getPrijmeni() << " (rok narozeni " << zamestnanci[idxNejstarsi].getBirthYear() << ")\n";

    cout << "Nejmladsi zamestnanec: " << zamestnanci[idxNejmladsi].getJmeno() << " " << zamestnanci[idxNejmladsi].getPrijmeni() << " (rok narozeni " << zamestnanci[idxNejmladsi].getBirthYear() << ")\n";
}

void vypisVsechnyZamestnance(const vector<Zamestnanec>& zamestnanci) {
    if (zamestnanci.empty()) {
        cout << "Seznam zamestnancu je prazdny.\n";
        return;
    }

    ofstream zapisSoubor("zapis.txt");
    cout << "\nSeznam zamestnancu:\n";

    for (int i = 0; i < zamestnanci.size(); ++i) {
        cout << i + 1 << ". ";
        zamestnanci[i].vypisInfo();

        if (zapisSoubor.is_open()) {
            zapisSoubor << "Zamestnanec cislo " << i + 1 << ": " << zamestnanci[i].getJmeno() << " " << zamestnanci[i].getPrijmeni() << ", Narozen: " << zamestnanci[i].getBirthYear() << ", Plat: " << zamestnanci[i].getSalary() << endl;
        }
    }
    zapisSoubor.close();
}

int main() {
    vector<Zamestnanec> zamestnanci;
    int vyber;

    do {
        cout << "1. Vlozeni noveho zamestnance\n";
        cout << "2. Vypocet prumerne mzdy vsech zamestnancu\n";
        cout << "3. Vypsani jmena a prijmeni nejstarsiho a nejmladsiho zamestnance\n";
        cout << "4. Vypsani vsech zamestnancu na obrazovku\n";
        cout << "5. Ukonceni programu\n";
        cout << "Volba: " << endl;
        cin >> vyber;

        switch (vyber) {
            case 1:
                createZamestnanci(zamestnanci);
                break;
            case 2:
                prumernaMzda(zamestnanci);
                break;
            case 3:
                vypisNejstarsiANejmladsi(zamestnanci);
                break;
            case 4:
                vypisVsechnyZamestnance(zamestnanci);
                break;
            case 5:
                break;
            default:
                cout << "Neplatna volba\n";
                break;
        }
    } while (vyber != 5);
    return 0;
}