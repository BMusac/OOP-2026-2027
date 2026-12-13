
#include <iostream>
#include <string>
#include <vector>

class Item {
protected:
    std::string title;

public:
    Item(const std::string& t) : title(t) {}

    virtual void print() const {
        std::cout << title;
    }

    virtual ~Item() = default;
};

class Book : public Item {
private:
    std::string author;

public:
    Book(const std::string& t, const std::string& a)
        : Item(t), author(a) {}

    void print() const override {
        std::cout << title << " (" << author << ")";
    }
};

class Film : public Item {
private:
    int minutes;

public:
    Film(const std::string& t, int m)
        : Item(t), minutes(m) {}

    void print() const override {
        std::cout << title << " [" << minutes << " min]";
    }
};

class Member {
private:
    std::string name;
    std::vector<Item*> items;

public:
    Member(const std::string& n) : name(n) {}

    void add(Item* item) {
        items.push_back(item);
    }

    Item* remove(int index) {
        if (index < 0 || index >= items.size())
            return nullptr;

        Item* item = items[index];
        items.erase(items.begin() + index);

        return item;
    }

    void print() const {
        std::cout << name << ":";

        for (Item* item : items) {
            std::cout << " ";
            item->print();
        }

        std::cout << '\n';
    }
};

class Library {
private:
    std::vector<Item*> items;

public:
    void add(Item* item) {
        items.push_back(item);
    }

    bool lend(int index, Member& member) {
        if (index < 0 || index >= items.size())
            return false;

        Item* item = items[index];

        items.erase(items.begin() + index);
        member.add(item);

        return true;
    }

    void take_back(Member& member, int index) {
        Item* item = member.remove(index);

        if (item != nullptr)
            items.push_back(item);
    }

    void print() const {
        std::cout << "knjiznica:";

        for (Item* item : items) {
            std::cout << " ";
            item->print();
        }

        std::cout << '\n';
    }
};

int main() {
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru",
        "Arthur C. Clarke");

    Library lib;

    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);

    lib.print();

    Member ana("Ana");

    std::cout << lib.lend(1, ana) << '\n';
    std::cout << lib.lend(5, ana) << '\n';

    lib.print();
    ana.print();

    lib.take_back(ana, 0);

    lib.print();
    ana.print();

    return 0;
}
