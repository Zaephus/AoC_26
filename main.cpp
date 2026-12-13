
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>

#include "Day_4/Day4.h"
#include "Day_5/Day5.h"
#include "Day_6/Day6.h"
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

void dayThree() {
    const std::vector<std::string> lines = TextHandler::loadFile("Inputs/Day_3.txt");

    long long squareCount = 0;

    for (int row = 0; row < lines.size(); row++) {

        for (int firstIndex = 0; firstIndex < lines[row].size(); firstIndex++) {
            if (lines[row][firstIndex] == '#' && firstIndex + 1 < lines[row].size()) {
                for (int secondIndex = firstIndex + 1; secondIndex < lines[row].size(); secondIndex++) {
                    if (lines[row][secondIndex] == '#') {
                        int distance = secondIndex - firstIndex;

                        if (row + distance >= lines.size()) {
                            continue;                        
                        }                                    
                        
                        if (lines[row + distance][firstIndex] == '#' && lines[row + distance][secondIndex] == '#') {
                            squareCount++;
                        }
                    }
                }
            }
        }
    }

    std::cout << "Amount of squares: " << squareCount << std::endl;
}

void dayThreePartTwo() {
    const std::vector<std::string> lines = TextHandler::loadFile("Inputs/Day_3.txt");

    long long squareCount = 0;

    for (int row = 0; row < lines.size(); row++) {

        for (int firstIndex = 0; firstIndex < lines[row].size(); firstIndex++) {
            if (lines[row][firstIndex] == '#' && firstIndex + 1 < lines[row].size()) {            
                for (int secondIndex = firstIndex + 1; secondIndex < lines[row].size(); secondIndex++) {
                    for (int y = 0; y <= secondIndex; y++) {

                        if (row + y >= lines.size()) {
                            break;
                        }

                        if (lines[row + y][secondIndex] == '#') {
                            int xDistance = secondIndex - firstIndex;
                            
                            if (row + y + xDistance >= lines.size() || firstIndex - y < 0) {
                                break;                        
                            }                                    
                            
                            if (lines[row + xDistance][firstIndex - y] == '#' && lines[row + y + xDistance][secondIndex - y] == '#') {
                                squareCount++;
                            }
                        }
                    }
                }
            }
        }
    }

    std::cout << "Amount of squares: " << squareCount << std::endl;
}

int main(int, char**) {
    Day6::calculatePartOne();
    return 0;
}