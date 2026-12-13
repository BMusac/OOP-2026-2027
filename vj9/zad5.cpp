
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

struct Position {
    int x;
    int y;

    Position operator+(const Position& other) const {
        return {
            x + other.x,
            y + other.y
        };
    }

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Tile {
    Wall,
    Floor,
    Door
};

class Map {
private:
    int width;
    int height;
    std::vector<Tile> tiles;

    int index(Position p) const {
        if (!contains(p))
            throw std::out_of_range("polje izvan mape");

        return p.y * width + p.x;
    }

public:
    Map(const std::vector<std::string>& rows) {
        if (rows.empty() || rows[0].empty())
            throw std::invalid_argument("prazna mapa");

        height = rows.size();
        width = rows[0].size();

        for (const std::string& row : rows) {
            if (row.size() != width)
                throw std::invalid_argument(
                    "retci nisu jednake duljine"
                );

            for (char ch : row) {
                if (ch == '#')
                    tiles.push_back(Tile::Wall);
                else if (ch == '.')
                    tiles.push_back(Tile::Floor);
                else if (ch == 'D')
                    tiles.push_back(Tile::Door);
                else
                    throw std::invalid_argument(
                        "nepoznat znak"
                    );
            }
        }
    }

    bool contains(Position p) const {
        return p.x >= 0 && p.x < width&&
            p.y >= 0 && p.y < height;
    }

    Tile at(Position p) const {
        return tiles[index(p)];
    }

    void set(Position p, Tile t) {
        tiles[index(p)] = t;
    }

    bool is_walkable(Position p) const {
        if (!contains(p))
            return false;

        return at(p) != Tile::Wall;
    }

    int get_width() const {
        return width;
    }

    int get_height() const {
        return height;
    }
};

void print(const Map& map, Position player) {
    for (int y = 0; y < map.get_height(); y++) {
        for (int x = 0; x < map.get_width(); x++) {
            Position p{ x, y };

            if (p == player) {
                std::cout << "@ ";
                continue;
            }

            Tile t = map.at(p);

            if (t == Tile::Wall)
                std::cout << "# ";
            else if (t == Tile::Floor)
                std::cout << ". ";
            else
                std::cout << "D ";
        }

        std::cout << '\n';
    }
}

int main() {
    Map map({
        "####",
        "#..D",
        "####"
        });

    Position player{ 1, 1 };

    print(map, player);

    Position door{ 3, 1 };

    std::cout << std::boolalpha;
    std::cout << "Vrata dostupna: "
        << map.is_walkable(door) << '\n';

    map.set(door, Tile::Floor);

    std::cout << "Nakon promjene:\n";
    print(map, player);

    return 0;
}
