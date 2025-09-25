#include <iostream>
using namespace std;

class FuzzyNumber {
private:
    double xl;
    double x;
    double xr;

public:
    
    FuzzyNumber(double left, double middle, double right) {
        if (left > middle || middle > right) {
            throw invalid_argument("Некоректні значення для нечіткого числа!");
        }
        xl = left;
        x = middle;
        xr = right;
    }

    
    void print() const {
        cout << "(" << xl << ", " << x << ", " << xr << ")";
    }

    
    FuzzyNumber add(const FuzzyNumber& b) const {
        return FuzzyNumber(xl + b.xl, x + b.x, xr + b.xr);
    }

    
    FuzzyNumber sub(const FuzzyNumber& b) const {
        return FuzzyNumber(xl - b.xr, x - b.x, xr - b.xl);
    }

    
    FuzzyNumber mul(const FuzzyNumber& b) const {
        return FuzzyNumber(xl * b.xl, x * b.x, xr * b.xr);
    }

    
    FuzzyNumber inverse() const {
        if (xl <= 0 || xr <= 0) {
            throw domain_error("Обернене число не існує (xl <= 0 або xr <= 0)");
        }
        return FuzzyNumber(1.0 / xr, 1.0 / x, 1.0 / xl);
    }

    
    FuzzyNumber div(const FuzzyNumber& b) const {
        if (b.xl <= 0 || b.xr <= 0) {
            throw domain_error("Ділення на некоректне нечітке число!");
        }
        return FuzzyNumber(xl / b.xr, x / b.x, xr / b.xl);
    }
};


int main() {
    try {
        FuzzyNumber A(1, 2, 3);
        FuzzyNumber B(2, 3, 4);

        cout << "A = "; A.print(); cout << endl;
        cout << "B = "; B.print(); cout << endl;

        cout << "A + B = "; A.add(B).print(); cout << endl;
        cout << "A - B = "; A.sub(B).print(); cout << endl;
        cout << "A * B = "; A.mul(B).print(); cout << endl;
        cout << "1 / A = "; A.inverse().print(); cout << endl;
        cout << "A / B = "; A.div(B).print(); cout << endl;

    }
    catch (exception& e) {
        cout << "Помилка: " << e.what() << endl;
    }
    return 0;
}