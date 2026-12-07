#include <iostream>
#include <cmath>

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

    void posun(double dx, double dy) {
        setX(getX() + dx);
        setY(getY() + dy);
    }

    void otoc(double uhelStupne) {
        double a = uhelStupne * M_PI / 180.0;
        double cx = getX();
        double cy = getY();
        double nx = cx * std::cos(a) - cy * std::sin(a);
        double ny = cx * std::sin(a) + cy * std::cos(a);
        setX(nx);
        setY(ny);
    }

    // zkoseni: x' = x + kx*y, y' = y + ky*x
    void zkos(double kx, double ky) {
        double cx = getX();
        double cy = getY();
        double nx = cx + kx * cy;
        double ny = cy + ky * cx;
        setX(nx);
        setY(ny);
    }

    void zrcadliPodleX() { setY(-getY()); }
    void zrcadliPodleY() { setX(-getX()); }
    void zrcadliPodlePocatku() { setX(-getX()); setY(-getY()); }

    void vypis() const {
        std::cout << "Bod [" << getX() << ", " << getY() << "] je " << (jeViditelny() ? "viditelny" : "schovany") << std::endl;
    }
};

int main() {
    double x, y;
    std::cout << "Zadej souradnici x: ";
    std::cin >> x;
    std::cout << "Zadej souradnici y: ";
    std::cin >> y;
    Bod b(x,y);

    int volba;
    do {
        std::cout << "\nAktualni ";
        b.vypis();
        std::cout << "1 - Posun\n"
                     "2 - Otoceni kolem pocatku\n"
                     "3 - Zkoseni\n"
                     "4 - Zrcadleni\n"
                     "5 - Zobrazit / Uschovat \n"
                     "6 - Vypis\n"
                     "0 - Konec\n"
                     "Volba: ";
        if (!(std::cin >> volba)) break;

        switch (volba) {
            case 1: {
                double dx, dy;
                std::cout << "Posun v ose x: ";
                std::cin >> dx;
                std::cout << "Posun v ose y: ";
                std::cin >> dy;
                b.posun(dx, dy);
                break;
            }
            case 2: {
                double uhel;
                std::cout << "Uhel otoceni ve stupnich: ";
                std::cin >> uhel;
                b.otoc(uhel);
                break;
            }
            case 3: {
                double kx, ky;
                std::cout << "Koeficient zkoseni ve smeru x: ";
                std::cin >> kx;
                std::cout << "Koeficient zkoseni ve smeru y: ";
                std::cin >> ky;
                b.zkos(kx, ky);
                break;
            }
            case 4: {
                int z;
                std::cout << "1 - podle osy x\n"
                             "2 - podle osy y\n"
                             "3 - podle pocatku\n"
                             "Volba: ";
                std::cin >> z;
                if (z == 1) b.zrcadliPodleX();
                else if (z == 2) b.zrcadliPodleY();
                else if (z == 3) b.zrcadliPodlePocatku();
                else std::cout << "Neplatna volba." << std::endl;
                break;
            }
            case 5: {
                int v;
                std::cout << "1 - Zobrazit\n"
                             "2 - Uschovat\n"
                             "Volba: ";
                std::cin >> v;
                if (v == 1) b.zobraz();
                else if (v == 2) b.uschovej();
                else std::cout << "Neplatná volba." << std::endl;
                break;
            }
            case 6: {
                b.vypis();
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Neplatna volba." << std::endl;
        }
    } while (volba != 0);

    std::cout << "Vysledny ";
    b.vypis();
    return 0;
}
