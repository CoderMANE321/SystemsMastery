#include "write_ahead_log.hpp"

#include <fstream>
#include <stdexcept>

WriteAheadLog::WriteAheadLog(std::string path) : path_(std::move(path)) {}

void WriteAheadLog::append(const std::string& record) {
    std::ofstream out(path_, std::ios::app);
    if (!out) throw std::runtime_error("failed to open WAL for append");
    out << record << "\n";
    out.flush();
}

std::vector<std::string> WriteAheadLog::replay() const {
    std::ifstream in(path_);
    std::vector<std::string> records;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) records.push_back(line);
    }
    return records;
}
