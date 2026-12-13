
#include <iostream>

class Board {
private:
    int r;
    int c;
    char* data;
    char border;

    int index(int i, int j) const {
        return i * c + j;
    }

public:
    Board(int rows, int cols, char ch)
        : r(rows), c(cols), data(new char[rows * cols]), border(ch) {

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                data[index(i, j)] = ch;
            }
        }
    }

    ~Board() {
        delete[] data;
    }

    Board(const Board& other)
        : r(other.r),
        c(other.c),
        data(new char[other.r * other.c]),
        border(other.border) {

        for (int i = 0; i < r * c; i++)
            data[i] = other.data[i];
    }

    void set(int i, int j, char ch) {
        if (i < 0 || i >= r || j < 0 || j >= c)
            return;

        if (i == 0 || i == r - 1 ||
            j == 0 || j == c - 1)
            return;

        data[index(i, j)] = ch;
    }

    char get(int i, int j) const {
        if (i < 0 || i >= r || j < 0 || j >= c)
            return '\0';

        return data[index(i, j)];
    }

    int rows() const {
        return r;
    }

    int cols() const {
        return c;
    }

    void print() const {
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                std::cout << data[index(i, j)] << ' ';
            }
            std::cout << '\n';
        }
    }
};

int main() {
    Board board(5, 7, '#');

    board.set(1, 1, 'A');
    board.set(2, 3, 'B');
    board.set(3, 5, 'C');

    board.print();

    Board copy = board;

    std::cout << "\nKopija:\n";
    copy.print();

    return 0;
}
