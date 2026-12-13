
#include <iostream>
#include <string>
#include <vector>

class Enemy {
protected:
    std::string name;
    int health;

public:
    Enemy(const std::string& n, int h)
        : name(n), health(h) {}

    virtual ~Enemy() {
        std::cout << name << " nestaje\n";
    }

    virtual void take_damage(int d) {
        health -= d;

        if (health < 0)
            health = 0;
    }

    bool is_alive() const {
        return health > 0;
    }

    void print() const {
        std::cout << name << " " << health << '\n';
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 20) {}
};

class Bat : public Enemy {
private:
    int hits;

public:
    Bat() : Enemy("Bat", 15), hits(0) {}

    void take_damage(int d) override {
        hits++;

        if (hits % 2 == 0) {
            std::cout << "Bat izbjegne udarac\n";
            return;
        }

        Enemy::take_damage(d);
    }
};

class Ghost : public Enemy {
public:
    Ghost() : Enemy("Ghost", 30) {}

    void take_damage(int d) override {
        Enemy::take_damage(d / 2);
    }
};

class Level {
private:
    std::vector<Enemy*> enemies;

public:
    ~Level() {
        for (Enemy* e : enemies)
            delete e;
    }

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    void add(Enemy* e) {
        enemies.push_back(e);
    }

    int size() const {
        return enemies.size();
    }

    void explode(int d) {
        for (Enemy* e : enemies)
            e->take_damage(d);
    }

    void print() const {
        for (Enemy* e : enemies)
            e->print();
    }

    void remove_dead() {
        for (int i = 0; i < enemies.size();) {
            if (!enemies[i]->is_alive()) {
                delete enemies[i];
                enemies.erase(enemies.begin() + i);
            }
            else {
                i++;
            }
        }
    }
};

int main() {
    Level cave;

    cave.add(new Goblin);
    cave.add(new Bat);
    cave.add(new Ghost);
    cave.add(new Goblin);

    std::cout << cave.size() << '\n';

    cave.explode(10);
    cave.print();

    std::cout << "---\n";

    cave.explode(10);
    cave.print();

    std::cout << "---\n";

    cave.remove_dead();

    std::cout << cave.size() << '\n';
    std::cout << "--- kraj ---\n";

    return 0;
}
