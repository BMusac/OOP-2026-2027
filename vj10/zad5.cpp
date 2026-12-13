
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

void hit_all(std::vector<int>& health, int damage) {
    std::for_each(
        health.begin(),
        health.end(),
        [damage](int& h) {
            h -= damage;
        }
    );
}

std::vector<int> heal_all(
    const std::vector<int>& health,
    int amount) {

    std::vector<int> result;

    std::transform(
        health.begin(),
        health.end(),
        std::back_inserter(result),
        [amount](int h) {
            return std::min(100, h + amount);
        }
    );

    return result;
}

std::vector<int> survivors(
    const std::vector<int>& health) {

    std::vector<int> result;

    std::copy_if(
        health.begin(),
        health.end(),
        std::back_inserter(result),
        [](int h) {
            return h > 0;
        }
    );

    return result;
}

std::vector<int> armor_damage(
    const std::vector<int>& attack,
    const std::vector<int>& armor) {

    std::vector<int> result;

    std::transform(
        attack.begin(),
        attack.end(),
        armor.begin(),
        std::back_inserter(result),
        [](int a, int b) {
            return std::max(0, a - b);
        }
    );

    return result;
}

void print(const std::string& label,
    const std::vector<int>& v) {

    std::cout << label << ":";

    for (int x : v)
        std::cout << ' ' << x;

    std::cout << '\n';
}

int main() {
    std::vector<int> health{ 40, 15, 100, 5, 70 };

    print("pocetak", health);

    hit_all(health, 20);

    print("nakon udarca", health);

    std::vector<int> healed = heal_all(health, 50);

    print("izlijeceni", healed);
    print("health", health);

    std::vector<int> alive = survivors(health);

    print("zivi", alive);

    hit_all(alive, 30);

    print("zivi nakon drugog udarca", survivors(alive));

    std::vector<int> attack{ 10, 25, 40, 5 };
    std::vector<int> armor{ 5, 30, 15, 5 };

    print("steta", armor_damage(attack, armor));

    return 0;
}
