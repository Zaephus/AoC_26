#include "Day4.h"

#include <chrono>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "TextHandler.h"

std::vector<char> colors = { 'r', 'o', 'y', 'g', 'b', 'v'};

int getMinimumInstructionLength(std::string _barcode) {
    std::map<int, char> knownInstructions;
    std::set<char> uniqueInstructions;
    
    for (int i = 0; i < _barcode.size(); i++) {
        if (_barcode[i] != '?') {
            knownInstructions[i] = _barcode[i];
            uniqueInstructions.insert(_barcode[i]);
        }
    }

    if (uniqueInstructions.size() == 0 || uniqueInstructions.size() == 1) { return 1; }

    for (int patternLength = 2; patternLength < _barcode.size(); patternLength++) {
        bool wrongLength = false;

        for (int i = 0; i < patternLength; i++) {
            char instruction = _barcode[i];

            for (int j = 1; j <= _barcode.size() / patternLength; j++) {
                int index = i + j * patternLength;

                if (index >= _barcode.size()) { break; } 

                if (instruction == '?' && knownInstructions.contains(index)) {
                    instruction = knownInstructions[index];
                }

                if (knownInstructions.contains(index) && knownInstructions[index] != instruction) {
                    wrongLength = true;
                    break;
                }
            }

            if (wrongLength) { break; }
        }

        if (!wrongLength) { return patternLength; }
    }

    return _barcode.size();
}

void calculateDayFour() {
    const std::vector<std::string> lines = TextHandler::loadFile("Day_4/Day_4.txt");

    int count = 0;

    for (int i = 0; i < lines.size(); i++) {
        int length = getMinimumInstructionLength(lines[i]);
        // std::cout << "Length: " << length << std::endl;

        count += length;
    }

    std::cout << count << std::endl;
}

void calculateDayFourPartTwo() {
    const std::vector<std::string> lines = TextHandler::loadFile("Day_4/Day_4.txt");

    std::string barcode;
    
    for (std::string line : lines) {
        barcode += line;
    }

    std::cout << "Instruction size: " << getMinimumInstructionLength(barcode) << std::endl;
}