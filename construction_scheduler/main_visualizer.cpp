#include "visualizer.h"
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

using namespace construction_scheduler;

// Simple JSON parser for config.json
// Returns true if config was loaded successfully
bool loadConfig(const std::string &filename, int &numFloors,
                std::map<std::string, int> &durationOverrides) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    // Simple JSON parsing (expecting specific format)
    // Extract numFloors
    size_t floorsPos = content.find("\"numFloors\"");
    if (floorsPos != std::string::npos) {
        size_t colonPos = content.find(":", floorsPos);
        if (colonPos != std::string::npos) {
            size_t numStart = content.find_first_of("0123456789", colonPos);
            if (numStart != std::string::npos) {
                size_t numEnd = content.find_first_not_of("0123456789", numStart);
                std::string numStr = content.substr(numStart, numEnd - numStart);
                numFloors = std::stoi(numStr);
            }
        }
    }

    // Extract durationOverrides
    size_t overridesPos = content.find("\"durationOverrides\"");
    if (overridesPos != std::string::npos) {
        size_t braceStart = content.find("{", overridesPos);
        size_t braceEnd = content.find("}", braceStart);

        if (braceStart != std::string::npos && braceEnd != std::string::npos) {
            std::string overridesBlock = content.substr(braceStart + 1, braceEnd - braceStart - 1);

            // Parse key-value pairs: "taskId": duration
            size_t pos = 0;
            while (pos < overridesBlock.size()) {
                size_t quoteStart = overridesBlock.find("\"", pos);
                if (quoteStart == std::string::npos)
                    break;

                size_t quoteEnd = overridesBlock.find("\"", quoteStart + 1);
                if (quoteEnd == std::string::npos)
                    break;

                std::string taskId =
                    overridesBlock.substr(quoteStart + 1, quoteEnd - quoteStart - 1);

                size_t colonPos = overridesBlock.find(":", quoteEnd);
                if (colonPos == std::string::npos)
                    break;

                size_t numStart = overridesBlock.find_first_of("0123456789", colonPos);
                if (numStart == std::string::npos)
                    break;

                size_t numEnd = overridesBlock.find_first_not_of("0123456789", numStart);
                std::string durationStr = overridesBlock.substr(numStart, numEnd - numStart);
                int duration = std::stoi(durationStr);

                durationOverrides[taskId] = duration;

                pos = numEnd;
            }
        }
    }

    return true;
}

int main(int argc, char *argv[]) {
    try {
        // Default parameters
        ScheduleParameters params;
        params.numFloors = 2; // Default fallback
        std::map<std::string, int> durationOverrides;

        // Try to load config.json first
        bool configLoaded = loadConfig("config.json", params.numFloors, durationOverrides);

        if (configLoaded) {
            std::cout << "Loaded config.json\n";
        }

        // Command line overrides config file
        if (argc > 1) {
            try {
                int floors = std::stoi(argv[1]);
                if (floors > 0 && floors <= 100) {
                    params.numFloors = floors;
                } else {
                    std::cerr << "Warning: Invalid floor count. Using config/default.\n";
                }
            } catch (...) {
                std::cerr << "Warning: Invalid argument. Using config/default.\n";
            }
        }

        // Create visualizer and run
        Visualizer viz(params);
        viz.setDurationOverrides(durationOverrides);
        bool success = viz.visualize(true, true, true);

        return success ? 0 : 1;

    } catch (const std::exception &ex) {
        std::cerr << "FATAL ERROR: " << ex.what() << "\n";
        return 1;
    }
}
