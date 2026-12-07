#include <iostream>

class A {
public:
    A()  { std::cout << "Konstruktor tridy A\n"; }
    ~A() { std::cout << "Destruktor tridy A\n"; }
};
 class B : virtual public A {
//class B : public A {
public:
    B()  { std::cout << "Konstruktor tridy B\n"; }
    ~B() { std::cout << "Destruktor tridy B\n"; }
};

class C : virtual public A {
//class C : public A {
public:
    C()  { std::cout << "Konstruktor tridy C\n"; }
    ~C() { std::cout << "Destruktor tridy C\n"; }
};

class D : public B, public C {
public:
    D()  { std::cout << "Konstruktor tridy D\n"; }
    ~D() { std::cout << "Destruktor tridy D\n"; }
};

class E : public A {
public:
    E()  { std::cout << "Konstruktor tridy E\n"; }
    ~E() { std::cout << "Destruktor tridy E\n"; }
};

class F : public D, public E {
public:
    F()  { std::cout << "Konstruktor tridy F\n"; }
    ~F() { std::cout << "Destruktor tridy F\n"; }
};

int main() {
    F f;
    return 0;
}
