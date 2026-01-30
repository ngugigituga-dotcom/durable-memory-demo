#include "visualizer.h"
#include <iostream>

using namespace construction_scheduler;

int main() {
    try {
        // Create a schedule with a cycle to test validation
        CpmEngine cpm;

        // Create a simple cycle: A -> B -> C -> A
        cpm.addTask(Task{"A", "Task A", 1, {"C"}}); // A depends on C
        cpm.addTask(Task{"B", "Task B", 1, {"A"}}); // B depends on A
        cpm.addTask(Task{"C", "Task C", 1, {"B"}}); // C depends on B (creates cycle)

        std::cout << "Testing cycle detection...\n";
        CpmResult result = cpm.compute();

        if (!result.isValid) {
            std::cout << "✓ Cycle correctly detected: " << result.errorMessage << "\n\n";
        } else {
            std::cout << "✗ ERROR: Cycle not detected!\n";
            return 1;
        }

        // Test with unknown predecessor
        CpmEngine cpm2;
        cpm2.addTask(Task{"X", "Task X", 1, {}});
        cpm2.addTask(Task{"Y", "Task Y", 1, {"UNKNOWN"}}); // Unknown predecessor

        std::cout << "Testing unknown predecessor detection...\n";
        CpmResult result2 = cpm2.compute();

        if (!result2.isValid) {
            std::cout << "✓ Unknown predecessor correctly detected: " << result2.errorMessage
                      << "\n\n";
        } else {
            std::cout << "✗ ERROR: Unknown predecessor not detected!\n";
            return 1;
        }

        // Test valid schedule
        std::cout << "Testing valid schedule...\n";
        ScheduleParameters params;
        params.numFloors = 2;

        Visualizer viz(params);
        bool success = viz.visualize(false, false, false); // No exports, no console print

        if (success) {
            std::cout << "✓ Valid schedule processed successfully\n";
        } else {
            std::cout << "✗ ERROR: Valid schedule failed!\n";
            return 1;
        }

        std::cout << "\n=== All validation tests passed! ===\n";
        return 0;

    } catch (const std::exception &ex) {
        std::cerr << "UNEXPECTED ERROR: " << ex.what() << "\n";
        return 1;
    }
}
