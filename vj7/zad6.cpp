
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <cctype>

struct WordCount {
    std::string word;
    int count;
};

std::string clean(const std::string& word) {
    std::string result;

    for (char ch : word) {
        unsigned char c = static_cast<unsigned char>(ch);

        if (std::isalpha(c)) {
            result += static_cast<char>(std::tolower(c));
        }
    }

    return result;
}

int main() {
    std::ifstream file("tekst.txt");

    if (!file) {
        std::cout << "Ne mogu otvoriti datoteku\n";
        return 1;
    }

    std::map<std::string, int> freq;

    std::string word;

    while (file >> word) {
        word = clean(word);

        if (!word.empty())
            ++freq[word];
    }

    std::cout << "Razlicitih rijeci: "
        << freq.size() << '\n';

    std::cout << "Alice: " << freq["alice"] << '\n';

    std::vector<WordCount> words;

    for (const auto& pair : freq) {
        words.push_back({ pair.first, pair.second });
    }

    std::sort(words.begin(), words.end(),
        [](const WordCount& a, const WordCount& b) {
            if (a.count != b.count)
            return a.count > b.count;

    return a.word < b.word;
        }
    );

    std::cout << "Pet najcescih rijeci:\n";

    for (int i = 0; i < 5 && i < words.size(); i++) {
        std::cout << words[i].word << ": "
            << words[i].count << '\n';
    }

    return 0;
}
