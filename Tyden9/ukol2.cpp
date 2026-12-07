#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int N = 3;

class Matice {
private:
    int m[N][N];

public:
    Matice() {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                m[i][j] = 0;
    }

    void naplnNahodne(int min, int max) {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                m[i][j] = min + rand() % (max - min + 1);
    }

    void vypis() {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++)
                cout << m[i][j] << "\t";
            cout << endl;
        }
        cout << endl;
    }

    Matice operator+(Matice druha) {
        Matice vysledek;
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                vysledek.m[i][j] = m[i][j] + druha.m[i][j];
        return vysledek;
    }

    Matice operator-(Matice druha) {
        Matice vysledek;
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                vysledek.m[i][j] = m[i][j] - druha.m[i][j];
        return vysledek;
    }

    void operator++() {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                m[i][j]++;
    }

    void operator--() {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                m[i][j]--;
    }
};

int main() {
    srand(time(0));

    int min, max;
    cout << "Zadej dolni mez rozsahu: ";
    cin >> min;
    cout << "Zadej horni mez rozsahu: ";
    cin >> max;

    Matice m1, m2;
    m1.naplnNahodne(min, max);
    m2.naplnNahodne(min, max);

    cout << "\nMatice 1:" << endl;
    m1.vypis();
    cout << "Matice 2:" << endl;
    m2.vypis();

    Matice m3 = m1 + m2;
    cout << "Matice 3 = Matice 1 + Matice 2:" << endl;
    m3.vypis();

    ++m1;
    --m2;
    cout << "Matice 1 po inkrementaci:" << endl;
    m1.vypis();
    cout << "Matice 2 po dekrementaci:" << endl;
    m2.vypis();

    Matice m4 = m1 - m2;
    cout << "Matice 4 = Matice 1 - Matice 2:" << endl;
    m4.vypis();

    return 0;
}
