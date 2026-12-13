
#include <iostream>

class Ticket {
private:
    int number;
    static int nextNumber;

public:
    Ticket() {
        number = ++nextNumber;
    }

    Ticket(const Ticket&) = delete;

    int get_number() const {
        return number;
    }
};

int Ticket::nextNumber = 0;

void print(const Ticket& t) {
    std::cout << t.get_number() << '\n';
}

int main() {
    Ticket t1;
    Ticket t2;

    print(t1);
    print(t2);


    return 0;
}
