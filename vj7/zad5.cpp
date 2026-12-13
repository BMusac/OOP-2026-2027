
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

struct Vec2 {
    int x;
    int y;
};

struct Enemy {
    std::string name;
    Vec2 position;
};

class InRange {
private:
    Vec2 center;
    int range;

public:
    InRange(Vec2 c, int r) : center(c), range(r) {}

    bool operator()(const Enemy& e) const {
        int dx = e.position.x - center.x;
        int dy = e.position.y - center.y;

        return dx * dx + dy * dy <= range * range;
    }
};

int main() {
    std::vector<Enemy> enemies = {
        {"Goblin", {2, 2}},
        {"Troll", {6, 1}},
        {"Bat", {3, 5}},
        {"Ghost", {0, 0}},
        {"Slime", {7, 7}}
    };

    Vec2 player{ 3, 3 };

    InRange near(player, 2);

    std::cout << near(enemies[0]) << ' '
        << near(enemies[1]) << '\n';

    int count1 = std::count_if(
        enemies.begin(),
        enemies.end(),
        near
    );

    std::cout << count1 << '\n';

    int range = 2;

    int count2 = std::count_if(
        enemies.begin(),
        enemies.end(),
        [player, range](const Enemy& e) {
            int dx = e.position.x - player.x;
    int dy = e.position.y - player.y;

    return dx * dx + dy * dy <= range * range;
        }
    );

    std::cout << count2 << '\n';

    return 0;
}
