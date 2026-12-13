#include "Day5.h"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "TextHandler.h"
#include <set>

enum ButtonType {
    APP,
    MULT,
    DIV,
    REPL,
    OCTAL,
    BKSP
};

class Button {
    ButtonType type;
    int instructionValue = 0;
    char oldValue, newValue;

    public:
        Button(std::string _buttonText) {
            std::string instruction = _buttonText.substr(1);
            instruction.pop_back();

            if (instruction == "oct") { type = ButtonType::OCTAL; return; }
            if (instruction == "bksp") { type = ButtonType::BKSP; return; }

            if (instruction[0] == '*') {
                type = ButtonType::MULT;
                instructionValue = std::stoi(instruction.substr(1));
                return;
            }

            if (instruction[0] == '/') {
                type = ButtonType::DIV;
                instructionValue = std::stoi(instruction.substr(1));
                return;
            }

            if (instruction.contains("->")) {
                type = ButtonType::REPL;
                oldValue = instruction[0];
                newValue = *(instruction.end()-1);
                return;
            }

            type = ButtonType::APP;
            instructionValue = std::stoi(instruction);
        }

        int press(int _currentValue) {
            int newValue = 0;
            switch (type) {
                case APP: newValue = append(_currentValue); break;
                case MULT: newValue = multiply(_currentValue); break;
                case DIV: newValue = divide(_currentValue); break;
                case REPL: newValue = replace(_currentValue); break;
                case OCTAL: newValue = octal(_currentValue); break;
                case BKSP: newValue = backspace(_currentValue); break;
            }

            return newValue <= 9999 ? newValue : _currentValue;
        }

        ButtonType getType() {
            return type;
        }

    private:
        int append(int _currentValue) {
            if (_currentValue == 0) { return instructionValue; }
            return _currentValue * 10 + instructionValue;
        }
        
        int multiply(int _currentValue) {
            return _currentValue * instructionValue;
        }
        
        int divide(int _currentValue) {
            return _currentValue / instructionValue;
        }
        
        int replace(int _currentValue) {
            std::string currentString = std::to_string(_currentValue);
            
            for (int i = 0; i < currentString.size(); i++) {
                if (currentString[i] == oldValue) {
                    currentString[i] = newValue;
                }
            }
            
            return std::stoi(currentString);
        }
        
        int octal(int _currentValue) {
            int quotient = _currentValue;
            int newValue = 0;
            
            int currentPower = 0;
            
            while(quotient > 0) {
                int digit = quotient % 8;
                quotient /= 8;
                
                newValue += digit * std::pow(10, currentPower);
                currentPower++;
            }
            
            return newValue;
        }
        
        int backspace(int _currentValue) {
            return _currentValue / 10;
        }
};

void Day5::calculatePartOne() {
    std::vector<std::string> buttonTexts = TextHandler::loadFile("Day_5/Day_5.txt", ' ');
    std::vector<Button> buttons;

    for (std::string text : buttonTexts) {
        buttons.emplace_back(text);
    }

    std::set<int> possibleNumbers = { 0 };

    for (Button firstOp : buttons) {
        int firstOpValue = firstOp.press(0);

        possibleNumbers.insert(firstOpValue);

        for (Button secondOp : buttons) {
            int secondOpValue = secondOp.press(firstOpValue);

            possibleNumbers.insert(secondOpValue);

            for (Button thirdOp : buttons) {
                int thirdOpValue = thirdOp.press(secondOpValue);

                possibleNumbers.insert(thirdOpValue);
            }
        }
    }

    int total = 0;

    for (int number : possibleNumbers) { total += number; }

    std::cout << "Total is: " << total << std::endl;
}

void calculateNextPossibleButtonPress(int _currentValue, std::set<int>& _possibleNumbers, const std::vector<Button>& _buttons) {
    for (Button op : _buttons) {
        int result = op.press(_currentValue);

        if (!_possibleNumbers.contains(result)) {
            _possibleNumbers.insert(result);
            calculateNextPossibleButtonPress(result, _possibleNumbers, _buttons);
        }
    }
}

void Day5::calculatePartTwo() {
    std::vector<std::string> buttonTexts = TextHandler::loadFile("Day_5/Day_5.txt", ' ');
    std::vector<Button> buttons;

    for (std::string text : buttonTexts) {
        buttons.emplace_back(text);
    }

    std::set<int> possibleNumbers = { 0 };

    calculateNextPossibleButtonPress(0, possibleNumbers, buttons);

    int total = 0;

    for (int number : possibleNumbers) { total += number; }

    std::cout << "Total is: " << total << std::endl;
}