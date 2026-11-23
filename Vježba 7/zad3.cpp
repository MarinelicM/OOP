// Vjezba 7, zadatak 3: kopirajte klasu IntStack iz vjezbe 6 iznad main i dopunite je.

#include <iostream>
#include <utility>
using namespace std;
class IntStack {
private:
    int* niz;
    int n;
    int kapacitet;

public:

    IntStack(int pocetniKapacitet = 2) {
        kapacitet = pocetniKapacitet;
        n = 0;
        niz = new int[kapacitet];
    }

    ~IntStack() {
        delete[] niz;
    }

    IntStack(const IntStack& objekt) {
        cout << "copy konstruktor" << std::endl;
        n = objekt.n;
        kapacitet = objekt.kapacitet;
        niz = new int[kapacitet];

        for (int i = 0; i < n; i++) {
            niz[i] = objekt.niz[i];
        }
    }

    IntStack& operator=(const IntStack& objekt) {
        cout << "copy assignment" << std::endl;

        if (this == &objekt) {
            return *this;
        }

        int* noviNiz = new int[objekt.kapacitet];

        for (int i = 0; i < objekt.n; i++) {
            noviNiz[i] = objekt.niz[i];
        }

        delete[] niz;

        niz = noviNiz;
        n = objekt.n;
        kapacitet = objekt.kapacitet;

        return *this;
    }

    IntStack(IntStack&& objekt) {
        cout << "move konstruktor" << std::endl;

        niz = objekt.niz;
        n = objekt.n;
        kapacitet = objekt.kapacitet;

        objekt.niz = nullptr;
        objekt.n = 0;
        objekt.kapacitet = 0;
    }

    IntStack& operator=(IntStack&& objekt) {
        cout << "move assignment" << std::endl;

        if (this == &objekt) {
            return *this;
        }

        delete[] niz;

        niz = objekt.niz;
        n = objekt.n;
        kapacitet = objekt.kapacitet;

        objekt.niz = nullptr;
        objekt.n = 0;
        objekt.kapacitet = 0;

        return *this;
    }

    void push(int x) {
        if (n == kapacitet) {
            int noviKapacitet = kapacitet * 2;
            int* noviNiz = new int[noviKapacitet];

            for (int i = 0; i < n; i++) {
                noviNiz[i] = niz[i];
            }

            delete[] niz;
            niz = noviNiz;
            kapacitet = noviKapacitet;
        }

        niz[n] = x;
        n++;
    }

    void pop() {
        if (n > 0) {
            n--;
        }
    }

    int top() const {
        if (n == 0) {
            cout << "Stog je prazan!" << std::endl;
            return 0;
        }
        return niz[n - 1];
    }

    bool empty() const {
        return n == 0;
    }

    int size() const {
        return n;
    }

    int capacity() const {
        return kapacitet;
    }
};


int main()
{
    IntStack a;
    a.push(10);
    a.push(20);
    a.push(30);

    IntStack b = a;              // ispis: copy konstruktor
    b = a;                       // ispis: copy assignment
    IntStack c = std::move(a);   // ispis: move konstruktor
    b = std::move(c);            // ispis: move assignment

    std::cout << a.size() << ' ' << c.size() << ' ' << b.size() << ' ' << b.top() << '\n';
    return 0;
}

/*
Ocekivani ispis:

    copy konstruktor
    copy assignment
    move konstruktor
    move assignment
    0 0 3 30
*/
