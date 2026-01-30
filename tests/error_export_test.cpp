#include "cpm_engine.h"
#include "gantt_exporter.h"
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace construction_scheduler;

bool testErrorExport() {
    std::cout << "=== Testing Error Export Functionality ===\n\n";
    
    // Test 1: Cycle Detection Exports Error JSON
    std::cout << "Test 1: Cycle Detection Exports Error JSON\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 1, {"C"}});
        cpm.addTask(Task{"B", "Task B", 1, {"A"}});
        cpm.addTask(Task{"C", "Task C", 1, {"B"}});
        
        CpmResult result = cpm.compute();
        
        if (!result.isValid) {
            std::cout << "  ✓ Cycle detected: " << result.errorMessage << "\n";
            
            // Export error to JSON
            const std::string errorFile = "test_cycle_error.json";
            if (GanttExporter::exportErrorJSON(result, errorFile)) {
                std::cout << "  ✓ Error JSON exported successfully\n";
                
                // Verify file exists
                if (std::filesystem::exists(errorFile)) {
                    std::cout << "  ✓ Error file created\n";
                    
                    // Read and validate JSON structure
                    std::ifstream file(errorFile);
                    std::string content((std::istreambuf_iterator<char>(file)),
                                       std::istreambuf_iterator<char>());
                    file.close();
                    
                    if (content.find("\"error\"") != std::string::npos &&
                        content.find("\"type\"") != std::string::npos &&
                        content.find("\"message\"") != std::string::npos &&
                        content.find("\"offending_tasks\"") != std::string::npos) {
                        std::cout << "  ✓ Error JSON has correct structure\n";
                    } else {
                        std::cout << "  ✗ Error JSON missing required fields\n";
                        std::filesystem::remove(errorFile);
                        return false;
                    }
                    
                    // Check error type
                    if (content.find("cycle_detected") != std::string::npos) {
                        std::cout << "  ✓ Error type correctly identified as cycle_detected\n";
                    } else {
                        std::cout << "  ✗ Error type not correctly identified\n";
                        std::filesystem::remove(errorFile);
                        return false;
                    }
                    
                    // Cleanup
                    std::filesystem::remove(errorFile);
                } else {
                    std::cout << "  ✗ Error file not created\n";
                    return false;
                }
            } else {
                std::cout << "  ✗ exportErrorJSON returned false\n";
                return false;
            }
        } else {
            std::cout << "  ✗ Cycle not detected\n";
            return false;
        }
    }
    
    // Test 2: Unknown Predecessor Exports Error JSON
    std::cout << "\nTest 2: Unknown Predecessor Exports Error JSON\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 1, {}});
        cpm.addTask(Task{"B", "Task B", 1, {"UNKNOWN"}});
        
        CpmResult result = cpm.compute();
        
        if (!result.isValid) {
            std::cout << "  ✓ Unknown predecessor detected: " << result.errorMessage << "\n";
            
            // Export error to JSON
            const std::string errorFile = "test_unknown_error.json";
            if (GanttExporter::exportErrorJSON(result, errorFile)) {
                std::cout << "  ✓ Error JSON exported successfully\n";
                
                // Read and verify
                std::ifstream file(errorFile);
                std::string content((std::istreambuf_iterator<char>(file)),
                                   std::istreambuf_iterator<char>());
                file.close();
                
                // Check error type
                if (content.find("unknown_predecessor") != std::string::npos) {
                    std::cout << "  ✓ Error type correctly identified as unknown_predecessor\n";
                } else {
                    std::cout << "  ✗ Error type not correctly identified\n";
                    std::filesystem::remove(errorFile);
                    return false;
                }
                
                // Cleanup
                std::filesystem::remove(errorFile);
            } else {
                std::cout << "  ✗ exportErrorJSON returned false\n";
                return false;
            }
        } else {
            std::cout << "  ✗ Unknown predecessor not detected\n";
            return false;
        }
    }
    
    // Test 3: Valid Schedule Should Not Export Error
    std::cout << "\nTest 3: Valid Schedule Does Not Export Error JSON\n";
    {
        CpmEngine cpm;
        cpm.addTask(Task{"A", "Task A", 1, {}});
        cpm.addTask(Task{"B", "Task B", 1, {"A"}});
        
        CpmResult result = cpm.compute();
        
        if (result.isValid) {
            std::cout << "  ✓ Schedule is valid\n";
            
            // Try to export error (should fail)
            const std::string errorFile = "test_valid_error.json";
            if (!GanttExporter::exportErrorJSON(result, errorFile)) {
                std::cout << "  ✓ exportErrorJSON correctly refused to export error for valid schedule\n";
                
                // Verify file was not created
                if (!std::filesystem::exists(errorFile)) {
                    std::cout << "  ✓ No error file created for valid schedule\n";
                } else {
                    std::cout << "  ✗ Error file created for valid schedule\n";
                    std::filesystem::remove(errorFile);
                    return false;
                }
            } else {
                std::cout << "  ✗ exportErrorJSON should not export for valid schedule\n";
                std::filesystem::remove(errorFile);
                return false;
            }
        } else {
            std::cout << "  ✗ Valid schedule marked as invalid\n";
            return false;
        }
    }
    
    std::cout << "\n=== All Error Export Tests Passed ===\n";
    return true;
}

int main() {
    return testErrorExport() ? 0 : 1;
}
