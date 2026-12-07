#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Autobus {
    int cislo;
    vector<string> zastavky;
public:
    Autobus(int cislo, vector<string> zastavky) : cislo(cislo), zastavky(zastavky) {}

    void vypis() const {
        cout << "Spoj " << cislo << ": ";
        for (int i = 0; i < (int)zastavky.size(); i++) {
            if (i > 0) cout << " - ";
            cout << zastavky[i];
        }
        cout << endl;
    }

    bool projizdi(const string& mesto) const {
        for (const string& z : zastavky)
            if (z == mesto) return true;
        return false;
    }
};

int main() {
    vector<Autobus> spoje = {
        Autobus(10, {"Praha", "Kolin", "Pardubice", "Hradec Kralove"}),
        Autobus(20, {"Brno", "Jihlava", "Havlickuv Brod", "Praha"}),
        Autobus(30, {"Ostrava", "Olomouc", "Brno"}),
        Autobus(40, {"Plzen", "Praha", "Liberec"}),
        Autobus(50, {"Zlin", "Kromeriz", "Olomouc", "Ostrava"})
    };

    int volba;
    do {
        cout << "\n--- MENU ---" << endl;
        cout << "1 - Vypsat vsechny spoje" << endl;
        cout << "2 - Vyhledat spoj podle mesta" << endl;
        cout << "0 - Konec" << endl;
        cout << "Volba: ";
        cin >> volba;

        if (volba == 1) {
            for (const Autobus& a : spoje) a.vypis();
        } else if (volba == 2) {
            string mesto;
            cout << "Zadej mesto: ";
            cin.ignore();
            getline(cin, mesto);
            bool nalezeno = false;
            for (const Autobus& a : spoje) {
                if (a.projizdi(mesto)) {
                    a.vypis();
                    nalezeno = true;
                }
            }
            if (!nalezeno) cout << "Zadny spoj neprojizdi mestem " << mesto << "." << endl;
        } else if (volba != 0) {
            cout << "Neplatna volba." << endl;
        }
    } while (volba != 0);

    return 0;
}
