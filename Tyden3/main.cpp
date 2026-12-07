#include <iostream>

class Cislo {
private:
    double hodnota;
public:
    void setHodnota(double newHodnota) {
        hodnota = newHodnota;
    }

    void printHodnota() {
        std::cout << hodnota << std::endl;
    }
};

class Zlomek {
private:
    double citatel;
    double menovatel;
public:
    void setCitatel(double newCitatel) {
        citatel = newCitatel;
    }
    void setMenovatel(double newMenovatel) {
        if (newMenovatel == 0) {
            std::cout << "Menovatel nesmi byt 0" << std::endl;
            menovatel = 1;
        } else {
            menovatel = newMenovatel;
        }
    }
    void printCitatel() {
        std::cout << citatel << std::endl;
    }
    void printMenovatel() {
        std::cout << menovatel << std::endl;
    }
    void printZlomek() {
        std::cout << "Zlomek: " << citatel << " / " << menovatel << std::endl;
    }
    double calculateZlomek() {
        if (menovatel == 0) {
            std::cout << "Zlomek nesmi byt 0" << std::endl;
            return 0;
        }
        return citatel / menovatel;
    }

};

int main() {
    std::cout << "ULOHA 1" << std::endl;
    Cislo mojeCislo;
    double vstup;

    std::cout << "Zadejte hodnotu cisla: " << std::endl;
    std::cin >> vstup;

    mojeCislo.setHodnota(vstup);
    mojeCislo.printHodnota();

    std::cout << "ULOHA 2" << std::endl;
    Zlomek mojZlomek;
    double vstupCitatel, vstupMenovatel;

    std::cout << "Zadejte hodnotu citatele: " << std::endl;
    std::cin >> vstupCitatel;

    std::cout << "Zadejte hodnotu menovatele: " << std::endl;
    std::cin >> vstupMenovatel;


    while (vstupMenovatel == 0) {
        std::cout << "Menovatel nesmi byt 0" << std::endl;
        std::cout << "Zadejte hodnotu menovatele: " << std::endl;
        std::cin >> vstupMenovatel;
    }

    mojZlomek.setMenovatel(vstupMenovatel);
    mojZlomek.setCitatel(vstupCitatel);

    mojZlomek.printCitatel();
    mojZlomek.printMenovatel();

    mojZlomek.printZlomek();

    std::cout << "Vysledek zlomku je: " << mojZlomek.calculateZlomek() << std::endl;

    return 0;
}