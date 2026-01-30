#ifndef SCHEDULER_TYPES_H
#define SCHEDULER_TYPES_H

#include <string>
#include <vector>

namespace construction_scheduler {

struct Task {
    std::string id;
    std::string name;
    int duration;
    std::vector<std::string> preds;

    // CPM outputs
    int ES = 0; // Early Start
    int EF = 0; // Early Finish
    int LS = 0; // Late Start
    int LF = 0; // Late Finish
    int TF = 0; // Total Float

    // Derived property: critical path indicator
    bool isCritical() const { return TF == 0; }
};

// Core data model for schedule results
struct ScheduleResult {
    int projectDuration = 0;
    std::vector<Task> tasks;            // Tasks in stable sorted order
    std::vector<std::string> topoOrder; // Topological order (stable ordering key)
    bool isValid = true;
    std::string errorMessage;
};

// Legacy alias for compatibility
using CpmResult = ScheduleResult;

struct ScheduleParameters {
    int numFloors = 3;

    // Durations
    struct FloorDurations {
        int colReinf = 2;
        int colForm = 2;
        int colCast = 1;
        int beamReinf = 2;
        int slabReinf = 2;
        int slabForm = 2;
        int slabCast = 1;
        int initCure = 3;
        int striking = 1;
    } floorDurations;
};

} // namespace construction_scheduler

#endif // SCHEDULER_TYPES_H
