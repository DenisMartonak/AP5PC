#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// 1. Třída Jidlo – společný předek pro všechna jídla
// ============================================================
class Jidlo {
private:
    std::string typ;    // "polévka" nebo "hlavní chod"
    std::string nazev;  // název jídla
    double cena;        // cena jídla v Kč

public:
    // Konstruktor – nastaví typ, název a cenu jídla
    Jidlo(std::string typ, std::string nazev, const double cena)
        : typ(std::move(typ)), nazev(std::move(nazev)), cena(cena) {}

    // Virtuální destruktor – zajistí správné uvolnění odvozených objektů přes ukazatel na předka
    virtual ~Jidlo() = default;

    // Vrátí typ jídla
    const std::string& getTyp() const { return typ; }

    // Vrátí název jídla
    const std::string& getNazev() const { return nazev; }

    // Vrátí cenu jídla
    double getCena() const { return cena; }

    // Virtuální funkce – vypíše všechny základní informace o jídle
    virtual void vypis() const {
        std::cout << "[" << typ << "] " << nazev
                  << ", cena: " << std::fixed << std::setprecision(2) << cena << " Kc";
    }
};

// ============================================================
// 2. Třída Polevka – odvozená od Jidlo, navíc objem v ml
// ============================================================
class Polevka : public Jidlo {
private:
    int objemMl; // objem polévky v mililitrech

public:
    // Konstruktor – typ je pevně nastaven na "polévka"
    Polevka(std::string nazev, const double cena, const int objemMl)
        : Jidlo("polévka", std::move(nazev), cena), objemMl(objemMl) {}

    // Vrátí objem polévky v ml
    int getObjemMl() const { return objemMl; }

    // Překrytá funkce – vypíše informace o jídle včetně objemu polévky
    void vypis() const override {
        Jidlo::vypis();
        std::cout << ", objem: " << objemMl << " ml\n";
    }
};

// ============================================================
// 3. Třída HlavniChod – odvozená od Jidlo, navíc váha v gramech
// ============================================================
class HlavniChod : public Jidlo {
private:
    int vahaG; // váha pokrmu v gramech

public:
    // Konstruktor – typ je pevně nastaven na "hlavní chod"
    HlavniChod(std::string nazev, const double cena, const int vahaG)
        : Jidlo("hlavní chod", std::move(nazev), cena), vahaG(vahaG) {}

    // Vrátí váhu pokrmu v gramech
    int getVahaG() const { return vahaG; }

    // Překrytá funkce – vypíše informace o jídle včetně váhy hlavního chodu
    void vypis() const override {
        Jidlo::vypis();
        std::cout << ", vaha: " << vahaG << " g\n";
    }
};

// ============================================================
// 4. Třída Objednavka – spravuje objednaná jídla
// ============================================================
class Objednavka {
private:
    // Polymorfní kontejner – ukládá polévky i hlavní chody přes ukazatel na předka
    std::vector<std::unique_ptr<Jidlo>> jidla;

public:
    // Přidá jídlo do objednávky (objednávka převezme vlastnictví objektu)
    void pridej(std::unique_ptr<Jidlo> jidlo) {
        jidla.push_back(std::move(jidlo));
    }

    // Vypíše všechna jídla v objednávce
    void vypisJidla() const {
        if (jidla.empty()) {
            std::cout << "Objednavka je prazdna.\n";
            return;
        }
        int poradi = 1;
        for (const auto& jidlo : jidla) {
            std::cout << poradi++ << ". ";
            jidlo->vypis(); // volá se překrytá verze podle skutečného typu
        }
    }

    // Vrátí celkovou cenu všech jídel v objednávce
    double celkovaCena() const {
        double soucet = 0.0;
        for (const auto& jidlo : jidla) {
            soucet += jidlo->getCena();
        }
        return soucet;
    }
};

// ============================================================
// 5. Demonstrace použití
// ============================================================
// Vytvoří objednávku několika jídel a vypíše je včetně celkové ceny
int main() {
    Objednavka objednavka;

    objednavka.pridej(std::make_unique<Polevka>("Gulasova polevka", 59.0, 300));
    objednavka.pridej(std::make_unique<Polevka>("Cesnecka", 45.0, 250));
    objednavka.pridej(std::make_unique<HlavniChod>("Svickova na smetane", 189.0, 350));
    objednavka.pridej(std::make_unique<HlavniChod>("Smazeny syr s hranolky", 159.5, 300));

    std::cout << "=== Obsah objednavky ===\n";
    objednavka.vypisJidla();

    std::cout << "------------------------\n";
    std::cout << "Celkova cena: " << std::fixed << std::setprecision(2)
              << objednavka.celkovaCena() << " Kc\n";

    return 0;
}
