#include "Day6.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <vector>

#include "TextHandler.h"

struct Light {
    int id;
    std::set<int> connectedLights;

    explicit Light(int _id) { id = _id; }

    void connect(Light* _light) {
        connectedLights.insert(_light->id);
        _light->connectedLights.insert(id);
    }

    bool isConnectedTo(Light _light) {
        return connectedLights.contains(_light.id);
    }
    
    bool isConnectedTo(int _lightId) {
        return connectedLights.contains(_lightId);
    }

    bool isCorner() {
        return connectedLights.size() == 2;
    }

    bool isEdge() {
        return connectedLights.size() == 3;
    }
};

Light getOtherLightWithConnections(Light _light, std::set<int> _connections, std::vector<Light> _lights) {
    std::vector<Light> lightsWithSameConnections;

    return *std::find_if(_lights.begin(), _lights.end(), [&](Light l) {
        if (l.id == _light.id) { return false; }

        for (int id : _connections) {
            if (!l.connectedLights.contains(id)) { return false;}
        }
        
        return true;
    });
}

Light getLightInCenter(std::vector<Light> _lights) {
    std::vector<Light> cornerLights;

    for (Light light : _lights) {
        if (light.isCorner()) {
            cornerLights.push_back(light);
            continue;
        }
    }

    Light fromFirstCorner = cornerLights[0];
    std::set<int> firstCornerConnections = fromFirstCorner.connectedLights;

    Light fromSecondCorner = cornerLights[1];
    std::set<int> secondCornerConnections = fromSecondCorner.connectedLights;

    while (fromFirstCorner.id != fromSecondCorner.id) {
        Light nextFirstCorner = getOtherLightWithConnections(fromFirstCorner, firstCornerConnections, _lights);
        fromFirstCorner = nextFirstCorner;
        
        std::set<int> newFirstCornerConnections = nextFirstCorner.connectedLights;
        for (int id : firstCornerConnections) { newFirstCornerConnections.erase(id); }
        firstCornerConnections = newFirstCornerConnections;

        Light nextSecondCorner = getOtherLightWithConnections(fromSecondCorner, secondCornerConnections, _lights);
        fromSecondCorner = nextSecondCorner;
        
        std::set<int> newSecondCornerConnections = nextSecondCorner.connectedLights;
        for (int id : secondCornerConnections) { newSecondCornerConnections.erase(id); }
        secondCornerConnections = newSecondCornerConnections;
    }

    return fromFirstCorner;
}

std::vector<Light> createLightsFromInput(std::vector<std::string> _lines) {
    std::map<int, Light*> lightMap;

    for (std::string line : _lines) {
        std::vector<std::string> separatedByConnection = TextHandler::split(line, "-");
        int id = std::stoi(separatedByConnection[0]);

        if (!lightMap.contains(id)) {
            lightMap[id] = new Light(id);
        }

        std::vector<std::string> connections = TextHandler::split(separatedByConnection[1], ",");

        for (std::string connection : connections) {
            int connectionId = std::stoi(connection);

            if (!lightMap.contains(connectionId)) {
                lightMap[connectionId] = new Light(connectionId);
            }

            lightMap[id]->connect(lightMap[connectionId]);
        }
    }

    std::vector<Light> lights;

    for (std::pair<int, Light*> lightInMap : lightMap) {
        lights.push_back(*lightInMap.second);
    }

    return lights;
}

void Day6::calculatePartOne() {
    std::vector<std::string> lines = TextHandler::loadFile("Day_6/Day_6.txt");
    std::vector<Light> lights = createLightsFromInput(lines);
    
    Light centerLight = getLightInCenter(lights);

    std::cout << "Light in the center: " << centerLight.id << std::endl;
}

void Day6::calculatePartTwo() {
}