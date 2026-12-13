
#include <iostream>
#include <string>
#include <vector>

class Inventory {
private:
    std::vector<std::string> items;
    int maxSize;

public:
    Inventory(int capacity) : maxSize(capacity) {}

    Inventory& operator+=(const std::string& item) {
        if (items.size() < maxSize)
            items.push_back(item);

        return *this;
    }

    std::string& operator[](int i) {
        return items[i];
    }

    const std::string& operator[](int i) const {
        return items[i];
    }

    int size() const {
        return items.size();
    }

    explicit operator bool() const {
        return !items.empty();
    }
};

void show(const Inventory& inv) {
    if (!inv) {
        std::cout << "prazno\n";
        return;
    }

    for (int i = 0; i < inv.size(); i++)
        std::cout << i << ": " << inv[i] << '\n';
}

int main() {
    Inventory bag(3);

    show(bag);

    bag += "mac";
    bag += "stit";
    bag += "kljuc";
    bag += "baklja";

    show(bag);

    bag[0] = "zlatni mac";

    std::cout << bag[0] << ' ' << bag.size() << '\n';

    if (bag)
        std::cout << "ima predmeta\n";

    return 0;
}
