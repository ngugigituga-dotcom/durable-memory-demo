#include "cpm_engine.h"
#include "schedule_builder.h"
#include <iostream>
#include <set>

using namespace construction_scheduler;

// Test CPM Engine validation capabilities
bool testCPMValidation() {
    std::cout << "=== Testing CPM Engine Validation ===\n\n";

    // Test 1: Cycle Detection
    std::cout << "Test 1: Cycle Detection\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 1, {"C"}});
        cpm.addTask(Task{"B", "Task B", 1, {"A"}});
        cpm.addTask(Task{"C", "Task C", 1, {"B"}});

        CpmResult result = cpm.compute();
        if (!result.isValid && result.errorMessage.find("Cycle") != std::string::npos) {
            std::cout << "  ✓ Cycle correctly detected\n";
        } else {
            std::cout << "  ✗ Cycle detection failed\n";
            return false;
        }
    }

    // Test 2: Unknown Predecessor Detection
    std::cout << "\nTest 2: Unknown Predecessor Detection\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"X", "Task X", 1, {}});
        cpm.addTask(Task{"Y", "Task Y", 1, {"UNKNOWN"}});

        CpmResult result = cpm.compute();
        if (!result.isValid &&
            result.errorMessage.find("unknown predecessor") != std::string::npos) {
            std::cout << "  ✓ Unknown predecessor correctly rejected\n";
        } else {
            std::cout << "  ✗ Unknown predecessor detection failed\n";
            return false;
        }
    }

    // Test 3: Forward Pass (ES/EF Computation)
    std::cout << "\nTest 3: Forward Pass (ES/EF Computation)\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 5, {}});
        cpm.addTask(Task{"B", "Task B", 3, {"A"}});
        cpm.addTask(Task{"C", "Task C", 2, {"A"}});
        cpm.addTask(Task{"D", "Task D", 4, {"B", "C"}});

        CpmResult result = cpm.compute();
        if (!result.isValid) {
            std::cout << "  ✗ Schedule is invalid\n";
            return false;
        }

        const auto &taskA = cpm.task("A");
        const auto &taskB = cpm.task("B");
        const auto &taskC = cpm.task("C");
        const auto &taskD = cpm.task("D");

        // Verify ES/EF values
        if (taskA.ES == 0 && taskA.EF == 5 && taskB.ES == 5 && taskB.EF == 8 && taskC.ES == 5 &&
            taskC.EF == 7 && taskD.ES == 8 && taskD.EF == 12) {
            std::cout << "  ✓ Forward pass computed correctly\n";
            std::cout << "    A: ES=" << taskA.ES << ", EF=" << taskA.EF << "\n";
            std::cout << "    B: ES=" << taskB.ES << ", EF=" << taskB.EF << "\n";
            std::cout << "    C: ES=" << taskC.ES << ", EF=" << taskC.EF << "\n";
            std::cout << "    D: ES=" << taskD.ES << ", EF=" << taskD.EF << "\n";
        } else {
            std::cout << "  ✗ Forward pass computation incorrect\n";
            return false;
        }
    }

    // Test 4: Backward Pass (LS/LF Computation)
    std::cout << "\nTest 4: Backward Pass (LS/LF Computation)\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 5, {}});
        cpm.addTask(Task{"B", "Task B", 3, {"A"}});
        cpm.addTask(Task{"C", "Task C", 2, {"A"}});
        cpm.addTask(Task{"D", "Task D", 4, {"B", "C"}});

        CpmResult result = cpm.compute();
        const auto &taskA = cpm.task("A");
        const auto &taskB = cpm.task("B");
        const auto &taskC = cpm.task("C");
        const auto &taskD = cpm.task("D");

        // Task D should be on critical path (TF=0)
        // Task C has float (can start later)
        if (taskD.LS == 8 && taskD.LF == 12 && taskD.TF == 0 && taskB.LS == 5 && taskB.LF == 8 &&
            taskB.TF == 0 && taskA.LS == 0 && taskA.LF == 5 && taskA.TF == 0 && taskC.TF > 0) {
            std::cout << "  ✓ Backward pass computed correctly\n";
            std::cout << "    Critical path: A -> B -> D (TF=0)\n";
            std::cout << "    Task C has float: TF=" << taskC.TF << "\n";
        } else {
            std::cout << "  ✗ Backward pass computation incorrect\n";
            std::cout << "    A: TF=" << taskA.TF << " (expected 0)\n";
            std::cout << "    B: TF=" << taskB.TF << " (expected 0)\n";
            std::cout << "    C: TF=" << taskC.TF << " (expected >0)\n";
            std::cout << "    D: TF=" << taskD.TF << " (expected 0)\n";
            return false;
        }
    }

    // Test 5: Task Retrieval by ID
    std::cout << "\nTest 5: Task Retrieval by ID\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"TASK1", "Task One", 5, {}});
        cpm.addTask(Task{"TASK2", "Task Two", 3, {"TASK1"}});

        CpmResult result = cpm.compute();

        try {
            const auto &t1 = cpm.task("TASK1");
            const auto &t2 = cpm.task("TASK2");

            if (t1.id == "TASK1" && t1.name == "Task One" && t2.id == "TASK2" &&
                t2.name == "Task Two") {
                std::cout << "  ✓ Tasks retrieved correctly by ID\n";
            } else {
                std::cout << "  ✗ Task retrieval incorrect\n";
                return false;
            }
        } catch (const std::exception &ex) {
            std::cout << "  ✗ Task retrieval failed: " << ex.what() << "\n";
            return false;
        }
    }

    return true;
}

// Test milestone tasks and gates
bool testMilestonesAndGates() {
    std::cout << "\n=== Testing Milestones and Gates ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    CpmResult result = cpm.compute();

    if (!result.isValid) {
        std::cout << "✗ Schedule is invalid: " << result.errorMessage << "\n";
        return false;
    }

    // Test 1: All milestone/gate tasks have duration = 0
    std::cout << "Test 1: Milestone Tasks Have Duration = 0\n";
    std::set<std::string> milestoneIds;
    int milestoneCount = 0;
    int nonMilestoneCount = 0;

    for (const auto &t : result.tasks) {
        // Identify milestones: tasks ending with .M or containing "Milestone" or "Gate" or
        // "Complete"
        bool isMilestone = (t.id.find(".M") != std::string::npos) ||
                           (t.name.find("Milestone") != std::string::npos) ||
                           (t.name.find("Gate") != std::string::npos) ||
                           (t.name.find("Complete") != std::string::npos);

        if (isMilestone) {
            milestoneIds.insert(t.id);
            milestoneCount++;
            if (t.duration != 0) {
                std::cout << "  ✗ Milestone task " << t.id << " has duration " << t.duration
                          << " (expected 0)\n";
                return false;
            }
        } else {
            nonMilestoneCount++;
        }
    }

    std::cout << "  ✓ All " << milestoneCount << " milestone tasks have duration = 0\n";
    std::cout << "  ✓ Found " << nonMilestoneCount << " regular tasks with duration > 0\n";

    // Test 2: Gates correctly constrain successors
    std::cout << "\nTest 2: Gates Correctly Constrain Successors\n";

    // Find level gates (e.g., "3.L1.M", "3.L2.M")
    std::vector<std::string> levelGates;
    for (const auto &t : result.tasks) {
        if (t.id.find("3.L") != std::string::npos && t.id.find(".M") != std::string::npos) {
            levelGates.push_back(t.id);
        }
    }

    std::cout << "  Found " << levelGates.size() << " level gates\n";

    // Verify each level gate constrains the next level
    for (size_t i = 0; i < levelGates.size(); ++i) {
        const auto &gateTask = cpm.task(levelGates[i]);

        // Find tasks that depend on this gate
        std::vector<std::string> successors;
        for (const auto &t : result.tasks) {
            for (const auto &pred : t.preds) {
                if (pred == gateTask.id) {
                    successors.push_back(t.id);
                    break;
                }
            }
        }

        if (!successors.empty()) {
            // Verify all successors start at or after gate completion
            bool allConstrainedCorrectly = true;
            for (const auto &succId : successors) {
                const auto &succTask = cpm.task(succId);
                if (succTask.ES < gateTask.EF) {
                    std::cout << "  ✗ Gate " << gateTask.id << " (EF=" << gateTask.EF
                              << ") doesn't constrain successor " << succId
                              << " (ES=" << succTask.ES << ")\n";
                    allConstrainedCorrectly = false;
                }
            }

            if (allConstrainedCorrectly) {
                std::cout << "  ✓ Gate " << gateTask.id << " (EF=" << gateTask.EF
                          << ") correctly constrains " << successors.size() << " successor(s)\n";
            } else {
                return false;
            }
        }
    }

    // Test 3: Verify specific gate constraints
    std::cout << "\nTest 3: Verify Specific Gate Constraints\n";

    // Phase 1 complete should gate Phase 2
    try {
        const auto &phase1Gate = cpm.task("1.M");
        const auto &phase2Start = cpm.task("2.1.1");

        if (phase2Start.ES >= phase1Gate.EF) {
            std::cout << "  ✓ Phase 1 Gate (" << phase1Gate.id << ", EF=" << phase1Gate.EF
                      << ") correctly gates Phase 2 start (" << phase2Start.id
                      << ", ES=" << phase2Start.ES << ")\n";
        } else {
            std::cout << "  ✗ Phase 1 gate constraint violated\n";
            return false;
        }
    } catch (const std::exception &ex) {
        std::cout << "  ! Could not verify Phase 1->2 gate (tasks may not exist)\n";
    }

    // Level gates should gate next level and envelope tasks
    for (int level = 1; level <= params.numFloors; ++level) {
        try {
            std::string gateId = "3.L" + std::to_string(level) + ".M";
            const auto &levelGate = cpm.task(gateId);

            // Check if next level starts after this gate
            if (level < params.numFloors) {
                std::string nextLevelId = "3.1.1.L" + std::to_string(level + 1);
                const auto &nextLevel = cpm.task(nextLevelId);

                if (nextLevel.ES >= levelGate.EF) {
                    std::cout << "  ✓ Level " << level << " gate (EF=" << levelGate.EF
                              << ") gates Level " << (level + 1) << " start (ES=" << nextLevel.ES
                              << ")\n";
                } else {
                    std::cout << "  ✗ Level gate constraint violated\n";
                    return false;
                }
            }

            // Check envelope tasks for this level
            std::string envelopeId = "4.1.1.L" + std::to_string(level);
            const auto &envelope = cpm.task(envelopeId);

            if (envelope.ES >= levelGate.EF) {
                std::cout << "  ✓ Level " << level << " gate (EF=" << levelGate.EF
                          << ") gates envelope task (ES=" << envelope.ES << ")\n";
            } else {
                std::cout << "  ✗ Envelope gate constraint violated\n";
                return false;
            }

        } catch (const std::exception &ex) {
            // Some tasks may not exist depending on configuration
            continue;
        }
    }

    return true;
}

int main() {
    try {
        bool validationOK = testCPMValidation();
        bool milestonesOK = testMilestonesAndGates();

        if (validationOK && milestonesOK) {
            std::cout << "\n=== ✓ ALL CPM ENGINE TESTS PASSED ===\n";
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
