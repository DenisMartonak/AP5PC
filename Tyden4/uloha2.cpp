#include <iostream>
#include <cmath>

class Bod {
private:
    double x;
    double y;
    
public:
    Bod(double x = 0, double y = 0) : x(x), y(y) {}

    void posun(double dx, double dy) {
        x += dx;
        y += dy;
    }

    void otoc(double uhelStupne) {
        double a = uhelStupne * M_PI / 180.0;
        double nx = x * std::cos(a) - y * std::sin(a);
        double ny = x * std::sin(a) + y * std::cos(a);
        x = nx;
        y = ny;
    }

    // zkoseni: x' = x + kx*y, y' = y + ky*x
    void zkos(double kx, double ky) {
        double nx = x + kx * y;
        double ny = y + ky * x;
        x = nx;
        y = ny;
    }

    void zrcadliPodleX() { y = -y; }
    void zrcadliPodleY() { x = -x; }
    void zrcadliPodlePocatku() { x = -x; y = -y; }

    void vypis() const {
        std::cout << "Bod [" << x << ", " << y << "]" << std::endl;
    }
};

int main() {
    double x, y;
    std::cout << "Zadej souradnici x: ";
    std::cin >> x;
    std::cout << "Zadej souradnici y: ";
    std::cin >> y;
    Bod b(x, y);

    int volba;
    do {
        std::cout << "\nAktualni ";
        b.vypis();
        std::cout << "1 - Posun\n"
                     "2 - Otoceni kolem pocatku\n"
                     "3 - Zkoseni\n"
                     "4 - Zrcadleni\n"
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
