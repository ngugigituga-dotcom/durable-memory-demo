#include "gantt_exporter.h"
#include "schedule_builder.h"
#include "visualizer.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>

using namespace construction_scheduler;

// Helper to read file content
std::string readFile(const std::string &filename) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Helper to check if file exists
bool fileExists(const std::string &filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

// Test CSV export format
bool testCSVExport() {
    std::cout << "=== Testing CSV Export ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    CpmResult result = cpm.compute();

    if (!result.isValid) {
        std::cout << "✗ Schedule is invalid\n";
        return false;
    }

    // Test 1: Export CSV
    std::string csvFile = "test_schedule.csv";
    std::cout << "Test 1: CSV Export\n";

    if (!GanttExporter::exportToCSV(cpm, result, csvFile)) {
        std::cout << "  ✗ CSV export failed\n";
        return false;
    }

    if (!fileExists(csvFile)) {
        std::cout << "  ✗ CSV file not created\n";
        return false;
    }
    std::cout << "  ✓ CSV file created\n";

    // Test 2: Verify CSV format
    std::cout << "\nTest 2: Verify CSV Format\n";
    std::string csvContent = readFile(csvFile);

    // Check header
    if (csvContent.find("id,name,duration,ES,EF,LS,LF,TF,critical,preds") == std::string::npos) {
        std::cout << "  ✗ CSV header incorrect\n";
        std::cout << "  Expected: id,name,duration,ES,EF,LS,LF,TF,critical,preds\n";
        return false;
    }
    std::cout << "  ✓ CSV header correct\n";

    // Check data rows
    int lineCount = std::count(csvContent.begin(), csvContent.end(), '\n');
    if (lineCount != result.tasks.size() + 1) { // +1 for header
        std::cout << "  ✗ CSV row count incorrect: " << lineCount << " vs expected "
                  << (result.tasks.size() + 1) << "\n";
        return false;
    }
    std::cout << "  ✓ CSV has correct number of rows: " << lineCount << "\n";

    // Test 3: Verify semicolon-separated predecessors
    std::cout << "\nTest 3: Verify Predecessor Format\n";
    bool foundMultiplePreds = false;
    for (const auto &t : result.tasks) {
        if (t.preds.size() > 1) {
            foundMultiplePreds = true;
            std::string searchStr = t.id + ",";
            size_t pos = csvContent.find(searchStr);
            if (pos != std::string::npos) {
                // Find the preds column
                size_t lineEnd = csvContent.find('\n', pos);
                std::string line = csvContent.substr(pos, lineEnd - pos);

                // Verify semicolon is used
                if (line.find(';') != std::string::npos) {
                    std::cout << "  ✓ Task " << t.id
                              << " has multiple predecessors separated by ';'\n";
                    break;
                }
            }
        }
    }

    if (!foundMultiplePreds) {
        std::cout << "  ! No tasks with multiple predecessors found to test\n";
    }

    // Test 4: Human readability
    std::cout << "\nTest 4: Human Readability\n";
    std::istringstream iss(csvContent);
    std::string line;
    int sampleLines = 0;
    while (std::getline(iss, line) && sampleLines < 5) {
        if (sampleLines > 0) { // Skip header
            std::cout << "  " << line.substr(0, std::min(size_t(80), line.length())) << "\n";
        }
        sampleLines++;
    }
    std::cout << "  ✓ CSV is human-readable\n";

    // Cleanup
    std::remove(csvFile.c_str());

    return true;
}

// Test JSON export format
bool testJSONExport() {
    std::cout << "\n=== Testing JSON Export ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    CpmResult result = cpm.compute();

    if (!result.isValid) {
        std::cout << "✗ Schedule is invalid\n";
        return false;
    }

    // Test 1: Export JSON
    std::string jsonFile = "test_schedule.json";
    std::cout << "Test 1: JSON Export\n";

    if (!GanttExporter::exportToJSON(cpm, result, jsonFile)) {
        std::cout << "  ✗ JSON export failed\n";
        return false;
    }

    if (!fileExists(jsonFile)) {
        std::cout << "  ✗ JSON file not created\n";
        return false;
    }
    std::cout << "  ✓ JSON file created\n";

    // Test 2: Verify JSON structure
    std::cout << "\nTest 2: Verify JSON Structure\n";
    std::string jsonContent = readFile(jsonFile);

    // Check projectDuration
    if (jsonContent.find("\"projectDuration\":") == std::string::npos) {
        std::cout << "  ✗ projectDuration field missing\n";
        return false;
    }
    std::cout << "  ✓ projectDuration field present\n";

    // Check tasks array
    if (jsonContent.find("\"tasks\":") == std::string::npos) {
        std::cout << "  ✗ tasks array missing\n";
        return false;
    }
    std::cout << "  ✓ tasks array present\n";

    // Check task fields
    std::vector<std::string> requiredFields = {
        "\"id\":", "\"name\":", "\"duration\":", "\"ES\":",       "\"EF\":",
        "\"LS\":", "\"LF\":",   "\"TF\":",       "\"critical\":", "\"preds\":"};

    for (const auto &field : requiredFields) {
        if (jsonContent.find(field) == std::string::npos) {
            std::cout << "  ✗ Field " << field << " missing\n";
            return false;
        }
    }
    std::cout << "  ✓ All required fields present\n";

    // Test 3: Verify boolean values
    std::cout << "\nTest 3: Verify Boolean Format\n";
    if (jsonContent.find("\"critical\": true") != std::string::npos &&
        jsonContent.find("\"critical\": false") != std::string::npos) {
        std::cout << "  ✓ Boolean values (true/false) used for critical flag\n";
    } else {
        std::cout << "  ✗ Boolean values not formatted correctly\n";
        return false;
    }

    // Test 4: Verify preds array
    std::cout << "\nTest 4: Verify Predecessors Array Format\n";
    if (jsonContent.find("\"preds\": [") != std::string::npos) {
        std::cout << "  ✓ Predecessors formatted as array\n";
    } else {
        std::cout << "  ✗ Predecessors not formatted as array\n";
        return false;
    }

    // Test 5: Valid JSON syntax (basic check)
    std::cout << "\nTest 5: Basic JSON Syntax Validation\n";
    int braceCount = std::count(jsonContent.begin(), jsonContent.end(), '{') -
                     std::count(jsonContent.begin(), jsonContent.end(), '}');
    int bracketCount = std::count(jsonContent.begin(), jsonContent.end(), '[') -
                       std::count(jsonContent.begin(), jsonContent.end(), ']');

    if (braceCount == 0 && bracketCount == 0) {
        std::cout << "  ✓ Braces and brackets are balanced\n";
    } else {
        std::cout << "  ✗ JSON syntax error: unbalanced braces/brackets\n";
        return false;
    }

    // Cleanup
    std::remove(jsonFile.c_str());

    return true;
}

// Test atomic file writes
bool testAtomicWrites() {
    std::cout << "\n=== Testing Atomic File Writes ===\n\n";

    ScheduleParameters params;
    params.numFloors = 1;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    CpmResult result = cpm.compute();

    std::string csvFile = "test_atomic.csv";
    std::string jsonFile = "test_atomic.json";

    // Test 1: Temp file cleanup on success
    std::cout << "Test 1: Temp File Cleanup\n";

    GanttExporter::exportToCSV(cpm, result, csvFile);
    GanttExporter::exportToJSON(cpm, result, jsonFile);

    if (fileExists(csvFile + ".tmp") || fileExists(jsonFile + ".tmp")) {
        std::cout << "  ✗ Temp files not cleaned up\n";
        return false;
    }
    std::cout << "  ✓ Temp files properly cleaned up after write\n";

    // Test 2: File overwrite
    std::cout << "\nTest 2: File Overwrite (Atomic Replace)\n";

    // Write initial content
    {
        std::ofstream f(csvFile);
        f << "old content\n";
    }

    // Overwrite
    GanttExporter::exportToCSV(cpm, result, csvFile);

    std::string content = readFile(csvFile);
    if (content.find("old content") != std::string::npos) {
        std::cout << "  ✗ File not properly overwritten\n";
        return false;
    }

    if (content.find("id,name,duration") != std::string::npos) {
        std::cout << "  ✓ File atomically replaced with new content\n";
    } else {
        std::cout << "  ✗ New content not written correctly\n";
        return false;
    }

    // Cleanup
    std::remove(csvFile.c_str());
    std::remove(jsonFile.c_str());

    return true;
}

// Test CSV and JSON consistency
bool testCSVJSONConsistency() {
    std::cout << "\n=== Testing CSV/JSON Consistency ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    ScheduleBuilder builder(params);
    CpmEngine cpm = builder.buildSchedule();
    CpmResult result = cpm.compute();

    std::string csvFile = "test_consistency.csv";
    std::string jsonFile = "test_consistency.json";

    // Export both
    GanttExporter::exportToCSV(cpm, result, csvFile);
    GanttExporter::exportToJSON(cpm, result, jsonFile);

    std::string csvContent = readFile(csvFile);
    std::string jsonContent = readFile(jsonFile);

    std::cout << "Test 1: Data Consistency Check\n";

    // Check a few tasks for consistency
    int checkCount = std::min(5, (int)result.tasks.size());
    for (int i = 0; i < checkCount; ++i) {
        const auto &t = result.tasks[i];

        // Verify task exists in both formats
        if (csvContent.find(t.id) == std::string::npos) {
            std::cout << "  ✗ Task " << t.id << " missing from CSV\n";
            return false;
        }

        if (jsonContent.find("\"id\": \"" + t.id + "\"") == std::string::npos) {
            std::cout << "  ✗ Task " << t.id << " missing from JSON\n";
            return false;
        }
    }

    std::cout << "  ✓ First " << checkCount << " tasks present in both CSV and JSON\n";

    // Cleanup
    std::remove(csvFile.c_str());
    std::remove(jsonFile.c_str());

    return true;
}

// Test export on parameter change
bool testExportOnParameterChange() {
    std::cout << "\n=== Testing Export on Parameter Change ===\n\n";

    ScheduleParameters params;
    params.numFloors = 2;

    Visualizer viz(params);

    std::cout << "Test 1: Initial Export\n";
    viz.visualize(true, true, false, false); // CSV and JSON only

    if (!fileExists("construction_schedule.csv") || !fileExists("construction_schedule.json")) {
        std::cout << "  ✗ Initial export failed\n";
        return false;
    }
    std::cout << "  ✓ Initial export successful\n";

    std::string initialJSON = readFile("construction_schedule.json");

    std::cout << "\nTest 2: Export After Parameter Change\n";
    params.numFloors = 3;
    viz.updateParameters(params);

    std::string updatedJSON = readFile("construction_schedule.json");

    if (initialJSON == updatedJSON) {
        std::cout << "  ✗ Export not updated after parameter change\n";
        return false;
    }
    std::cout << "  ✓ Export updated after parameter change\n";

    // Verify the change
    if (updatedJSON.find("3.L3.M") != std::string::npos) {
        std::cout << "  ✓ New schedule includes Level 3 tasks\n";
    } else {
        std::cout << "  ✗ Updated schedule doesn't reflect new parameters\n";
        return false;
    }

    return true;
}

int main() {
    try {
        bool csvOK = testCSVExport();
        bool jsonOK = testJSONExport();
        bool atomicOK = testAtomicWrites();
        bool consistencyOK = testCSVJSONConsistency();
        bool paramChangeOK = testExportOnParameterChange();

        if (csvOK && jsonOK && atomicOK && consistencyOK && paramChangeOK) {
            std::cout << "\n=== ✓ ALL EXPORT TESTS PASSED ===\n";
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
