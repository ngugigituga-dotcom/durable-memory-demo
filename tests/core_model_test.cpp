#include "visualizer.h"
#include <iostream>
#include <sstream>

using namespace construction_scheduler;

// Test determinism and stable ordering
bool testDeterminism() {
    std::cout << "=== Testing Determinism and Stable Ordering ===\n\n";

    // Create two identical schedules
    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder1(params);
    CpmEngine cpm1 = builder1.buildSchedule();
    ScheduleResult result1 = cpm1.compute();

    ScheduleBuilder builder2(params);
    CpmEngine cpm2 = builder2.buildSchedule();
    ScheduleResult result2 = cpm2.compute();

    // Verify both are valid
    if (!result1.isValid || !result2.isValid) {
        std::cout << "✗ One or both schedules are invalid\n";
        return false;
    }

    // Verify identical project durations
    if (result1.projectDuration != result2.projectDuration) {
        std::cout << "✗ Project durations differ: " << result1.projectDuration << " vs "
                  << result2.projectDuration << "\n";
        return false;
    }
    std::cout << "✓ Project duration consistent: " << result1.projectDuration << " time units\n";

    // Verify same number of tasks
    if (result1.tasks.size() != result2.tasks.size()) {
        std::cout << "✗ Task counts differ\n";
        return false;
    }
    std::cout << "✓ Task count consistent: " << result1.tasks.size() << " tasks\n";

    // Verify identical task ordering and values
    for (size_t i = 0; i < result1.tasks.size(); ++i) {
        const auto &t1 = result1.tasks[i];
        const auto &t2 = result2.tasks[i];

        if (t1.id != t2.id) {
            std::cout << "✗ Task order differs at position " << i << ": " << t1.id << " vs "
                      << t2.id << "\n";
            return false;
        }

        if (t1.ES != t2.ES || t1.EF != t2.EF || t1.LS != t2.LS || t1.LF != t2.LF ||
            t1.TF != t2.TF) {
            std::cout << "✗ Task values differ for " << t1.id << "\n";
            return false;
        }

        if (t1.isCritical() != t2.isCritical()) {
            std::cout << "✗ Critical status differs for " << t1.id << "\n";
            return false;
        }
    }
    std::cout << "✓ All task IDs, order, and values are identical across runs\n";

    // Verify topoOrder matches task order
    if (result1.topoOrder.size() != result1.tasks.size()) {
        std::cout << "✗ topoOrder size doesn't match tasks size\n";
        return false;
    }

    for (size_t i = 0; i < result1.tasks.size(); ++i) {
        if (result1.tasks[i].id != result1.topoOrder[i]) {
            std::cout << "✗ Task order doesn't match topoOrder at position " << i << "\n";
            return false;
        }
    }
    std::cout << "✓ Task order matches topoOrder (stable ordering key)\n";

    return true;
}

// Test the new API features
bool testNewAPI() {
    std::cout << "\n=== Testing New Core Data Model API ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    ScheduleResult result = cpm.compute();

    if (!result.isValid) {
        std::cout << "✗ Schedule is invalid\n";
        return false;
    }

    // Test 1: ScheduleResult has required fields
    std::cout << "Testing ScheduleResult structure:\n";
    std::cout << "  - projectDuration: " << result.projectDuration << " ✓\n";
    std::cout << "  - tasks.size(): " << result.tasks.size() << " ✓\n";
    std::cout << "  - topoOrder.size(): " << result.topoOrder.size() << " ✓\n";
    std::cout << "  - isValid: " << (result.isValid ? "true" : "false") << " ✓\n";

    // Test 2: Task has all required fields
    if (result.tasks.empty()) {
        std::cout << "✗ No tasks in result\n";
        return false;
    }

    std::cout << "\nTesting Task structure (first task):\n";
    const auto &task = result.tasks[0];
    std::cout << "  - id: \"" << task.id << "\" ✓\n";
    std::cout << "  - name: \"" << task.name << "\" ✓\n";
    std::cout << "  - duration: " << task.duration << " ✓\n";
    std::cout << "  - preds.size(): " << task.preds.size() << " ✓\n";
    std::cout << "  - ES: " << task.ES << " ✓\n";
    std::cout << "  - EF: " << task.EF << " ✓\n";
    std::cout << "  - LS: " << task.LS << " ✓\n";
    std::cout << "  - LF: " << task.LF << " ✓\n";
    std::cout << "  - TF: " << task.TF << " ✓\n";
    std::cout << "  - isCritical(): " << (task.isCritical() ? "true" : "false") << " ✓\n";

    // Test 3: isCritical() is correctly derived from TF == 0
    std::cout << "\nTesting isCritical() derivation:\n";
    int criticalCount = 0;
    int nonCriticalCount = 0;

    for (const auto &t : result.tasks) {
        if (t.isCritical()) {
            if (t.TF != 0) {
                std::cout << "✗ Task " << t.id << " is critical but TF = " << t.TF << "\n";
                return false;
            }
            criticalCount++;
        } else {
            if (t.TF == 0) {
                std::cout << "✗ Task " << t.id << " is not critical but TF = 0\n";
                return false;
            }
            nonCriticalCount++;
        }
    }

    std::cout << "  - Critical tasks (TF=0): " << criticalCount << " ✓\n";
    std::cout << "  - Non-critical tasks (TF>0): " << nonCriticalCount << " ✓\n";
    std::cout << "  - All isCritical() values correctly derived from TF ✓\n";

    // Test 4: Tasks are in sorted (topological) order
    std::cout << "\nTesting task ordering:\n";
    for (const auto &t : result.tasks) {
        // Verify all predecessors appear before this task
        for (const auto &predId : t.preds) {
            bool found = false;
            for (const auto &checkTask : result.tasks) {
                if (checkTask.id == predId) {
                    found = true;
                    break;
                }
                if (checkTask.id == t.id) {
                    // Reached current task without finding predecessor
                    std::cout << "✗ Task " << t.id << " appears before its predecessor " << predId
                              << "\n";
                    return false;
                }
            }
            if (!found) {
                std::cout << "✗ Predecessor " << predId << " not found for task " << t.id << "\n";
                return false;
            }
        }
    }
    std::cout << "  - All tasks appear after their predecessors ✓\n";

    return true;
}

int main() {
    try {
        bool determinismOK = testDeterminism();
        bool apiOK = testNewAPI();

        if (determinismOK && apiOK) {
            std::cout << "\n=== ✓ ALL CORE DATA MODEL TESTS PASSED ===\n";
            return 0;
        } else {
            std::cout << "\n=== ✗ SOME TESTS FAILED ===\n";
            return 1;
        }

    } catch (const std::exception &ex) {
        std::cerr << "UNEXPECTED ERROR: " << ex.what() << "\n";
        return 1;
    }
}
