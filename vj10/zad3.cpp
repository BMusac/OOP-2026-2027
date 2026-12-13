
#include <iostream>
#include <string>
#include <queue>
#include <stdexcept>

struct Patient {
    std::string name;
    int urgency;

    bool operator<(const Patient& other) const {
        return urgency < other.urgency;
    }
};

class Clinic {
private:
    std::queue<Patient> normal;
    std::priority_queue<Patient> urgent;

public:
    void arrive(const std::string& name) {
        normal.push({ name, 0 });
    }

    void arrive_urgent(const std::string& name, int urgency) {
        if (urgency < 1 || urgency > 5)
            throw std::invalid_argument("neispravna hitnost");

        urgent.push({ name, urgency });
    }

    Patient next() {
        if (!urgent.empty()) {
            Patient p = urgent.top();
            urgent.pop();
            return p;
        }

        if (!normal.empty()) {
            Patient p = normal.front();
            normal.pop();
            return p;
        }

        throw std::logic_error("nitko ne ceka");
    }

    int waiting() const {
        return normal.size() + urgent.size();
    }
};

void print(const Patient& p) {
    std::cout << "pregled: "
        << p.name << " ("
        << p.urgency << ")\n";
}

int main() {
    Clinic clinic;

    clinic.arrive("Ana");
    clinic.arrive("Marko");

    clinic.arrive_urgent("Ivo", 3);

    clinic.arrive("Petra");

    clinic.arrive_urgent("Lucija", 5);

    std::cout << "ceka: "
        << clinic.waiting() << '\n';

    print(clinic.next());
    print(clinic.next());

    clinic.arrive_urgent("Tomislav", 4);

    while (clinic.waiting() > 0)
        print(clinic.next());

    try {
        clinic.next();
    }
    catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    return 0;
}
