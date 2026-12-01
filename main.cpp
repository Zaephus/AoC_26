
#include <algorithm>
#include <iostream>
// #include <map>
#include <unordered_map>
#include <string>
#include <vector>

#include "TextHandler.h"

void dayOne() {
    const std::vector<std::string> lines = TextHandler::loadFile("Inputs/Day_1.txt");

    // std::map<std::string, int> map;
    std::vector<std::pair<std::string, int>> linesWithCount;

    std::unordered_map<std::string, int> map;
    
    for (std::string line : lines) {
        if (map.contains(line)) {
            continue;
        }

        int count = std::count(lines.begin(), lines.end(), line);
        
        if (map.size() >= 3) {
            for (std::pair<std::string, int> pair : map) {
                if (count > pair.second) {
                    continue;
                }

                map.erase(pair.first);
                map.insert({ line, count });
                break;
            }
        }
        else {
            map.insert({ line, count });
        }
    }
    
    long long product = 1;

    for (std::pair<std::string, int> pair : map) {
        product *= std::stoll(pair.first);
    }

    std::cout << "Result day one, puzzle one: " << product << std::endl;
}

int main(int, char**) {
    dayOne();
    return 0;
}