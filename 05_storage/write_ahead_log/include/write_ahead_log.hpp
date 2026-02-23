#pragma once

#include <string>
#include <vector>

class WriteAheadLog {
public:
    explicit WriteAheadLog(std::string path);

    void append(const std::string& record);
    std::vector<std::string> replay() const;

private:
    std::string path_;
};
