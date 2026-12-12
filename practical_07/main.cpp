#include <iostream>

// ---------- FUNCTION OVERLOADING: same name, different parameter lists ----------
int add(int a, int b)             { return a + b; }
double add(double a, double b)    { return a + b; }
int add(int a, int b, int c)      { return a + b + c; }

// ---------- OPERATOR OVERLOADING on ComplexNumber ----------
class ComplexNumber {
    double real, imag;
public:
    ComplexNumber(double r = 0, double i = 0) : real(r), imag(i) {}

    ComplexNumber operator+(const ComplexNumber& o) const {
        return ComplexNumber(real + o.real, imag + o.imag);
    }
    ComplexNumber operator-(const ComplexNumber& o) const {
        return ComplexNumber(real - o.real, imag - o.imag);
    }
    friend std::ostream& operator<<(std::ostream& os, const ComplexNumber& c) {
        os << c.real << (c.imag >= 0 ? " + " : " - ") << (c.imag >= 0 ? c.imag : -c.imag) << "i";
        return os;
    }
};

int main() {
    std::cout << "--- Function Overloading ---\n";
    std::cout << "add(int,int)       : add(5, 7)       = " << add(5, 7) << "\n";
    std::cout << "add(double,double) : add(2.5, 3.75)  = " << add(2.5, 3.75) << "\n";
    std::cout << "add(int,int,int)   : add(1, 2, 3)    = " << add(1, 2, 3) << "\n";

    std::cout << "\n--- Operator Overloading (ComplexNumber) ---\n";
    ComplexNumber c1(3, 4), c2(1, -2);
    std::cout << "c1 = " << c1 << "\n";
    std::cout << "c2 = " << c2 << "\n";
    std::cout << "c1 + c2 = " << (c1 + c2) << "\n";
    std::cout << "c1 - c2 = " << (c1 - c2) << "\n";
    // Test case: adding zero must give the same number
    std::cout << "Test: c1 + (0+0i) = " << (c1 + ComplexNumber()) << "\n";
    return 0;
}
