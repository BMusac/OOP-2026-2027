
#include <iostream>
#include <utility>

class IntStack {
private:
    int* data;
    int count;
    int cap;

public:
    IntStack(int capacity = 2)
        : data(new int[capacity]), count(0), cap(capacity) {}

    ~IntStack() {
        delete[] data;
    }

    IntStack(const IntStack& other)
        : data(new int[other.cap]),
        count(other.count),
        cap(other.cap) {

        std::cout << "copy konstruktor\n";

        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }

    IntStack& operator=(const IntStack& other) {
        std::cout << "copy assignment\n";

        if (this == &other)
            return *this;

        int* newData = new int[other.cap];

        for (int i = 0; i < other.count; i++)
            newData[i] = other.data[i];

        delete[] data;

        data = newData;
        count = other.count;
        cap = other.cap;

        return *this;
    }

    IntStack(IntStack&& other) noexcept
        : data(other.data),
        count(other.count),
        cap(other.cap) {

        std::cout << "move konstruktor\n";

        other.data = nullptr;
        other.count = 0;
        other.cap = 0;
    }

    // Move assignment
    IntStack& operator=(IntStack&& other) noexcept {
        std::cout << "move assignment\n";

        if (this == &other)
            return *this;

        delete[] data;

        data = other.data;
        count = other.count;
        cap = other.cap;

        other.data = nullptr;
        other.count = 0;
        other.cap = 0;

        return *this;
    }

    void push(int x) {
        if (count == cap) {
            int newCap = cap * 2;
            int* newData = new int[newCap];

            for (int i = 0; i < count; i++)
                newData[i] = data[i];

            delete[] data;
            data = newData;
            cap = newCap;
        }

        data[count++] = x;
    }

    void pop() {
        if (count > 0)
            count--;
    }

    int top() const {
        return data[count - 1];
    }

    int size() const {
        return count;
    }
};

int main() {
    IntStack a;

    a.push(10);
    a.push(20);
    a.push(30);

    IntStack b = a;
    b = a;

    IntStack c = std::move(a);
    b = std::move(c);

    std::cout << a.size() << ' '
        << c.size() << ' '
        << b.size() << ' '
        << b.top() << '\n';

    return 0;
}
