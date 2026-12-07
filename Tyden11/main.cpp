#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

using namespace std;

class Predmet {
private:
    string nazev;
    vector<int> znamky;

public:
    explicit Predmet(const string& nazev) : nazev(nazev) {}

    const string& getNazev() const { return nazev; }
    const vector<int>& getZnamky() const { return znamky; }

    bool pridejZnamku(int znamka) {
        if (znamka < 1 || znamka > 5) {
            return false;
        }
        znamky.push_back(znamka);
        return true;
    }

    bool odeberZnamku(size_t index) {
        if (index >= znamky.size()) {
            return false;
        }
        znamky.erase(znamky.begin() + static_cast<long>(index));
        return true;
    }

    double prumer() const {
        if (znamky.empty()) {
            return 0.0;
        }
        int soucet = 0;
        for (int z : znamky) {
            soucet += z;
        }
        return static_cast<double>(soucet) / static_cast<double>(znamky.size());
    }

    void vypis() const {
        cout << "  " << nazev << ": ";
        if (znamky.empty()) {
            cout << "(zadne znamky)" << endl;
            return;
        }
        for (size_t i = 0; i < znamky.size(); ++i) {
            cout << znamky[i] << (i + 1 < znamky.size() ? ", " : "");
        }
        cout << "  | prumer: " << fixed << setprecision(2) << prumer() << endl;
    }
};


class Student {
private:
    string jmeno;
    string prijmeni;
    vector<Predmet> predmety;

public:
    Student(const string& jmeno, const string& prijmeni)
        : jmeno(jmeno), prijmeni(prijmeni) {}

    const string& getJmeno() const { return jmeno; }
    const string& getPrijmeni() const { return prijmeni; }
    const vector<Predmet>& getPredmety() const { return predmety; }

    Predmet* najdiPredmet(const string& nazev) {
        for (Predmet& p : predmety) {
            if (p.getNazev() == nazev) {
                return &p;
            }
        }
        return nullptr;
    }

    bool pridejPredmet(const string& nazev) {
        if (nazev.empty() || najdiPredmet(nazev) != nullptr) {
            return false;
        }
        predmety.emplace_back(nazev);
        return true;
    }

    bool odeberPredmet(const string& nazev) {
        for (auto it = predmety.begin(); it != predmety.end(); ++it) {
            if (it->getNazev() == nazev) {
                predmety.erase(it);
                return true;
            }
        }
        return false;
    }

    void vypis() const {
        cout << "Student: " << jmeno << " " << prijmeni << endl;
        if (predmety.empty()) {
            cout << "  (zadne predmety)" << endl;
            return;
        }
        for (const Predmet& p : predmety) {
            p.vypis();
        }
    }
};

string nactiRadek(const string& vyzva) {
    string s;
    cout << vyzva;
    getline(cin, s);
    return s;
}

int nactiCislo(const string& vyzva) {
    while (true) {
        cout << vyzva;
        int cislo;
        if (cin >> cislo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return cislo;
        }
        if (cin.eof()) {
            exit(0);
        }
        cout << "Neplatny vstup, zadejte cislo." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    string jmeno = nactiRadek("Zadejte jmeno studenta: ");
    string prijmeni = nactiRadek("Zadejte prijmeni studenta: ");
    Student student(jmeno, prijmeni);

    while (true) {
        cout << "\n===== MENU =====" << endl;
        cout << "1 - Pridat predmet" << endl;
        cout << "2 - Odebrat predmet" << endl;
        cout << "3 - Pridat znamku k predmetu" << endl;
        cout << "4 - Odebrat znamku z predmetu" << endl;
        cout << "5 - Vypsat predmety, znamky a prumery" << endl;
        cout << "0 - Konec" << endl;

        int volba = nactiCislo("Volba: ");

        switch (volba) {
            case 1: {
                string nazev = nactiRadek("Nazev predmetu: ");
                if (student.pridejPredmet(nazev)) {
                    cout << "Predmet '" << nazev << "' byl pridan." << endl;
                } else {
                    cout << "Predmet nelze pridat (prazdny nazev nebo uz existuje)." << endl;
                }
                break;
            }
            case 2: {
                string nazev = nactiRadek("Nazev predmetu k odebrani: ");
                if (student.odeberPredmet(nazev)) {
                    cout << "Predmet '" << nazev << "' byl odebran." << endl;
                } else {
                    cout << "Predmet '" << nazev << "' neexistuje." << endl;
                }
                break;
            }
            case 3: {
                string nazev = nactiRadek("Nazev predmetu: ");
                Predmet* p = student.najdiPredmet(nazev);
                if (p == nullptr) {
                    cout << "Predmet '" << nazev << "' neexistuje." << endl;
                    break;
                }
                int znamka = nactiCislo("Znamka (1-5): ");
                if (p->pridejZnamku(znamka)) {
                    cout << "Znamka pridana. Novy prumer: "
                         << fixed << setprecision(2) << p->prumer() << endl;
                } else {
                    cout << "Neplatna znamka, povolene jsou hodnoty 1-5." << endl;
                }
                break;
            }
            case 4: {
                string nazev = nactiRadek("Nazev predmetu: ");
                Predmet* p = student.najdiPredmet(nazev);
                if (p == nullptr) {
                    cout << "Predmet '" << nazev << "' neexistuje." << endl;
                    break;
                }
                if (p->getZnamky().empty()) {
                    cout << "Predmet nema zadne znamky." << endl;
                    break;
                }
                const vector<int>& zn = p->getZnamky();
                for (size_t i = 0; i < zn.size(); ++i) {
                    cout << "  [" << i + 1 << "] " << zn[i] << endl;
                }
                int poradi = nactiCislo("Poradi znamky k odebrani: ");
                if (poradi >= 1 && p->odeberZnamku(static_cast<size_t>(poradi - 1))) {
                    cout << "Znamka odebrana." << endl;
                } else {
                    cout << "Neplatne poradi znamky." << endl;
                }
                break;
            }
            case 5:
                student.vypis();
                break;
            case 0:
                cout << "Konec programu." << endl;
                return 0;
            default:
                cout << "Neznama volba." << endl;
        }
    }
}
