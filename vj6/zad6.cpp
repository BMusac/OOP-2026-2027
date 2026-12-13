
#include <iostream>
#include <string>
#include <cassert>

class RecentlyPlayed {
private:
    std::string* songs;
    int cap;
    int count;
    int next;

public:
    RecentlyPlayed(int capacity)
        : songs(nullptr), cap(capacity), count(0), next(0) {

        assert(capacity > 0);
        songs = new std::string[cap];
    }

    ~RecentlyPlayed() {
        delete[] songs;
    }

    RecentlyPlayed(const RecentlyPlayed& other)
        : songs(new std::string[other.cap]),
        cap(other.cap),
        count(other.count),
        next(other.next) {

        for (int i = 0; i < cap; i++)
            songs[i] = other.songs[i];
    }

    void play(const std::string& title) {
        songs[next] = title;

        next = (next + 1) % cap;

        if (count < cap)
            count++;
    }

    int size() const {
        return count;
    }

    int capacity() const {
        return cap;
    }

    std::string get(int i) const {
        if (i < 0 || i >= count)
            return "";

        int index = (next - 1 - i + cap) % cap;

        return songs[index];
    }

    void print() const {
        for (int i = 0; i < count; i++) {
            if (i > 0)
                std::cout << ", ";

            std::cout << get(i);
        }

        std::cout << '\n';
    }
};

int main() {
    RecentlyPlayed recent(3);

    recent.play("Song A");
    recent.play("Song B");
    recent.play("Song C");

    recent.print();

    recent.play("Song D");

    recent.print();

    std::cout << "Najnovija: " << recent.get(0) << '\n';
    std::cout << "Broj pjesama: " << recent.size() << '\n';

    RecentlyPlayed copy = recent;

    std::cout << "Kopija: ";
    copy.print();

    return 0;
}
