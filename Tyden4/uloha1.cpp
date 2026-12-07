#include <iostream>

class KomplexniCislo {
public:
    double realni;
    double imaginarni;

    KomplexniCislo(double re = 0, double im = 0) : realni(re), imaginarni(im) {}

    KomplexniCislo soucet(KomplexniCislo &k) {
        return KomplexniCislo(realni + k.realni, imaginarni + k.imaginarni);
    }

    KomplexniCislo rozdil(KomplexniCislo &k) {
        return KomplexniCislo(realni - k.realni, imaginarni - k.imaginarni);
    }

    void vypis() const {
        std::cout << realni;
        if (imaginarni < 0) {
            std::cout << " - ";
        }
        else {
            std::cout << " + ";
        }
        if (imaginarni < 0) {
            std::cout << -imaginarni;
        }
        else {
            std::cout << imaginarni;
        }
        std::cout << "i";
    }
};

int main() {
    double re, im;

    std::cout << "Prvni komplexni cislo - realna slozka: ";
    std::cin >> re;
    std::cout << "Prvni komplexni cislo - imaginarni slozka: ";
    std::cin >> im;
    KomplexniCislo k1(re, im);

    std::cout << "Druhe komplexni cislo - realna slozka: ";
    std::cin >> re;
    std::cout << "Druhe komplexni cislo - imaginarni slozka: ";
    std::cin >> im;
    KomplexniCislo k2(re, im);

    KomplexniCislo k3 = k1.soucet(k2);
    KomplexniCislo k4 = k1.rozdil(k2);

    std::cout << "\nk1 = "; k1.vypis();
    std::cout << "\nk2 = "; k2.vypis();
    std::cout << "\nSoucet  k1 + k2 = "; k3.vypis();
    std::cout << "\nRozdil  k1 - k2 = "; k4.vypis();
    std::cout << std::endl;

    return 0;
}
