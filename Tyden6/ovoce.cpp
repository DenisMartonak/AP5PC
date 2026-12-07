#include <iostream>
#include <string>

class Hrusky;

class Jablka {
private:
    int koupeno;
    int prodano;

public:
    Jablka(int koupeno, int prodano) : koupeno(koupeno), prodano(prodano) {}

    friend void vypisSkladu(const Jablka& jablka, const Hrusky& hrusky);
};

class Hrusky {
private:
    int koupeno;
    int prodano;

public:
    Hrusky(int koupeno, int prodano) : koupeno(koupeno), prodano(prodano) {}

    friend void vypisSkladu(const Jablka& jablka, const Hrusky& hrusky);
};

void vypisSkladu(const Jablka& jablka, const Hrusky& hrusky) {
    int aktualneJablek = jablka.koupeno - jablka.prodano;
    int aktualneHrusek = hrusky.koupeno - hrusky.prodano;
    int celkemOvoce = aktualneJablek + aktualneHrusek;

    std::cout << "Jablka ve skladu: " << aktualneJablek << " ks (koupeno: " << jablka.koupeno << ", prodano: " << jablka.prodano << ")\n";
    std::cout << "Hrusky ve skladu: " << aktualneHrusek << " ks (koupeno: " << hrusky.koupeno << ", prodano: " << hrusky.prodano << ")\n";
    std::cout << "Celkove mnozstvi ve skladu: " << celkemOvoce << " ks\n";
}

int main() {
    int x,y;
    std::cout << "Zadajte pocet jablk:\nKoupeno: ";
    std::cin >> x;
    std::cout << "Prodano: ";
    std::cin >> y;
    Jablka skladJablek(x, y);

    std::cout << "Zadajte pocet hrusek:\nKoupeno: ";
    std::cin >> x;
    std::cout << "Prodano: ";
    std::cin >> y;
    Hrusky skladHrusek(x, y);

    vypisSkladu(skladJablek, skladHrusek);

    return 0;
}