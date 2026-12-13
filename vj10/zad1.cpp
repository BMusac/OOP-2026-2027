
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class Box {
private:
    T value;
    bool filled;

public:
    Box() : value{}, filled(false) {}

    Box(const T& x) : value(x), filled(true) {}

    void set(const T& x) {
        value = x;
        filled = true;
    }

    void clear() {
        filled = false;
    }

    bool is_empty() const {
        return !filled;
    }

    const T& get() const {
        if (!filled)
            throw std::logic_error("kutija je prazna");

        return value;
    }

    T get_or(T fallback) const {
        if (filled)
            return value;

        return fallback;
    }
};

struct Song {
    std::string title;
    std::string artist;

    Song(const std::string& t, const std::string& a)
        : title(t), artist(a) {}
};

std::ostream& operator<<(std::ostream& out, const Song& s) {
    return out << s.title << " (" << s.artist << ")";
}

int main() {
    Box<int> score;

    std::cout << std::boolalpha;
    std::cout << score.is_empty() << '\n';
    std::cout << score.get_or(0) << '\n';

    score.set(120);

    std::cout << score.is_empty() << ' '
        << score.get() << ' '
        << score.get_or(0) << '\n';

    Box<Song> current(Song("B.Y.O.B.", "SOAD"));

    std::cout << current.get() << '\n';

    current.set(Song("Kalopsia", "QOTSA"));

    std::cout << current.get() << '\n';

    current.clear();

    std::cout << current.is_empty() << '\n';

    try {
        std::cout << current.get() << '\n';
    }
    catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    return 0;
}
