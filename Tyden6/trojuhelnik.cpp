#include <iostream>
#include <cmath>

class Bod {
private:
    float x, y;

public:
    Bod(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}

    float getX() const { return x; }
    float getY() const { return y; }
};

class trojuhelnik {
private:
    Bod A;
    Bod B;
    Bod C;
    float obsah = 0.0f, obvod = 0.0f;

    float delkaStrany(const Bod p1, const Bod p2) const {
        return std::sqrt(std::pow(p2.getX() - p1.getX(), 2) + std::pow(p2.getY() - p1.getY(), 2));
    }

public:
    trojuhelnik(Bod A = 0, Bod B = 0, Bod C = 0): A(A), B(B), C(C) {}

    void setBody(Bod A, Bod B, Bod C) {
        this->A = A;
        this->B = B;
        this->C = C;
    }

    float obvodTrojuhelniku() {
        float a = delkaStrany(A, B);
        float b = delkaStrany(B, C);
        float c = delkaStrany(C, A);

        this->obvod = a + b + c;
        return obvod;
    }

    float obsahTrojuhelniku() {
        float a = delkaStrany(B, C);
        float b = delkaStrany(A, C);
        float c = delkaStrany(A, B);

        // Heronuv vzorec: S = sqrt(s * (s - a) * (s - b) * (s - c))
        float s = (a + b + c) / 2.0f;

        this->obsah = std::sqrt(s * (s - a) * (s - b) * (s - c));
        return obsah;
    }

    bool isValid() {
        float a = delkaStrany(B, C);
        float b = delkaStrany(A, C);
        float c = delkaStrany(A, B);

        if (a + b > c && a + c > b && b + c > a) {
            return true;
        }
        std::cout << "Trojuhelnik je neplatny, zadejte strany znovu" << std::endl;
        return false;
    }
};

int main() {
    float x,y;
    trojuhelnik troj;
    while (!troj.isValid()) {
        std::cout << "Zadajte suradnice bodu A:\nX: ";
        std::cin >> x;
        std::cout << "Y: ";
        std::cin >> y;
        Bod a(x,y);
        std::cout << "Zadajte suradnice bodu B:\nX: ";
        std::cin >> x;
        std::cout << "Y: ";
        std::cin >> y;
        Bod b(x,y);
        std::cout << "Zadajte suradnice bodu C:\nX: ";
        std::cin >> x;
        std::cout << "Y: ";
        std::cin >> y;
        Bod c(x,y);
        troj.setBody(a, b, c);
    }


    std::cout << "Obvod trojuhelniku: " << troj.obvodTrojuhelniku() << std::endl;
    std::cout << "Obsah trojuhelniku (Heronuv vzorec): " << troj.obsahTrojuhelniku() << std::endl;

    return 0;
}