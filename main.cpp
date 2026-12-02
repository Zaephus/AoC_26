
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>

#include "TextHandler.h"

void dayOne() {
    const std::vector<std::string> lines = TextHandler::loadFile("Inputs/Day_1.txt");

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

void dayTwo() {
    const std::string instruction = TextHandler::loadFile("Inputs/Day_2.txt")[0];

    const std::string pattern = "roygbv";
    long long distance = 0;

    for (int i = 0; i < instruction.size(); i++) {
        distance++;

        while (pattern[distance % pattern.size()] != instruction[i]) {
            distance++;
        }
    }

    std::cout << "Distance: " << distance << std::endl;
}

void dayTwoPartTwo() {
    const std::string instruction = TextHandler::loadFile("Inputs/Day_2.txt")[0];

    unsigned long long distance = 0;

    unsigned long long totalCount = instruction.size();

    unsigned long long rCount = std::count(instruction.begin(), instruction.end(), 'r');
    unsigned long long oCount = std::count(instruction.begin(), instruction.end(), 'o');
    unsigned long long yCount = std::count(instruction.begin(), instruction.end(), 'y');
    unsigned long long gCount = std::count(instruction.begin(), instruction.end(), 'g');
    unsigned long long bCount = std::count(instruction.begin(), instruction.end(), 'b');
    unsigned long long vCount = std::count(instruction.begin(), instruction.end(), 'v');

    distance +=  6 * rCount;
    totalCount -= rCount;

    distance +=  6 * vCount;
    distance -= totalCount == 0 ? 0 : 1;
    totalCount -= vCount;
    
    distance +=  6 * bCount;
    distance -= totalCount == 0 ? 0 : 1;
    totalCount -= bCount;
    
    distance +=  6 * gCount;
    distance -= totalCount == 0 ? 0 : 1;
    totalCount -= gCount;
    
    distance +=  6 * yCount;
    distance -= totalCount == 0 ? 0 : 1;
    totalCount -= yCount;

    distance +=  6 * oCount;
    distance -= totalCount == 0 ? 0 : 1;
    totalCount -= oCount;


    std::cout << "Distance: " << distance << std::endl;
}

int main(int, char**) {
    dayTwoPartTwo();
    return 0;
}