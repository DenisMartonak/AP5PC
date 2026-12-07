#include <iostream>

class Poloha {
public:
    Poloha() : x(0), y(0) {}
    Poloha(double x, double y) : x(x) , y(y) {}

protected:
    double x;
    double y;
    double getX() const { return x; }
    double getY() const { return y; }
    void setX(double val) { x = val; }
    void setY(double val) { y = val; }
};

class Bod : public Poloha {
private:
    bool isVisible;

public:
    Bod() : Poloha(), isVisible(false) {}
    Bod(double x, double y) : Poloha(x, y), isVisible(true) {}

    void zobraz() { isVisible = true; }
    void uschovej() { isVisible = false; }
    bool jeViditelny() const { return isVisible; }


    void setPoloha(double dx, double dy) {
        setX(dx);
        setY(dy);
    }

    void vypis() const {
        std::cout << "Bod [" << getX() << ", " << getY() << "] je " << (jeViditelny() ? "Viditelny" : "Schovany") << std::endl;
    }
};

class Kruh : public Bod {
private:
    double polomer;

public:
    Kruh() : Bod(), polomer(0) {}
    Kruh(double x, double y, double r) : Bod(x,y), polomer(r) {}

    void setPolomer(double r) {
        if (r > 0) {
            polomer = r;
        }
        else {
            std::cout << "Polomer musi byt vacsi nez 0" << std::endl;
        }
    }

    void vypis() const {
        std::cout << "Kruh ve stredu [" << getX() << ", " << getY() << "] s polomerom " << polomer << " je" << (jeViditelny() ? "viditelny" : "schovany") << std::endl;
    }

};

int main() {
    double x, y, r;

    std::cout << "Zadej souradnice x bodu: ";
    std::cin >> x;
    std::cout << "Zadej souradnice y bodu: ";
    std::cin >> y;
    Bod b(x, y);

    std::cout << "Zadej souradnice x stredu kruhu: ";
    std::cin >> x;
    std::cout << "Zadej souradnice y stredu kruhu: ";
    std::cin >> y;
    std::cout << "Zadej polomer kruhu: ";
    std::cin >> r;
    Kruh k(x, y, r);

    b.vypis();
    k.vypis();

    int volba;
    do {
        std::cout << "1 - Zmena bodu\n"
                     "2 - Zobrazit / Uschovat bod\n"
                     "3 - Zmena stredu kruhu\n"
                     "4 - Zmena polomeru kruhu\n"
                     "5 - Zobrazit / Uschovat kruh \n"
                     "6 - vypis bod\n"
                     "7 - vypis kruh\n"
                     "0 - Konec\n"
                     "Volba: ";
        if (!(std::cin >> volba)) break;

        switch (volba) {
            case 1: {
                double nx, ny;
                std::cout << "Zadejte souradnice x bodu: ";
                std::cin >> nx;
                std::cout << "Zadejte souradnice y bodu: ";
                std::cin >> ny;
                b.setPoloha(nx, ny);
                break;
            }
            case 2: {
                int v;
                std::cout << "1 - Zobrazit bod\n2 - Uschovat bod\nVolba: ";
                std::cin >> v;
                if (v == 1) b.zobraz();
                else if (v == 2) b.uschovej();
                else std::cout << "Neplatna volba." << std::endl;
                break;
            }
            case 3: {
                double nx, ny;
                std::cout << "Nove x pro kruh: ";
                std::cin >> nx;
                std::cout << "Nove y pro kruh: ";
                std::cin >> ny;
                k.setPoloha(nx, ny);
                break;
            }
            case 4: {
                double nr;
                std::cout << "Novy polomer: ";
                std::cin >> nr;
                k.setPolomer(nr);
                break;
            }
            case 5: {
                int v;
                std::cout << "1 - Zobrazit kruh\n2 - Uschovat kruh\nVolba: ";
                std::cin >> v;
                if (v == 1) k.zobraz();
                else if (v == 2) k.uschovej();
                else std::cout << "Neplatna volba." << std::endl;
                break;
            }
            case 6: {
                b.vypis();
                break;
            }
            case 7: {
                k.vypis();
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Neplatna volba." << std::endl;
        }
    } while (volba != 0);

    std::cout << "Vysledny bod: " << std::endl;
    b.vypis();
    std::cout << "Vysledny kruh: " << std::endl;
    k.vypis();
    return 0;
}
