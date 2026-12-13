
#include <iostream>
#include <iomanip>

class Money {
private:
    int cents;

public:
    Money(int euros = 0, int cent = 0) {
        cents = euros * 100 + cent;
    }

    Money& operator+=(const Money& other) {
        cents += other.cents;
        return *this;
    }

    friend Money operator+(Money a, const Money& b) {
        a += b;
        return a;
    }

    friend bool operator<(const Money& a, const Money& b) {
        return a.cents < b.cents;
    }

    friend std::ostream& operator<<(std::ostream& out,
        const Money& m) {
        int euros = m.cents / 100;
        int cent = m.cents % 100;

        if (m.cents < 0) {
            out << "-";
            euros = -euros;
            cent = -cent;
        }

        out << euros << '.'
            << std::setw(2) << std::setfill('0') << cent
            << " EUR";

        return out;
    }

    friend std::istream& operator>>(std::istream& in, Money& m) {
        int euros;
        int cent;
        char dot;

        if (!(in >> euros >> dot >> cent))
            return in;

        if (dot != '.') {
            in.setstate(std::ios::failbit);
            return in;
        }

        m.cents = euros * 100 + (euros < 0 ? -cent : cent);

        return in;
    }
};

int main() {
    Money a(1, 5);
    Money b(0, 95);

    std::cout << a << " + " << b << " = "
        << a + b << '\n';

    Money price;

    std::cout << "Unesi iznos: ";

    if (std::cin >> price)
        std::cout << price << '\n';
    else
        std::cout << "Neispravan iznos\n";

    return 0;
}
