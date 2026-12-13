
#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <algorithm>
#include <numeric>

int main() {
    std::ifstream file("bodovi.txt");

    if (!file) {
        std::cout << "Ne mogu otvoriti datoteku\n";
        return 1;
    }

    std::vector<int> scores(
        std::istream_iterator<int>(file),
        std::istream_iterator<int>()
    );

    bool valid = std::all_of(
        scores.begin(),
        scores.end(),
        [](int x) {
            return x >= 0 && x <= 100;
        }
    );

    if (!valid) {
        std::cout << "Neispravni bodovi\n";
        return 0;
    }

    if (scores.empty()) {
        std::cout << "Nema bodova\n";
        return 0;
    }

    double sum = std::accumulate(
        scores.begin(),
        scores.end(),
        0.0
    );

    double average = sum / scores.size();

    int passed = std::count_if(
        scores.begin(),
        scores.end(),
        [](int x) {
            return x >= 50;
        }
    );

    int best = *std::max_element(
        scores.begin(),
        scores.end()
    );

    std::cout << "Prosjek: " << average << '\n';
    std::cout << "Prolaznih: " << passed << '\n';
    std::cout << "Najbolji rezultat: " << best << '\n';

    std::ofstream out("prolaz.txt");

    std::copy_if(
        scores.begin(),
        scores.end(),
        std::ostream_iterator<int>(out, "\n"),
        [](int x) {
            return x >= 50;
        }
    );

    return 0;
}
