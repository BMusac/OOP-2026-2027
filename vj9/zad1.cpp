
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>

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

    virtual void update() const {
        std::cout << name << '\n';
    }

    std::string get_name() const {
        return name;
    }

    int get_health() const {
        return health;
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 20) {}

    void update() const override {
        std::cout << "Goblin trci\n";
    }
};

class Bat : public Enemy {
private:
    int hits;

public:
    Bat() : Enemy("Bat", 15), hits(0) {}

    void take_damage(int d) override {
        hits++;

        if (hits % 2 == 1) {
            std::cout << "Bat izbjegne udarac\n";
            return;
        }

        Enemy::take_damage(d);
    }

    void update() const override {
        std::cout << "Bat leti\n";
    }
};

class Ghost : public Enemy {
public:
    Ghost() : Enemy("Ghost", 30) {}

    void take_damage(int d) override {
        Enemy::take_damage(d / 2);
    }

    void update() const override {
        std::cout << "Ghost lebdi\n";
    }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin")
        return std::make_unique<Goblin>();

    if (type == "bat")
        return std::make_unique<Bat>();

    if (type == "ghost")
        return std::make_unique<Ghost>();

    throw std::invalid_argument(
        "nepoznat neprijatelj: " + type
    );
}

class Level {
private:
    std::vector<std::unique_ptr<Enemy>> enemies;

public:
    void add(std::unique_ptr<Enemy> e) {
        enemies.push_back(std::move(e));
    }

    int size() const {
        return enemies.size();
    }

    void explode(int d) {
        for (auto& e : enemies)
            e->take_damage(d);

        enemies.erase(
            std::remove_if(
                enemies.begin(),
                enemies.end(),
                [](const std::unique_ptr<Enemy>& e) {
                    return !e->is_alive();
                }
            ),
            enemies.end()
                    );
    }

    void print() const {
        for (const auto& e : enemies)
            e->update();
    }
};

int main() {
    Level level;

    level.add(spawn("goblin"));
    level.add(spawn("bat"));
    level.add(spawn("ghost"));

    std::cout << level.size() << '\n';

    level.explode(10);
    level.explode(10);

    std::cout << level.size() << '\n';

    return 0;
}
