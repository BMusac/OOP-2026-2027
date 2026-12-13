
#include <iostream>
#include <string>

class Animal {
public:
    virtual int legs() const = 0;
    virtual std::string species() const = 0;

    virtual ~Animal() = default;
};

class Insect : public Animal {
public:
    int legs() const override {
        return 6;
    }
};

class Spider : public Animal {
public:
    int legs() const override {
        return 8;
    }
};

class Bird : public Animal {
public:
    int legs() const override {
        return 2;
    }
};

class Cockroach : public Insect {
public:
    std::string species() const override {
        return "Cockroach";
    }
};

class Tarantula : public Spider {
public:
    std::string species() const override {
        return "Tarantula";
    }
};

class Sparrow : public Bird {
public:
    std::string species() const override {
        return "Sparrow";
    }
};

class Counter {
private:
    int total;

public:
    Counter() : total(0) {}

    void add(const Animal& animal) {
        std::cout << animal.species() << '\n';
        total += animal.legs();
    }

    int get_total() const {
        return total;
    }
};

int main() {
    Cockroach cockroach;
    Tarantula tarantula;
    Sparrow sparrow;

    Counter counter;

    counter.add(cockroach);
    counter.add(tarantula);
    counter.add(sparrow);

    std::cout << "Ukupno nogu: "
        << counter.get_total() << '\n';

    return 0;
}
