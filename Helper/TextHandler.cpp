
#include "TextHandler.h"

#include <fstream>
#include <iostream>

std::vector<std::string> TextHandler::loadFile(const std::string& _path, const char& _delimiter) {
    std::vector<std::string> lines;

    std::ifstream file("../" + _path);

    if(!file.is_open()) {
        std::cerr << "Failed to open file" << std::endl;
        return lines;
    }

    std::string line;

    while(std::getline(file, line, _delimiter)) {
        lines.push_back(line);
    }

    return lines;
}

std::vector<std::string> TextHandler::split(const std::string& _string, const std::string& _delimiter) {
    std::vector<std::string> parts;

    size_t start = 0;
    size_t pos;

    while ((pos = _string.find(_delimiter, start)) != std::string::npos) {
        parts.push_back(_string.substr(start, pos - start));
        start = pos + _delimiter.length();   // jump past the delimiter
    }

    parts.push_back(_string.substr(start));   // the final piece
    
    return parts;
}