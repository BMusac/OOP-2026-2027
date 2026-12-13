
#include <iostream>
#include <string>
#include <vector>

class Enemy {
private:
    std::string name;
    int x;
    int y;
    int health;

public:
    Enemy(const std::string& n, int px, int py)
        : name(n), x(px), y(py), health(100) {}

    std::string get_name() const {
        return name;
    }

    int get_x() const {
        return x;
    }

    int get_y() const {
        return y;
    }

    int get_health() const {
        return health;
    }

    bool is_alive() const {
        return health > 0;
    }

    void move(int dx, int dy) {
        x += dx;
        y += dy;
    }

    void take_damage(int d) {
        health -= d;

        if (health < 0)
            health = 0;
    }
};

class Level {
private:
    int rows;
    int cols;
    std::vector<Enemy> enemies;

public:
    Level(int r, int c) : rows(r), cols(c) {}

    bool add(const Enemy& e) {
        if (e.get_x() < 0 || e.get_x() >= cols ||
            e.get_y() < 0 || e.get_y() >= rows)
            return false;

        enemies.push_back(e);
        return true;
    }

    void step(int dx, int dy) {
        for (int i = 0; i < enemies.size(); i++) {
            int newX = enemies[i].get_x() + dx;
            int newY = enemies[i].get_y() + dy;

            if (newX >= 0 && newX < cols &&
                newY >= 0 && newY < rows) {
                enemies[i].move(dx, dy);
            }
        }
    }

    void print() const {
        for (const Enemy& e : enemies) {
            std::cout << e.get_name() << " ("
                << e.get_x() << ", "
                << e.get_y() << ") "
                << e.get_health() << '\n';
        }
    }

    void draw() const {
        std::vector<char> board((rows + 2) * (cols + 2), '#');

        for (int i = 1; i <= rows; i++) {
            for (int j = 1; j <= cols; j++) {
                board[i * (cols + 2) + j] = '.';
            }
        }

        for (const Enemy& e : enemies) {
            int index = (e.get_y() + 1) * (cols + 2)
                + (e.get_x() + 1);

            board[index] = e.get_name()[0];
        }

        for (int i = 0; i < rows + 2; i++) {
            for (int j = 0; j < cols + 2; j++) {
                std::cout << board[i * (cols + 2) + j] << ' ';
            }
            std::cout << '\n';
        }
    }
};

int main() {
    Level level(5, 8);

    level.add(Enemy("Goblin", 2, 2));
    level.add(Enemy("Bat", 4, 1));
    level.add(Enemy("Ghost", 6, 3));

    std::cout << "Pocetak:\n";
    level.print();

    level.step(1, 0);

    std::cout << "\nNakon pomicanja:\n";
    level.print();

    std::cout << "\nPrikaz levela:\n";
    level.draw();

    return 0;
}
