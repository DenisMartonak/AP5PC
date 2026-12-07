#include <iostream>
#include <vector>
#include <string>
using namespace std;

const double PI = 3.14159265358979;

class GrafickyObjekt {
public:
    virtual double objem() const = 0;
    virtual double povrch() const = 0;
    virtual void vypis() const = 0;
    virtual ~GrafickyObjekt() {}
};

class Kvadr : public GrafickyObjekt {
    double a, b, c;
public:
    Kvadr(double a, double b, double c) : a(a), b(b), c(c) {}
    double objem() const override { return a * b * c; }
    double povrch() const override { return 2 * (a * b + a * c + b * c); }
    void vypis() const override {
        cout << "Kvadr a=" << a << " b=" << b << " c=" << c
             << "  V=" << objem() << "  S=" << povrch() << endl;
    }
};

class Valec : public GrafickyObjekt {
    double r, v;
public:
    Valec(double r, double v) : r(r), v(v) {}
    double objem() const override { return PI * r * r * v; }
    double povrch() const override { return 2 * PI * r * (r + v); }
    void vypis() const override {
        cout << "Valec r=" << r << " v=" << v
             << "  V=" << objem() << "  S=" << povrch() << endl;
    }
};

class Sprava {
    vector<Kvadr> kvadry;
    vector<Valec> valce;

    static void vypisJeden(int cislo, const GrafickyObjekt& g) {
        cout << cislo << ". ";
        g.vypis();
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

    void vypisVse() const {
        if (kvadry.empty() && valce.empty()) {
            cout << "Zadna telesa." << endl;
            return;
        }
        int cislo = 1;
        for (const Kvadr& k : kvadry) vypisJeden(cislo++, k);
        for (const Valec& v : valce) vypisJeden(cislo++, v);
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
        } else if (volba == 2) {
            double r, v;
            cout << "Zadej polomer a vysku: ";
            cin >> r >> v;
            sprava.pridejValec(r, v);
        } else if (volba == 3) {
            sprava.vypisVse();
            int cislo;
            cout << "Cislo telesa ke zruseni: ";
            cin >> cislo;
            if (sprava.zrus(cislo)) cout << "Zruseno." << endl;
            else cout << "Neplatne cislo." << endl;
        } else if (volba == 4) {
            sprava.vypisVse();
        } else if (volba == 5) {
            cout << "Soucet objemu:  " << sprava.soucetObjemu() << endl;
            cout << "Soucet povrchu: " << sprava.soucetPovrchu() << endl;
        } else if (volba != 0) {
            cout << "Neplatna volba." << endl;
        }
    } while (volba != 0);

    return 0;
}
