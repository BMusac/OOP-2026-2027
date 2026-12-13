#include <iostream>
#include <string>
#include <stdexcept>

template <typename T>
class MinMax {
private:
    T minimum;
    T maximum;
    bool hasValue;

public:
    MinMax();

    void add(const T& x);

    const T& min() const;

    const T& max() const;
};

template <typename T>
MinMax<T>::MinMax()
    : minimum{}, maximum{}, hasValue(false) {}

template <typename T>
void MinMax<T>::add(const T& x) {
    if (!hasValue) {
        minimum = x;
        maximum = x;
        hasValue = true;
    }
    else {
        if (x < minimum)
            minimum = x;

        if (maximum < x)
            maximum = x;
    }
}

template <typename T>
const T& MinMax<T>::min() const {
    if (!hasValue)
        throw std::logic_error("nema vrijednosti");

    return minimum;
}

template <typename T>
const T& MinMax<T>::max() const {
    if (!hasValue)
        throw std::logic_error("nema vrijednosti");

    return maximum;
}

struct Song {
    std::string title;
    std::string artist;
    int seconds;
};

bool operator<(const Song& a, const Song& b) {
    return a.seconds < b.seconds;
}

std::ostream& operator<<(std::ostream& out, const Song& s) {
    out << s.title << " ("
        << s.seconds / 60 << ':';

    if (s.seconds % 60 < 10)
        out << '0';

    out << s.seconds % 60 << ')';

    return out;
}

int main() {
    MinMax<int> temp_range;

    for (int t : {4, -2, 7, 0, 3})
        temp_range.add(t);

    std::cout << temp_range.min() << ' '
        << temp_range.max() << '\n';

    MinMax<double> price_range;

    price_range.add(2.5);

    std::cout << price_range.min() << ' '
        << price_range.max() << '\n';

    price_range.add(1.99);
    price_range.add(3.2);

    std::cout << price_range.min() << ' '
        << price_range.max() << '\n';

    MinMax<Song> song_range;

    song_range.add({ "Darkness", "RATM", 221 });
    song_range.add({ "B.Y.O.B.", "SOAD", 255 });
    song_range.add({ "Kalopsia", "QOTSA", 278 });
    song_range.add({ "Fight Like a Brave", "RHCP", 233 });

    std::cout << "najkraca: "
        << song_range.min() << '\n';

    std::cout << "najduza: "
        << song_range.max() << '\n';

    MinMax<char> empty;

    try {
        std::cout << empty.min() << '\n';
    }
    catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    return 0;
}
