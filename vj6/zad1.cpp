
#include <iostream>
#include <stdexcept>

class IntStack {
private:
    int* data;
    int count;
    int cap;

public:
    IntStack(int capacity = 2)
        : data(new int[capacity]), count(0), cap(capacity) {
        if (capacity <= 0)
            throw std::invalid_argument("Kapacitet mora biti pozitivan");
    }

    ~IntStack() {
        delete[] data;
    }

    IntStack(const IntStack& other)
        : data(new int[other.cap]),
        count(other.count),
        cap(other.cap) {

        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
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

        data[count] = x;
        count++;
    }

    void pop() {
        if (empty())
            throw std::logic_error("Stog je prazan");

        count--;
    }

    int top() const {
        if (empty())
            throw std::logic_error("Stog je prazan");

        return data[count - 1];
    }

    bool empty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    int capacity() const {
        return cap;
    }
};

int main() {
    IntStack a;

    a.push(10);
    a.push(20);
    a.push(30);

    std::cout << "Velicina: " << a.size() << '\n';
    std::cout << "Kapacitet: " << a.capacity() << '\n';
    std::cout << "Top: " << a.top() << '\n';

    IntStack b = a;

    b.pop();

    std::cout << "A top: " << a.top() << '\n';
    std::cout << "B top: " << b.top() << '\n';

    return 0;
}
