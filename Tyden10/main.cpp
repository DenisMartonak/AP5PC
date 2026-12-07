#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

const double PI = 3.1415;

ofstream soubor("vystup.txt");

class GrafickyObjekt {
public:
    virtual double objem() const = 0;
    virtual double povrch() const = 0;
    virtual void vypis(ostream& out) const = 0;
    virtual ~GrafickyObjekt() {}
};

class Kvadr : public GrafickyObjekt {
    double a, b, c;
public:
    Kvadr(double a, double b, double c) : a(a), b(b), c(c) {}
    double objem() const override { return a * b * c; }
    double povrch() const override { return 2 * (a * b + a * c + b * c); }
    void vypis(ostream& out) const override {
        out << "Kvadr a=" << a << " b=" << b << " c=" << c
             << "  V=" << objem() << "  S=" << povrch() << endl;
    }
};

class Valec : public GrafickyObjekt {
    double r, v;
public:
    Valec(double r, double v) : r(r), v(v) {}
    double objem() const override { return PI * r * r * v; }
    double povrch() const override { return 2 * PI * r * (r + v); }
    void vypis(ostream& out) const override {
        out << "Valec r=" << r << " v=" << v
             << "  V=" << objem() << "  S=" << povrch() << endl;
    }
};

class Sprava {
    vector<Kvadr> kvadry;
    vector<Valec> valce;

    static void vypisJeden(ostream& out, int cislo, const GrafickyObjekt& g) {
        out << cislo << ". ";
        g.vypis(out);
    }

public:
    void pridejKvadr(double a, double b, double c) { kvadry.push_back(Kvadr(a, b, c)); }
    void pridejValec(double r, double v) { valce.push_back(Valec(r, v)); }

    bool zrus(int cislo) {
        int i = cislo - 1;
        if (i >= 0 && i < (int)kvadry.size()) {
            kvadry.erase(kvadry.begin() + i);
            return true;
        }
        i -= kvadry.size();
        if (i >= 0 && i < (int)valce.size()) {
            valce.erase(valce.begin() + i);
            return true;
        }
        return false;
    }

    void vypisVse(ostream& out) const {
        if (kvadry.empty() && valce.empty()) {
            out << "Zadna telesa." << endl;
            return;
        }
        int cislo = 1;
        for (const Kvadr& k : kvadry) vypisJeden(out, cislo++, k);
        for (const Valec& v : valce) vypisJeden(out, cislo++, v);
    }

    double soucetObjemu() const {
        double s = 0;
        for (const Kvadr& k : kvadry) s += k.objem();
        for (const Valec& v : valce) s += v.objem();
        return s;
    }

    double soucetPovrchu() const {
        double s = 0;
        for (const Kvadr& k : kvadry) s += k.povrch();
        for (const Valec& v : valce) s += v.povrch();
        return s;
    }
};

int main() {
    Sprava sprava;
    int volba;

    do {
        cout << "\n--- MENU ---" << endl;
        cout << "1 - Pridat kvadr" << endl;
        cout << "2 - Pridat valec" << endl;
        cout << "3 - Zrusit teleso" << endl;
        cout << "4 - Vypsat vsechna telesa" << endl;
        cout << "5 - Soucet objemu a povrchu" << endl;
        cout << "0 - Konec" << endl;
        cout << "Volba: ";
        cin >> volba;

        if (volba == 1) {
            double a, b, c;
            cout << "Zadej strany a b c: ";
            cin >> a >> b >> c;
            sprava.pridejKvadr(a, b, c);
            Kvadr k(a, b, c);
            cout << "Pridan: ";
            k.vypis(cout);
            soubor << "Pridan: ";
            k.vypis(soubor);
        } else if (volba == 2) {
            double r, v;
            cout << "Zadej polomer a vysku: ";
            cin >> r >> v;
            sprava.pridejValec(r, v);
            Valec val(r, v);
            cout << "Pridan: ";
            val.vypis(cout);
            soubor << "Pridan: ";
            val.vypis(soubor);
        } else if (volba == 3) {
            sprava.vypisVse(cout);
            int cislo;
            cout << "Cislo telesa ke zruseni: ";
            cin >> cislo;
            if (sprava.zrus(cislo)) {
                cout << "Zruseno teleso c. " << cislo << endl;
                soubor << "Zruseno teleso c. " << cislo << endl;
            } else {
                cout << "Neplatne cislo." << endl;
                soubor << "Neplatne cislo pri ruseni: " << cislo << endl;
            }
        } else if (volba == 4) {
            cout << "Vypis vsech teles:" << endl;
            soubor << "Vypis vsech teles:" << endl;
            sprava.vypisVse(cout);
            sprava.vypisVse(soubor);
        } else if (volba == 5) {
            cout << "Soucet objemu:  " << sprava.soucetObjemu() << endl;
            cout << "Soucet povrchu: " << sprava.soucetPovrchu() << endl;
            soubor << "Soucet objemu:  " << sprava.soucetObjemu() << endl;
            soubor << "Soucet povrchu: " << sprava.soucetPovrchu() << endl;
        } else if (volba != 0) {
            cout << "Neplatna volba." << endl;
        }
    } while (volba != 0);

    soubor << "Konec programu." << endl;
    soubor.close();

    return 0;
}
