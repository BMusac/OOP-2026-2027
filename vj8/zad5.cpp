
#include <iostream>
#include <string>

class Account {
protected:
    std::string owner;
    double balance;

    void change(double amount) {
        balance += amount;
    }

public:
    Account(const std::string& name, double initial)
        : owner(name), balance(initial) {}

    virtual bool withdraw(double amount) {
        if (balance - amount < 0)
            return false;

        change(-amount);
        return true;
    }

    virtual void month_end() {}

    void print() const {
        std::cout << owner << ": " << balance << '\n';
    }

    virtual ~Account() = default;
};

class SavingsAccount : public Account {
private:
    double interest;

public:
    SavingsAccount(const std::string& name,
        double initial, double rate)
        : Account(name, initial), interest(rate) {}

    void month_end() override {
        change(balance * interest);
    }
};

class CurrentAccount : public Account {
private:
    double limit;

public:
    CurrentAccount(const std::string& name,
        double initial, double l)
        : Account(name, initial), limit(l) {}

    bool withdraw(double amount) override {
        if (balance - amount < -limit)
            return false;

        change(-amount);
        return true;
    }
};

void end_by_value(Account a) {
    a.month_end();
}

void end_by_ref(Account& a) {
    a.month_end();
}

int main() {
    SavingsAccount ana("Ana", 1000, 0.01);
    CurrentAccount marko("Marko", 100, 500);

    Account* accounts[] = { &ana, &marko };

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';

    std::cout << '\n';

    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();

    end_by_ref(ana);
    ana.print();

    return 0;
}
