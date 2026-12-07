#include <iostream>
#include <math.h>

class KvadratickaRovnice {
    double* a;
    double* b;
    double* c;

    double calcDiskriminant() const {
        return (*b) * (*b) -4 * (*a) * (*c);
    }

public:
    KvadratickaRovnice(double aVal = 0, double bVal = 0, double cVal = 0) {
        a = new double(aVal);
        b = new double(bVal);
        c = new double(cVal);
    }

    ~KvadratickaRovnice() {
        delete a;
        delete b;
        delete c;
        a = 0;
        b = 0;
        c = 0;
    }

    void setKoeficienty(double aVal, double bVal, double cVal) {
        *a = aVal;
        *b = bVal;
        *c = cVal;
    }

    void vypis() const {
        std::cout << "Rovnice: " << *a << "x^2 + " << b << "x + " << c << std::endl;
    }

    void solve() const {
        // a = 0 neni kvadraticka rovnice
        if (*a == 0) {
            if (*b == 0) {
                if (*c == 0) {
                    std::cout << "Nekonecno rieseni";
                }
                else {
                    std::cout << "Rovnice nema reseni";
                }
            }
            else {
                double x = -(*c) / (*b);
                std::cout << "Rovnice je linearna s korenom x = " << x << std::endl;
            }
            return;
        }

        // a != 0
        double diskriminant = calcDiskriminant();
        std::cout << "Diskriminant je: " << diskriminant << std::endl;

        if (diskriminant > 0) {
            double x1 = (-(*b) + std::sqrt(diskriminant)) / (2 * (*a));
            double x2 = (-(*b) - std::sqrt(diskriminant)) / (2 * (*a));

            std::cout << "Rovnice ma reseni: \nx1 = " << x1 << "\nx2 = " << x2 << std::endl;
        }
        else if (diskriminant == 0) {
            double x = -(*b) / (2 * (*a));

            std::cout << "Rovnice ma reseni: \nx = " << x << std::endl;
        }
        else {
            double realnaCast = -(*b) / (2 * (*a));
            double imaginarniCast = std::sqrt(-diskriminant) / (2 * (*a));
            std::cout << "x1 = " << realnaCast << " + " << std::abs(imaginarniCast) << "i" << std::endl;
            std::cout << "x2 = " << realnaCast << " - " << std::abs(imaginarniCast) << "i" << std::endl;
        }
    }
};



int main() {
    int volba = 0;
    KvadratickaRovnice rovnice;
    do {
        std::cout << "1. nastaveni koeficientu\n2. spocitat a vypsat reseni\n3.konec" << std::endl;
        std::cin >> volba;

        switch (volba) {
            case 1:
                double a;
                double b;
                double c;
                std::cout << "Zadejte koeficient A: ";
                std::cin >> a;
                std::cout << "Zadejte koeficient B: ";
                std::cin >> b;
                std::cout << "Zadejte koeficient C: ";
                std::cin >> c;

                rovnice.setKoeficienty(a, b, c);
                break;
            case 2:
                rovnice.solve();
                break;
            case 3:
                break;
            default:
                std::cout << "Neplatna volba, skuste znovu" << std::endl;
        }
    } while (volba != 3);

    return 0;
}