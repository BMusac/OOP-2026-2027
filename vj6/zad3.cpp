
#include <iostream>
#include <cstdio>
#include <string>
#include <vector>
#include <stdexcept>

class LogFile {
private:
    std::FILE* file;

public:
    LogFile(const std::string& name) {
        file = std::fopen(name.c_str(), "a");

        if (file == nullptr)
            throw std::runtime_error("Ne mogu otvoriti datoteku");
    }

    ~LogFile() {
        if (file != nullptr)
            std::fclose(file);
    }

    LogFile(const LogFile&) = delete;
    LogFile& operator=(const LogFile&) = delete;

    void write(const std::string& line) {
        std::fputs(line.c_str(), file);
        std::fputs("\n", file);
    }
};

int log_songs(const std::vector<std::string>& titles) {
    LogFile log("played.log");

    int count = 0;

    for (const std::string& title : titles) {
        if (title == "STOP")
            return count;

        log.write(title);
        count++;
    }

    return count;
}

int main() {
    std::vector<std::string> songs = {
        "Song 1",
        "Song 2",
        "Song 3",
        "STOP",
        "Song 4"
    };

    std::cout << "Zapisano: " << log_songs(songs) << '\n';

    return 0;
}
